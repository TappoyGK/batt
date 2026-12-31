"""関数の値の出どころと使い方、外側の値を束縛する所と使う所を、すべて掛け合わせて実行する。

    python3 -B wheel/wheel1/check_captures.py <wheel1 の実行ファイル>

- 関数の値: let、分岐、項目、列、写像、呼び出しの結果などから得た関数を、呼ぶ、渡す、しまう、返す。
- 外側の値: let、パターン、if let、総和、量化、再帰の引数などが束縛した k を、匿名関数、量化、契約つきの関数型の中で使う。

どの組も公開関数一つにして、一つのプログラムで受理させ、Python で計算した値と比べる。
"""
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

HELPERS = """record Box {
    run: Fn
    tag: ℤ
}
type Way ≔ Use(Fn) | Not
fn inc(x: ℤ): ℤ
    failed ⇔ false
    post result = x + 1
≔ x + 1
fn mk(k: ℤ): Fn
≔ x ↦ x + k
fn id[T](x: T): T
≔ x
fn weak(f: fn(ℤ): ℤ, x: ℤ): ℤ ≔ f(x)
fn strong(f: fn(x: ℤ): ℤ
        post result ≥ x
    , x: ℤ): ℤ ≔ f(x)
fn maybe(k: ℤ): Fn or none ≔ if k > 0 then mk(k) else none
"""
TYPES = "type Small ≔ { m ∈ ℕ | m < 3 }\ntype Opt ≔ In(ℤ) | Out\nfn some(k: ℤ): ℤ or none ≔ if k > 0 then k else none\n"
MORE = "fn opt(k: ℤ): Opt ≔ if k > 0 then In(k) else Out\nfn mopt(k: ℤ): Opt or none ≔ if k > 1 then In(k) else if k > 0 then Out else none\nfn prop(n: ℤ): ℤ or none\n{\n    let k: ℤ ≔ some(n)?\n    weak(x ↦ x + k, 1)\n}\nfn bad(n: ℤ): ℤ\n    failed ⇔ false\n≔ n\n"

# 関数の値 g の出どころ
SOURCES = {
    "let": ["let g: Fn ≔ x ↦ x + n"],
    "name": ["let g: Fn ≔ inc"],
    "if": ["let g: Fn ≔ if n > 0 then inc else mk(n)"],
    "ifl": ["let g: Fn ≔ if n > 0 then (x ↦ x) else (x ↦ x + 1)"],
    "match": ["let w: Way ≔ if n > 0 then Use(inc) else Not", "let g: Fn ≔ match w {\n        Use(h) ↦ h\n        Not ↦ inc\n    }"],
    "field": ["let b: Box ≔ Box { run ≔ inc, tag ≔ n }", "let g: Fn ≔ b.run"],
    "with": ["let b: Box ≔ Box { run ≔ inc, tag ≔ n }", "let g: Fn ≔ (b with { run ≔ mk(n) }).run"],
    "index": ["let gs: Seq[Fn] ≔ [inc, mk(n)]", "let g: Fn ≔ gs[1]"],
    "comp": ["let gs: Seq[Fn] ≔ [mk(i) | i ∈ indices([n, n])]", "let g: Fn ≔ gs[0]"],
    "compl": ["let gs: Seq[Fn] ≔ [(x ↦ x + i) | i ∈ indices([n, n])]", "let g: Fn ≔ gs[0]"],
    "map": ["let gs: ℕ ⇀ Fn ≔ {1 ↦ mk(1), 2 ↦ inc}", "let g: Fn ≔ gs[1]"],
    "tuple": ["let (g: Fn, _: ℤ) ≔ (inc, n)"],
    "call": ["let g: Fn ≔ mk(n)"],
    "gen": ["let g: Fn ≔ id(inc)"],
    "genl": ["let h: Fn ≔ x ↦ x + n", "let g: Fn ≔ id(h)"],
    "or": ["let g: Fn ≔ maybe(n) or inc"],
    "iflet": ["let g: Fn ≔ if let h: Fn ≔ maybe(n) then h else inc"],
    "cat": ["let gs: Seq[Fn] ≔ [inc] ++ [mk(n)]", "let g: Fn ≔ gs[1]"],
    "local": ["fn go(i: ℕ, h: Fn): Fn\n    {\n        if i = 0 then h else go(i − 1, inc)\n    }", "let g: Fn ≔ go(3, mk(n))"],
}
# g の使い方
USES = {
    "call": "g(n)",
    "weak": "weak(g, n)",
    "strong": "strong(g, n)",
    "lam": "weak(x ↦ g(x) + 1, n)",
    "lamw": "weak(x ↦ weak(g, x), n)",
    "lams": "weak(x ↦ strong(g, x), n)",
    "box": "(Box { run ≔ g, tag ≔ 1 }).run(n)",
    "seq": "[g, g][0](n)",
    "gen": "id(g)(n)",
    "if": "(if n > 0 then g else inc)(n)",
    "comp": "∑(i ∈ {1, 2}) g(i)",
    "all": "(if ∀i ∈ {1, 2}. g(i) > 0 then 1 else 2)",
    "way": "(match Use(g) {\n        Use(h) ↦ h(n)\n        Not ↦ 0\n    })",
}
GIVEN = {
    "let": lambda n: lambda x: x+n,
    "name": lambda n: lambda x: x+1,
    "if": lambda n: lambda x: x+(1 if n>0 else n),
    "ifl": lambda n: lambda x: x+(0 if n>0 else 1),
    "match": lambda n: lambda x: x+1,
    "field": lambda n: lambda x: x+1,
    "with": lambda n: lambda x: x+n,
    "index": lambda n: lambda x: x+n,
    "comp": lambda n: lambda x: x,
    "compl": lambda n: lambda x: x,
    "map": lambda n: lambda x: x+1,
    "tuple": lambda n: lambda x: x+1,
    "call": lambda n: lambda x: x+n,
    "gen": lambda n: lambda x: x+1,
    "genl": lambda n: lambda x: x+n,
    "or": lambda n: lambda x: x+(n if n>0 else 1),
    "iflet": lambda n: lambda x: x+(n if n>0 else 1),
    "cat": lambda n: lambda x: x+n,
    "local": lambda n: lambda x: x+1,
}


