"""局所 fn の宣言群を名前解決し、捕捉する値を引数にした通常関数へ展開する試作。"""
import argparse
from itertools import permutations, product
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

from check_fold_exits import DRIVER
from check_fold_tx import REV
from check_declarations import Declaration, FileReader
from check_expressions import Located
from check_premises import HERE, build, snapshot
from probe_control import invoke


class Rejected(Exception):
    pass


def need(ok, why):
    if not ok:
        raise Rejected(why)


class LocalReader(FileReader):
    def __init__(self, source):
        self.raw = source.encode()
        super().__init__(self.raw)
        self.spans = {}

    def take(self, expected=None):
        token = self.token
        word = super().take(expected)
        return Located(word, token.start) if token.kind == "name" else word

    def body(self):
        steps = []
        while self.at() in ("let", "fn"):
            if self.eat("let"):
                steps.append(self.binding())
            else:
                start = self.token.start
                decl = self.declaration(".wh")
                need(decl.kind == "fn" and not decl.signature[0], "local type parameters")
                self.spans[decl.name.byte] = (start, self.tokens[self.i - 1].end)
                steps.append(decl)
            self.take("\n")
        return "body", *steps, *super().body()[1:]


def parameters(decl):
    _, *params = decl.signature[1]
    effects = []
    if params and params[0][0] == "effects":
        effects = params.pop(0)[1:]
    return effects, params


def type_name(t, names):
    match t:
        case str():
            return t
        case ("apply", k, arg):
            return f"{k}[{type_name(arg, names)}]"
        case ("call", "indices", xs):
            return "indices(" + names[xs] + ")"
        case (".", p, k):
            return f"{p}.{k}"
    raise Rejected("unsupported type")


def local_scope(outer):
    """関数直下か、末尾の if の then にある一群を探す。"""
    _, *steps, last = outer.body
    enclosing = []
    if not any(isinstance(s, Declaration) for s in steps):
        need(last[0] == "tail" and last[1][0] == "if", "one group")
        enclosing = steps
        _, *steps, last = last[1][2]
    positions = [i for i, d in enumerate(steps) if isinstance(d, Declaration)]
    need(positions and positions == list(range(min(positions), max(positions) + 1)), "one group")
    group = [steps[i] for i in positions]
    return enclosing + steps[:positions[0]], group, steps[positions[-1] + 1:], last


