"""第2段階。整数式から宣言位置をオペランドとするスタック命令まで。"""

from dataclasses import dataclass
from pathlib import Path
import re

from check_control import Error, SYMBOLS, TOKEN, lex, parse, parse_reference
from check_dependencies import advance, initial_state
from check_diagnostics import Problem, reference
from check_fixed_points import edit, reachable


# 一つの版の位置。同じ名前の二か所を区別する。行をまたぐ個体番号は発行しない。
Site = tuple[int, int]
ROOT = Path(__file__).resolve().parent
HEADER = (ROOT / "compiler.spec.wh").read_text(encoding="utf-8")
BODY = (ROOT / "compiler.wh").read_text(encoding="utf-8")


def inputs(source, *, public):
    """この例の外部名の集合リテラルだけを読む。集合の順序は使わない。"""
    literal = r'(\{"[A-Za-z_]\w*"(?:, "[A-Za-z_]\w*")*\})'
    pattern = (r"if u\.name ∈ " + literal + " then" if public else
               r"let inputs: Set\[Text\] ≔ " + literal + " ∖ names")
    found = re.findall(pattern, source)
    if len(found) != 1:
        raise ValueError("expected one external name set")
    return {x: x for x in re.findall(r'"(\w+)"', found[0])}


SCANNER = re.compile(TOKEN.pattern + r"|(?P<Assign>=)")


def scan_again(src):
    """全件照合用。第5章の正規表現に宣言用の等号を追加する。"""
    out = []
    i = 0
    while i < len(src):
        token = SCANNER.match(src, i)
        if token is None:
            return Error(i, "character")
        if token.lastgroup != "Space":
            kind = token[0] if token.lastgroup in ("Op", "Assign") else token.lastgroup
            out.append((kind, token[0], i))
        i = token.end()
    return out + [("EOF", "", i)]


@dataclass(frozen=True)
class Decl:
    site: Site
    name: str
    kind: str
    expr: tuple  # 各節点の子の数が固定なので、後順の列から元の木を一意に復元できる。


def read_line(row, src, *, full=False):
    tokens = scan_again(src) if full else lex(src, symbols=SYMBOLS + "=")
    if isinstance(tokens, Error):
        return Problem("character", (row, tokens.pos + 1), src[tokens.pos])
    if tokens[0][0] == "EOF":
        return None

    def error(index, expected):
        return Problem("syntax", (row, tokens[index][2] + 1), expected)

    kind = tokens[0][1]
    if kind not in ("Int", "Bool"):
        return error(0, "type")
    if tokens[1][0] != "Name":
        return error(1, "name")
    site = row, tokens[1][2] + 1
    if tokens[2][0] != "=":
        return error(2, "=")
    if kind == "Bool":
        if tokens[3][1] not in ("true", "false"):
            return error(3, "boolean")
        if tokens[4][0] != "EOF":
            return error(4, "EOF")
        tree = ("Bool", tokens[3][1] == "true")
    else:
        # 参照位置を構文木の葉に残す。二つの解析器は演算子の結合順も独立に決める。
        rhs = [(tag, (text, (row, i + 1)) if tag == "Name" else text, i)
               for tag, text, i in tokens[3:]]
        if full:
            tree = parse_reference(rhs)
        else:
            try:
                tree = parse(rhs)
            except RecursionError:
                # 深い括弧では第5章の演算子スタックに切り替える。
                tree = parse_reference(rhs)
        if isinstance(tree, Error):
            return Problem("syntax", (row, tree.pos + 1), tree.expected)
    return Decl(site, tokens[1][1], kind, tuple(postfix(tree)))


def postfix(tree):
    # 左右の順と同じ参照の回数を保つ。深い左結合でも Python の呼び出しを増やさない。
    todo = [tree]
    while todo:
        node = todo.pop()
        if len(node) == 3:
            op, left, right = node
            todo.extend([(op,), right, left])
        else:
            yield node