class Broken(Exception):
    """契約に反して止まる"""


def strong(g, x):
    if g(x) < x:
        raise Broken
    return g(x)


USED = {
    "strong": strong,
    "lam": lambda g, n: g(n)+1,
    "lams": strong,
    "if": lambda g, n: g(n) if n>0 else n+1,
    "comp": lambda g, n: g(1)+g(2),
    "all": lambda g, n: 1 if g(1)>0 and g(2)>0 else 2,
}

# k を束縛する所。@ に k を使う式が入る
BINDS = {
    "let": ("    let k: ℤ ≔ n × 2\n    @", lambda n, h: h(2*n)),
    "tuple": ("    let (k: ℤ, _: ℤ) ≔ (n + 3, n)\n    @", lambda n, h: h(n+3)),
    "match": ("    match (if n > 0 then In(n) else Out) {\n        In(k) ↦ @\n        Out ↦ 7\n    }", lambda n, h: h(n) if n>0 else 7),
    "iflet": ("    if let k: ℤ ≔ some(n) then @ else 7", lambda n, h: h(n) if n>0 else 7),
    "sum": ("    ∑(k ∈ {1, 4}) @", lambda n, h: h(1)+h(4)),
    "row": ("    let r: Seq[ℤ] ≔ [@ | k ∈ indices([n, n, n])]\n    r[2]", lambda n, h: h(2)),
    "filter": ("    let r: Seq[ℕ] ≔ [k | k ∈ indices([n, n, n]) ∧ @ > n + 3]\n    if 0 ∈ indices(r) then r[0] else 9", lambda n, h: next((k for k in range(3) if h(k)>n+3),9)),
    "any": ("    if ∃k ∈ {1, 4}. @ = 2 × n + 4 then 1 else 0", lambda n, h: int(any(h(k)==2*n+4 for k in(1,4)))),
    "set": ("    let s: Set[ℤ] ≔ {@ | k ∈ {1, 4}}\n    ∑(y ∈ s) y", lambda n, h: sum({h(1),h(4)})),
    "loc": ("    fn go(k: ℤ, i: ℕ): ℤ\n    {\n        if i = 0 then @ else go(k + 1, i − 1)\n    }\n    go(n, 3)", lambda n, h: h(n+3)),
    "loc2": ("    fn go(k: ℤ, i: ℕ): ℤ\n    {\n        if i = 0 then 0 else @ + go(k + 1, i − 1)\n    }\n    go(n, 3)", lambda n, h: h(n)+h(n+1)+h(n+2)),
    "acc": ("    fn go(k: ℤ, i: ℕ): ℤ\n    {\n        if i = 0 then k else go(@, i − 1)\n    }\n    go(n, 3)", lambda n, h: h(h(h(n)))),
    "lam": ("    weak(k ↦ @, n + 1)", lambda n, h: h(n+1)),
    "or": ("    let k: ℤ ≔ some(n) or 5\n    @", lambda n, h: h(n if n>0 else 5)),
    "rec": ("    let b: Box ≔ Box { run ≔ x ↦ x + n, tag ≔ n + 1 }\n    let k: ℤ ≔ b.run(b.tag)\n    @", lambda n, h: h(2*n+1)),
    "nest": ("    if ∀j ∈ {1, 2}. ∃k ∈ {j, 4}. @ > n + j then 1 else 0", lambda n, h: int(all(any(h(k)>n+j for k in(j,4)) for j in(1,2)))),
    "nest2": ("    if ∀k ∈ {1, 2}. ∃j ∈ {k, 4}. @ > n + j then 1 else 0", lambda n, h: int(all(any(h(k)>n+j for j in(k,4)) for k in(1,2)))),
    "alls": ("    let s: Set[ℤ] ≔ {n, 2}\n    if ∀k ∈ s. @ > n then 1 else 0", lambda n, h: int(all(h(k)>n for k in{n,2}))),
    "allt": ("    if ∀k ∈ Small. @ > n then 1 else 0", lambda n, h: int(all(h(k)>n for k in range(3)))),
    "mapc": ("    let m: ℤ ⇀ ℤ ≔ { k ↦ @ | k ∈ {1, 2} }\n    m[2]", lambda n, h: h(2)),
    "prod": ("    ∏(k ∈ {1, 4}) @", lambda n, h: h(1)*h(4)),
    "sumf": ("    ∑(k ∈ {1, 4, 5} | @ > n + 2) k", lambda n, h: sum(k for k in(1,4,5) if h(k)>n+2)),
    "sumcond": ("    let r: Seq[ℤ] ≔ [@ | k ∈ indices([n, n, n]) ∧ k > 0]\n    r[1]", lambda n, h: h(2)),
    "big": ("    let s: Set[ℤ] ≔ ⋃(k ∈ {1, 4}) {@, k}\n    ∑(y ∈ s) y", lambda n, h: sum({h(1),h(4),1,4})),
    "ifany": ("    let k: ℤ ≔ n\n    if (∃j ∈ {1, 2}. @ > n + j) ∧ @ > n then @ else 0", lambda n, h: h(n) if any(h(n)>n+j for j in(1,2)) and h(n)>n else 0),
    "filtset": ("    let r: Set[ℤ] ≔ { k ∈ {1, 4, 5} | @ > n + 2 }\n    ∑(y ∈ r) y", lambda n, h: sum(k for k in(1,4,5) if h(k)>n+2)),
    "sub": ("    if ∃t ⊆ {1, 4}. ∀k ∈ t. @ > n + 2 then 1 else 0", lambda n, h: 1),
    "sub2": ("    if ∀t ⊆ {1, 4}. ∀k ∈ t. @ > n + 2 then 1 else 0", lambda n, h: int(all(h(k)>n+2 for k in(1,4)))),
    "pair": ("    if ∃j, k ∈ {1, 4}. j ≠ k ∧ @ > n + j then 1 else 0", lambda n, h: int(any(j!=k and h(k)>n+j for j in(1,4) for k in(1,4)))),
    "row2": ("    let r: Seq[Seq[ℤ]] ≔ [[@ | k ∈ indices([n, n])] | j ∈ indices([n, n])]\n    r[1][1]", lambda n, h: h(1)),
    "ass": ("    let k: ℤ ≔ n\n    let v: ℤ ≔ @\n    let w: ℤ ≔ @\n    v + w", lambda n, h: 2*h(n)),
    "early": ("    let k: ℤ ≔ if n > 0 then n else ret 8\n    @", lambda n, h: h(n) if n>0 else 8),
}
# k を使う式
LIFTS = {
    "lam": ("weak(x ↦ x + k, n)", lambda n: lambda k: n+k),
    "lam2": ("weak(x ↦ weak(y ↦ x + y + k, n), k)", lambda n: lambda k: 3*0+k+n+k),
    "mk": ("mk(k)(n)", lambda n: lambda k: n+k),
    "seq": ("[x ↦ x + k, y ↦ y − k][1](n)", lambda n: lambda k: n-k),
    "id": ("weak(id(x ↦ x × k), n)", lambda n: lambda k: n*k),
    "sum": ("weak(x ↦ ∑(i ∈ {1, 2}) (i + k + x), n)", lambda n: lambda k: 3+2*k+2*n),
    "all": ("weak(x ↦ if ∀i ∈ {1, 2}. i + k > x then 1 else 0, n)", lambda n: lambda k: int(1+k>n)),
    "match": ("weak(x ↦ match (if k > x then In(k) else Out) {\n        In(j) ↦ j + k\n        Out ↦ x\n    }, n)", lambda n: lambda k: 2*k if k>n else n),
    "box": ("(Box { run ≔ x ↦ x + k, tag ≔ k }).run(n)", lambda n: lambda k: n+k),
    "strong": ("strong(x ↦ if k > 0 then x + k else x, n)", lambda n: lambda k: n+max(k,0)),
}
for w in ("match","iflet"):
    t, g = BINDS[w]
    BINDS[w + "L"] = ("    let r: ℤ ≔ "+t.strip()+"\n    r + 1", lambda n, h, g=g: g(n,h)+1)