def lift(source, records=(), *, proven=None):
    """一つの関数の一群を展開する。proven は宣言位置で別途確認した条件だけ。"""
    parser = LocalReader(source)
    outer, = parser.unit(".wh").declarations
    earlier, group, later, last = local_scope(outer)
    labels = [d.name for d in group]
    need(len(set(labels)) == len(labels), "duplicate local fn")
    eff, params = parameters(outer)
    prior = [pattern for _, pattern, _ in earlier]
    values = {n: t for _, n, t in params + prior if n != "_"}
    entities = {n for _, n, _ in eff}
    fields = {(r.name, name): t for r in records for _, name, t in r.signature[1]}
    future = {n for _, (_, n, _), _ in later} - values.keys()
    used = {t.spelling for t in parser.tokens}

    def fresh(prefix):
        i = 0
        while prefix + str(i) in used:
            i += 1
        used.add(prefix + str(i))
        return prefix + str(i)

    lifted = {n: fresh("lifted") for n in labels}
    hidden = {n: fresh("captured") for n in values}
    reads = {n: set() for n in labels}
    calls = {n: set() for n in labels}
    edits, sites = [], []
    tokens = parser.tokens
    index = {t.start: i for i, t in enumerate(tokens)}

    def rename(word, new):
        edits.append((word.byte, tokens[index[word.byte]].end, new))

    def inspect(node, scope, owner):
        if isinstance(node, Located):
            if node in scope:
                return
            need(node not in lifted, "local fn used as value")
            if owner is not None:
                need(node not in entities, "implicit effect")
                need(node not in future, "later binding")
                if node in values:
                    reads[owner].add(node)
                    rename(node, hidden[node])
            return
        if isinstance(node, Declaration):
            raise Rejected("nested declaration")
        if not isinstance(node, tuple) or not node:
            return
        match node:
            case ("body", *items, (_, tail)):
                for item in items:
                    need(not isinstance(item, Declaration), "nested declaration")
                    _, pattern, expr = item
                    need(pattern[0] == ":", "simple binding")
                    inspect(pattern[2], scope, owner)
                    inspect(expr, scope, owner)
                    scope = scope | {pattern[1]}
                inspect(tail, scope, owner)
            case ("lambda", *args, body):
                inspect(body, scope | set(args), owner)
            case (".", Located() as base, field) if (
                owner is not None and base not in scope and base not in lifted
                and (values.get(base), field) in fields
            ):
                # レコードの項目の読み出しだけを外へ出す。添字参照自体は元の枝に残す。
                key = f"{base}.{field}"
                if key not in values:
                    values[key] = fields[values[base], field]
                    hidden[key] = fresh("captured")
                reads[owner].add(key)
                edits.append((base.byte, tokens[index[field.byte]].end, hidden[key]))
            case ("." | "!", base, _):
                inspect(base, scope, owner)
            case ("call" | "call!" as kind, name, *args) if (
                isinstance(name, Located) and name in lifted and name not in scope
            ):
                if owner is not None:
                    calls[owner].add(name)
                rename(name, lifted[name])
                sites.append((name, kind, args))
                for arg in args:
                    inspect(arg, scope, owner)
            case _:
                for child in node[1:]:
                    inspect(child, scope, owner)

    for decl in group:
        name = decl.name
        rename(name, lifted[name])
        local_eff, local_params = parameters(decl)
        scope = set()
        for _, var, t in [*local_eff, *local_params]:
            inspect(t, scope, name)
            scope.add(var)
        inspect(decl.signature[2], scope, name)
        for _, claim in decl.contracts:
            inspect(claim, scope, name)
        inspect(decl.body, scope, name)
    inspect(("body", *later, last), set(), None)

    # 呼び出し先だけが必要とする値と、添字の型だけが必要とする列も渡す。
    while True:
        before = sum(map(len, reads.values()))
        for name in labels:
            for target in calls[name]:
                reads[name].update(reads[target])
            for var in list(reads[name]):
                match values[var]:
                    case ("call", "indices", xs):
                        reads[name].add(xs)
        if before == sum(map(len, reads.values())):
            break
    captures = {n: tuple(x for x in values if x in reads[n]) for n in labels}

    def insert(name, bang, effects, extra):
        if not extra:
            return
        pos = index[name.byte] + 1 + int(bang)
        need(tokens[pos].spelling == "(", "call")
        if effects:
            while tokens[pos].spelling != ";":
                pos += 1
        pad = "" if tokens[pos + 1].spelling == ")" else ", "
        args = (" " if effects else "") + ", ".join(extra) + pad
        edits.append((tokens[pos].end, tokens[pos].end, args))

    for name, kind, args in sites:
        insert(name, kind == "call!", args and isinstance(args[0], tuple) and args[0][0] == "effects",
               [hidden[x] for x in captures[name]])
    for decl in group:
        name = decl.name
        insert(name, False, parameters(decl)[0],
               [f"{hidden[x]}: {type_name(values[x], hidden)}" for x in captures[name]])
        if outer.signature[0]:
            need(all(isinstance(t, str) for t in outer.signature[0]), "type constraint")
            end = tokens[index[name.byte]].end
            edits.append((end, end, "[" + ", ".join(outer.signature[0]) + "]"))

    def render(start, end):
        raw = parser.raw[start:end]
        for a, b, text in sorted(edits, reverse=True):
            if start <= a < end:
                raw = raw[:a-start] + text.encode() + raw[b-start:]
        return raw.decode()

    start = parser.spans[labels[0].byte][0]
    end = parser.spans[labels[-1].byte][1]
    # 後続の let が同じ名前を束縛しても、宣言時の値を使う。
    aliases = [f"let {hidden[x]}: {type_name(t, hidden)} ≔ {x}"
               for x, t in values.items() if any(x in reads[n] for n in labels)]
    prefix = render(0, start)
    indent = prefix.rsplit("\n", 1)[-1]
    main = (prefix + ("\n" + indent).join(aliases) if aliases else prefix.rstrip()) + render(end, len(parser.raw))
    helpers = []
    for n in labels:
        code = render(*parser.spans[n.byte])
        if proven and n in proven:
            # 比較用の wheel1 に前提を伝える。確認のためだけに引数を増やさない。
            names = {x: hidden[x] for x in captures[n]}
            head, _, body = code.partition("\n")
            if head.endswith(" {"):
                head, body = head[:-2], "{\n" + body
            clauses = "".join("    pre " + fact.format_map(names) + "\n" for fact in proven[n])
            code = head + "\n" + clauses + body
        helpers.append(code)
    return main.rstrip() + "\n\n" + "\n\n".join(helpers) + "\n", captures