def emit(decl, targets):
    instructions = []
    for node in decl.expr:
        if node[0] == "Name":
            _, use = node[1]
            dest = targets[use]
            instructions.append(("input", dest) if isinstance(dest, str) else ("call", dest))
        elif node[0] == "Num":
            instructions.append(("push", node[1]))
        else:
            instructions.append(node)
    return tuple(instructions) + (("ret",),)


@dataclass
class Result:
    declarations: dict
    references: dict
    typed: set
    diagnostics: tuple
    live: frozenset
    code: dict


@dataclass
class Work:
    lines: set
    resolved: set
    types_read: set
    compared: set
    revisited: set
    emitted: set


class Compiler:
    def __init__(self, header=HEADER, body=BODY):
        self.external = inputs(header, public=True)
        self.lines = {}
        self.names = initial_state(inputs(body, public=False))
        self.graph = {}
        self.roots = self.live = frozenset()
        self.objects = {}

    def compile(self, source, *, full=False):
        # full は保存結果を一切読まない比較用の経路。
        changed = set()
        lines = {}
        for row, src in enumerate(source.split("\n"), 1):
            if not full and row in self.lines and self.lines[row][0] == src:
                lines[row] = self.lines[row]
            else:
                changed.add(row)
                lines[row] = src, read_line(row, src, full=full)
        if not full:
            self.lines = lines
        declarations = {d.site: d for _, d in lines.values() if isinstance(d, Decl)}
        problems = {d for _, d in lines.values() if isinstance(d, Problem)}
        signatures = {p: (d.name, d.kind) for p, d in declarations.items()}
        uses = {}
        by_decl = {}
        for p, d in declarations.items():
            by_decl[p] = []
            for node in d.expr:
                if node[0] == "Name":
                    name, use = node[1]
                    uses[use] = name
                    by_decl[p].append(use)

        if full:
            report = reference(signatures, uses, outer=self.external)
            visits = set(uses), set(report.bound), set(report.bound)
        else:
            self.names, visits = advance(self.names, signatures, uses)
            report = self.names.report()
        entries = [p for p, d in declarations.items() if d.name == "main"]
        if not entries:
            problems.add(Problem("missing entry", (1, 1), "main"))
        elif len(entries) == 1 and declarations[entries[0]].kind != "Int":
            problems.add(Problem("entry type", entries[0], "main"))
        report.problems.update(problems)
        diagnostics = tuple(report.display())
        result = Result(declarations, report.bound, report.typed, diagnostics, frozenset(), {})
        work = Work(changed, *visits, set(), set())
        if diagnostics:
            # 不完全なグラフを「到達不能」の根拠に使わない。直近の成功版は内部に保つ。
            return result, work

        graph = {p: frozenset(report.bound[u] for u in refs if report.bound[u] in declarations)
                 for p, refs in by_decl.items()}
        roots = frozenset(entries)
        if full:
            result.live = reachable(set(graph), graph, roots)
            result.code = {p: emit(declarations[p], report.bound) for p in result.live}
            work.revisited = set(graph)
            work.emitted = set(result.live)
            return result, work

        # 追加・削除された位置は存在しない版で孤立させ、第9章と同じ頂点集合にする。
        empty = dict.fromkeys(self.graph.keys() | graph.keys(), frozenset())
        live, region = edit(empty | self.graph, self.roots, self.live, empty | graph, roots)
        work.revisited = set(region)
        self.graph, self.roots, self.live = graph, roots, live
        result.live = live
        objects = {}
        for p in sorted(live):
            # 到達集合が同じでも、式の順序、重複、各参照の行き先が変われば命令を作り直す。
            key = declarations[p], tuple(report.bound[u] for u in by_decl[p])
            if p in self.objects and self.objects[p][0] == key:
                objects[p] = self.objects[p]
            else:
                objects[p] = key, emit(declarations[p], report.bound)
                work.emitted.add(p)
            result.code[p] = objects[p][1]
        self.objects = objects
        return result, work