BINDS["matchc"] = ("    match opt(n) {\n        In(k) ↦ @\n        Out ↦ 7\n    }",BINDS["match"][1])
BINDS["iffn"] = ("    if let k: ℤ ≔ some(n) then\n        if let g: Fn ≔ maybe(n) then weak(g, @) else 6\n    else 7", lambda n, h: h(n)+n if n>0 else 7)
BINDS["iffs"] = ("    if let g: Fn ≔ maybe(n) then\n        let k: ℤ ≔ strong(g, n)\n        @\n    else 7", lambda n, h: h(2*n) if n>0 else 7)
BINDS["prop"] = ("    let o: ℤ ≔ prop(n) or 9\n    let k: ℤ ≔ o\n    @", lambda n, h: h(n+1) if n>0 else h(9))
BINDS["conv"] = ("    let k: ℤ ≔ bad(n)\n    @", lambda n, h: h(n))
BINDS["andlet"] = ("    if let k: ℤ ≔ (if n > 0 then some(n) else none) then @ else 7",BINDS["iflet"][1])
BINDS["orl"] = ("    let k: ℤ ≔ (if let j: ℤ ≔ some(n) then weak(x ↦ x + j, 0) else 5)\n    @", lambda n, h: h(n if n>0 else 5))
BINDS["ormatch"] = ("    match (mopt(n) or Out) {\n        In(k) ↦ @\n        Out ↦ 7\n    }", lambda n, h: h(n) if n>1 else 7)