def wheel_source(name):
    return subprocess.check_output(["git", "show", REV + ":wheel/wheel1/" + name],
                                   text=True, cwd=HERE)


def function(doc, name):
    return re.search(r"^fn " + name + r"\(.*?^\}\n", doc, re.S | re.M)[0]


def record(doc, name):
    return re.search(r"^record " + name + r" \{.*?^\}\n", doc, re.S | re.M)[0]


def paired():
    proposal = (HERE / "declarative-control.md").read_text(encoding="utf-8")
    doc = (HERE / "local-fn.md").read_text(encoding="utf-8")
    assert function(proposal, "isPaired") == function(doc, "isPaired")
    assert ENDS.strip() in doc and effect_case(True)[1] in doc
    descent = wheel_source("descent.wh")
    old = function(descent, "isPaired") + "\n" + function(descent, "isPairedFrom")
    return old, function(proposal, "isPaired")


def package(test):
    # 辺と選択した引数を小さい整数で受け取り、実物と同じ型のレコードを組み立てる。
    spec = wheel_source("descent.spec.wh")
    types = record(spec, "Shrink") + record(spec, "Call") + record(wheel_source("descent.wh"), "Choice")
    return {
        "source.spec.wh": record(wheel_source("source.spec.wh"), "Pos"),
        "names.spec.wh": "use source\n\n" + record(wheel_source("names.spec.wh"), "Place"),
        "pair.spec.wh": "fn visit(xs: Seq[ℤ]): ℤ\n",
        "pair.wh": "use source\nuse names\n\n" + types + "\n" + test + """
impl fn visit(xs: Seq[ℤ]): ℤ {
    let at: source.Pos ≔ source.Pos { byte ≔ 0, line ≔ 1, column ≔ 1 }
    let a: names.Place ≔ names.Place { file ≔ "a", at ≔ at }
    let b: names.Place ≔ names.Place { file ≔ "b", at ≔ at }
    let arcs: Seq[Shrink] ≔ [ edge(xs[i]) | i ∈ indices(xs) ∧ i > 0 ∧ xs[i] ≥ 0 ]
    let c: Call ≔ Call { from ≔ a, to ≔ b, sizes ≔ arcs }
    if 0 ∉ indices(xs) then 0
    else
        let selected: Set[Choice] ≔ { Choice {
            node ≔ if xs[i] ≥ −2 then a else b,
            param ≔ if xs[i] = −1 ∨ xs[i] = −3 then 0 else 1
        } | i ∈ indices(xs) ∧ xs[i] < 0 }
        if isPaired(c, selected, xs[0] = 1) then 1 else 0
}

fn edge(k: ℤ): Shrink {
    Shrink {
        from ≔ if k ∈ {2, 3, 6, 7} then 1 else 0,
        param ≔ if k ∈ {1, 3, 5, 7} then 1 else 0,
        less ≔ k ≥ 4
    }
}
"""}


def module(folder, code):
    roles = (".spec.wh", ".effect.wh", ".tx.wh", ".platform.wh")
    files = {p.name: p.read_text(encoding="utf-8") for p in folder.iterdir() if p.name.endswith(roles)}
    files["descent.wh"] = wheel_source("descent.wh").split("fn isPaired(")[0] + code
    return files


ENDS = """
proof ends(x: Call, chosen: Set[Choice], less: Bool)
    post isPaired(x, chosen, less)↓
{
    assert true
}
"""

def lifted_pair():
    old, src = paired()
    call = record(wheel_source("descent.spec.wh"), "Call")
    fields = LocalReader(call).unit(".wh").declarations
    whole, captures = lift(src)
    assert captures == {"matchFrom": ("x",)}
    field, captures = lift(src, fields)
    assert captures == {"matchFrom": ("x.sizes",)}
    return old, whole, field



def run(wheel, files, rows, direct):
    with TemporaryDirectory() as directory:
        dest = Path(directory)
        for f, s in files.items():
            (dest / f).write_text(s, encoding="utf-8")
        opts = ["--direct"] if direct else []
        c = subprocess.check_output([wheel, "emit", *opts, dest], timeout=60, text=True)
        entry, = re.findall(r"^#define wheel_pair_visit (\w+)$", c, re.M)
        sig, = (s for s in c.splitlines() if s.endswith("// pair.visit") and f" {entry}(" in s)
        ty, = re.findall(r"(wh_t[0-9]+) v[0-9]+", sig)
        driver = DRIVER.replace("wh_t0 xs", ty + " xs").replace("wheel_first_visit", "wheel_pair_visit")
        driver = driver.replace('printf("\\n");', 'printf("\\n"); wh_release();')
        executable = dest / "trial"
        subprocess.run(["clang", "-std=c23", "-O0", "-DWHEEL_HOST", "-x", "c", "-", "-o", executable],
                       input=c + driver, text=True, check=True, timeout=60)
        data = "".join(" ".join(map(str, (len(xs), *xs))) + "\n" for xs, _ in rows)
        output = subprocess.check_output([executable], input=data, text=True, timeout=60)
        for (xs, expected), actual in zip(rows, output.splitlines(), strict=True):
            assert expected == actual, (xs, expected, actual)


def pair_cases():
    # 独立な答えは辺の順に再帰せず、二つの引数集合の間の全単射をすべて試して求める。
    for width in range(4):
        for arcs in product(range(8), repeat=width):
            edges = {x % 4 for x in arcs}
            smaller = {x % 4 for x in arcs if x >= 4}
            for mask in range(16):
                src = [n for n in range(2) if mask & (1 << n)]
                dst = [n for n in range(2) if mask & (4 << n)]
                selected = tuple(-j-1 for j in range(4) if mask & (1 << j))
                matches = []
                if len(src) == len(dst):
                    for order in permutations(dst):
                        pairs = {2 * a + b for a, b in zip(src, order)}
                        if pairs <= edges:
                            matches.append(pairs)
                for strict in (0, 1):
                    ok = any(not strict or pairs & smaller for pairs in matches)
                    yield (strict, *selected, *arcs), "ret " + str(int(ok))


def observed(name):
    for n in range(7):
        for xs in product((-2, 0, 3), repeat=n):
            first = xs[0] if xs else 0
            result = {"alternate": 17 if n % 2 == 0 else 0,
                      "closure": first + 3,
                      "shadow": first - 1,
                      "exit": first + 3 if xs else 11,
                      "failure": first + 1 if xs else 9,
                      "post": 7}
            yield xs, "ret " + str(result[name])


def effect_case(tx):
    prefix = "tx " if tx else ""
    ty = prefix + "book.Book"
    op = "tx(db!lookup)" if tx else "db!lookup"
    files = {
        "host.platform.wh": f"use book\n\nentry fn run(db: book.Book; key: Text): Text !{{{op}}}\n",
        "pair.spec.wh": f"on host\n\nfn work(s: {ty}; key: Text): Text !{{s!lookup}}\n",
    }
    if tx:
        files["book.tx.wh"] = "tx Book {\n    fn lookup(key: Text): Text\n}\n"
    else:
        files["book.effect.wh"] = "effect Book\nfn Book!lookup(key: Text): Text\n"
    return files, f"""on host

impl fn work(s: {ty}; key: Text): Text !{{s!lookup}} {{
    fn again(t: {ty};): Text !{{t!lookup}} {{
        t!lookup(key)
    }}
    again!(s;)
}}
"""


def samples():
    doc = (HERE / "local-fn.md").read_text(encoding="utf-8")
    return dict(re.findall(r"^### \x60(\w+)\x60[^\n]*\n\n\x60{3}wheel\n(.*?)^\x60{3}$", doc, re.M | re.S))


def testfile(name, code):
    sig = "fn visit(xs: Seq[ℤ]): ℤ\n"
    if name in ("dependent", "typed"):
        sig = code.split(" {")[0] + "\n"
        code = "impl " + code
    if name == "closure":
        code += "\nfn apply(f: fn(ℤ): ℤ): ℤ { f(3) }\n"
    return {"pair.spec.wh": sig, "pair.wh": code}


def check(wheel, files, reason=None, root=None, diagnostic=None):
    r = invoke(wheel, files, root)
    expected = "reject " + reason + " " if reason else "accept"
    assert r.returncode == int(bool(reason)) and r.stdout.startswith(expected), (r.stdout, r.stderr)
    if diagnostic:
        assert diagnostic in r.stderr, r.stderr
    return r.stdout