def shown(text):
    return text.replace("Seq[Fn]", "Seq[fn(ℤ): ℤ]").replace("Fn", "(fn(ℤ): ℤ)")


def cases():
    """名前、本体、n からの値"""
    for s, rows in SOURCES.items():
        for u, use in USES.items():
            if (s, u) != ("let", "strong"):  # 契約に反する入力が分かるので拒否する
                yield f"{s}_{u}", "    " + "\n    ".join([*rows, use]), lambda n, s=s, u=u: USED.get(u, lambda g, n: g(n))(GIVEN[s](n), n)
    for b, (text, value) in BINDS.items():
        for u, (use, used) in LIFTS.items():
            if u not in ("seq", "id"):  # 仮引数の型が決まらない
                yield f"k_{b}_{u}", text.replace("@", use), lambda n, value=value, used=used: value(n, used(n))


def ran(wheel, folder, part):
    (folder / "src").mkdir(parents=True)
    names = [f"f{i}" for i in range(len(part))]
    (folder / "src" / "m.spec.wh").write_text("".join(f"fn {f}(n: ℤ): ℤ\n" for f in names))
    bodies = "".join(f"impl fn {f}(n: ℤ): ℤ\n{{\n{text}\n}}\n" for f, (_, text, _) in zip(names, part))
    (folder / "src" / "m.wh").write_text(shown(HELPERS + TYPES + MORE + bodies))
    done = subprocess.run([wheel, "emit", folder / "src"], capture_output=True, text=True)
    assert done.returncode == 0, done.stderr
    (folder / "m.c").write_text(done.stdout)
    built = subprocess.run(["clang", "-std=c23", "-w", "-O0", "-o", folder / "m", folder / "m.c"], capture_output=True, text=True)
    assert built.returncode == 0, built.stderr[:2000]
    for f, (name, text, value) in zip(names, part):
        for n in (2, -1):
            got = subprocess.run([folder / "m", f"m.{f}", str(n)], capture_output=True, text=True, timeout=10)
            line = (got.stdout + got.stderr).split("\n")[0].replace("−", "-")
            try:
                want = f"ret {value(n)}"
            except Broken:
                want = "violation"
            assert line == want or want == "violation" and line.startswith(want), (name, n, line, want, text)
    return len(part)


def main():
    wheel = str(Path(sys.argv[1]).resolve())
    rows = list(cases())
    parts = [rows[i::4] for i in range(4)]
    with TemporaryDirectory() as root, ThreadPoolExecutor(4) as pool:
        print(f"captures: {sum(pool.map(lambda x: ran(wheel, Path(root) / str(x[0]), x[1]), enumerate(parts)))} cases")


if __name__ == "__main__":
    main()