def rejects(source, reason):
    try:
        lift(source)
    except Rejected as err:
        assert str(err) == reason, err
        return
    raise AssertionError((source, reason))


def small(wheel, cases):
    expected = {
        "alternate": {"even": ("xs", "fallback"), "odd": ("xs", "fallback")},
        "closure": {"add": ("base",)},
        "shadow": {"saved": ("base",), "delta": ("base",)},
        "exit": {"head": ("xs",), "first": ("xs",)},
        "failure": {"read": ("xs",)},
        "dependent": {"saved": ("xs", "i")},
        "typed": {"position": ("xs", "i")},
        "post": {"seven": ("bound",)},
    }
    assert cases.keys() == expected.keys()
    for name, src in cases.items():
        code, captures = lift(src)
        assert captures == expected[name], (name, captures)
        files = testfile(name, code)
        assert check(wheel, files).strip() == "accept"
        if name not in ("typed", "dependent"):
            rows = list(observed(name))
            for direct in (False, True):
                run(wheel, files, rows, direct)
            print(name, len(rows), "× 2")

    # 局所名を値として渡す、後で定義する値を読む、などの誤りを展開前に止める。
    rejects(cases["closure"].replace("n ↦ add(n)", "add"), "local fn used as value")
    rejects(cases["closure"].replace("fn add(", "fn add[T]("), "local type parameters")
    rejects(cases["alternate"].replace("fn odd(", "fn even("), "duplicate local fn")
    bad = cases["shadow"].replace("    let base: ℤ ≔ if 0 ∈ indices(xs) then xs[0] else 0\n", "")
    rejects(bad, "later binding")
    # 同名の外側の visit(xs) が型に合っても、内側の visit() を選んだ後で戻らない。
    shadow = """impl fn visit(xs: Seq[ℤ]): ℤ {
    fn visit(): ℤ { 7 }
    visit(xs)
}
"""
    check(wheel, testfile("shadow", lift(shadow)[0]), "arguments")
    for name, line in (("post", "pre bound = 7"), ("failure", "may fail")):
        bad, _ = lift(cases[name].replace("        " + line + "\n", ""))
        check(wheel, testfile(name, bad), "contract")

    for tx in (False, True):
        deps, src = effect_case(tx)
        code, captures = lift(src)
        assert captures == {"again": ("key",)}
        check(wheel, {**deps, "pair.wh": code}, root="pair.wh")
        bad, _ = lift(src.replace(" !{t!lookup}", ""))
        check(wheel, {**deps, "pair.wh": bad}, "permission", "pair.wh")
        implicit = re.sub(r"again\(t: .*?;\)", "again()", src)
        implicit = implicit.replace("t!lookup", "s!lookup").replace("again!(s;)", "again!()")
        rejects(implicit, "implicit effect")
    print("scope, types, contracts, effects, tx: OK")


def compare(wheel, folder):
    rows = list(pair_cases())
    assert len(rows) == 18720
    old, whole, field = lifted_pair()
    base = check(wheel, module(folder, old), root="descent.wh")
    for label, code in (("original", old), ("x", whole), ("x.sizes", field)):
        if code != old:
            assert check(wheel, module(folder, code), root="descent.wh") == base
        if code == whole:
            check(wheel, package(code + ENDS), "contract", diagnostic="contract: ↓")
        else:
            assert "proof pair.ends " in check(wheel, package(code + ENDS))
        files = package(code)
        for direct in (False, True):
            run(wheel, files, rows, direct)
        print("isPaired", label, len(rows), "× 2")
    # 同じ位置で再帰するように変えると、停止の証明は通らない。
    assert field.count("i + 1") == 2
    check(wheel, package(field.replace("i + 1", "i") + ENDS), "contract", diagnostic="contract: ↓")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--wheel", type=Path, default=HERE.parents[2] / "tmp/wheel/wheel",
                        help="固定版のビルドに使う wheel1")
    args = parser.parse_args()
    with TemporaryDirectory() as tmp:
        root = Path(tmp)
        folder = snapshot(root, REV)
        wheel = root / "trial"
        build(args.wheel.resolve(), folder, wheel)
        compare(wheel, folder)
        small(wheel, samples())
