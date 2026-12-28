"""提案の .platform.wh から取引の C 宣言だけを取り出す。アプリの実装は入力にしない。"""
import argparse
from dataclasses import dataclass
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from check_declarations import FileReader
from check_effects import Rejected, Tx
from check_modules import InvalidModule
from check_names import public


class PlatformReader(FileReader):
    """提供宣言を入口の行番号に結び付ける。従来のシグネチャには混ぜない。"""
    def __init__(self, raw):
        super().__init__(raw)
        self.public = bytearray(raw)
        self.clauses = {}

    def declaration(self, role):
        entry = super().declaration(role)
        clauses = self.clauses[entry.line] = []
        while self.at() == "\n" and self.at(1) == "tx":
            self.take()
            start = self.token
            self.take("tx")
            self.take("(")
            members = self.series(self.name)
            self.take(")")
            self.take("by")
            clauses.append((start.line, members, self.name()))
            # 公開宣言の照合に既存のモデルを使う。後続の行・バイト位置を変えない。
            for i in range(start.start, self.token.start):
                if self.public[i] not in (10, 13):
                    self.public[i] = 32
        return entry


@dataclass(frozen=True)
class Binding:
    name: str
    slots: tuple   # 提供宣言の順に並べた、入口の実体引数の位置
    types: tuple   # 型の宣言元も含む
    where: str


@dataclass
class Platform:
    name: str
    public: str
    providers: dict
    routes: dict  # 入口の宣言行 → 公開上限の各 Tx → Binding


def bindings(filename, entry, clauses, sig, kinds):
    args = entry.signature[1][1:]
    names = [p[1] for p in args[0][1:]] if sig.effects else []
    result = {}
    for line, members, name in clauses:
        where = f"{filename}:{line}"
        if len(set(members)) != len(members) or not set(members) <= set(names):
            raise Rejected(f"{where}: invalid participants {members}")
        slots = tuple(names.index(m) for m in members)
        types = tuple(sig.effects[i] for i in slots)
        if any(kinds.get(t) != "tx effect" for t in types):
            raise Rejected(f"{where}: expected tx effect {members}")
        result.setdefault((name, slots), Binding(name, slots, types, where))
    return names, list(result.values())


def resolve(filename, entry, sig, kinds, names, candidates):
    def slot(ref):
        if ref[0] != "local" or ref[1] >= len(sig.effects):
            raise Rejected(f"{filename}:{entry.line}: expected effect argument")
        return ref[1]

    # 共有の作用変数でも、実体引数のない入口に取引は現れない。
    limit = sig.returns[1]
    if limit[0] != "limit":
        if sig.effects:
            raise Rejected(f"{filename}:{entry.line}: uninstantiated effect limit")
        return {}
    routes = {}
    groups = []
    for tag, *item in limit[1]:
        if tag == "tx":
            groups.append(Tx(frozenset((slot(ref), op) for _, ref, op in item[0])))
        if tag == "!" and kinds.get(sig.effects[slot(item[0])]) == "tx effect":
            raise Rejected(f"{filename}:{entry.line}: tx operation outside tx")
    for group in sorted(groups, key=lambda g: sorted(g.operations)):
        required = {i for i, _ in group.operations}
        if any(kinds.get(sig.effects[i]) != "tx effect" for i in required):
            raise Rejected(f"{filename}:{entry.line}: expected tx effect")
        exact = [b for b in candidates if required == set(b.slots)]
        choices = exact or [b for b in candidates if required < set(b.slots)]
        if len(choices) != 1:
            needed = ", ".join(names[i] for i in sorted(required))
            locations = ", ".join(f"{b.name} at {b.where}" for b in choices)
            raise Rejected(f"{filename}:{entry.line} {entry.name}: tx({needed}) requires one "
                           f"provider, got {len(choices)} {locations}".rstrip())
        routes[group] = choices[0]
    return routes


def analyze(path, raw=None):
    if not path.name.endswith(".platform.wh"):
        raise Rejected("expected .platform.wh")
    reader = PlatformReader(path.read_bytes() if raw is None else raw)
    unit = reader.unit(".platform.wh")
    files = {p.name: p for p in path.parent.iterdir()
             if p.name.endswith((".effect.wh", ".spec.wh"))}
    files[path.name] = reader.public.decode()
    pkg = public(files, path.name)
    plan = Platform(path.name.removesuffix(".platform.wh"), files[path.name], {}, {})
    for entry in unit.declarations:
        sig = pkg.signatures[f"{path.name}:{entry.line}"]
        names, candidates = bindings(path.name, entry, reader.clauses[entry.line], sig, pkg.kinds)
        for item in candidates:
            first = plan.providers.setdefault(item.name, item)
            if first.types != item.types:
                raise Rejected(f"{item.where}: conflicting provider {item.name} {item.types}, "
                               f"first declared at {first.where} {first.types}")
        plan.routes[entry.line] = resolve(path.name, entry, sig, pkg.kinds, names, candidates)
    return plan


def title(name):
    return name[0].upper() + name[1:]


def header(plan):
    out = ["#pragma once"]
    if not plan.providers:
        return out[0] + "\n"
    out.extend(["#include <stddef.h>", "", "typedef enum { Commit, Rollback } Decision;",
                "typedef enum { Committed, RolledBack, Unknown } Outcome;"])
    keywords = set(("alignas alignof auto bool break case char const constexpr continue default "
                    "do double else enum extern false float for goto if inline int long nullptr "
                    "register restrict return short signed sizeof static struct switch thread_local "
                    "true typedef typeof union unsigned void volatile while").split())
    reserved = keywords.union("Decision Outcome Commit Rollback Committed RolledBack Unknown size_t".split())

    def reserve(*names):
        for name in names:
            if name in reserved:
                raise Rejected("C name collision: " + name)
            reserved.add(name)

    reserve(title(plan.name))
    for _, _, name in sorted({t for p in plan.providers.values() for t in p.types}):
        reserve(name, name + "Tx")
        out.extend([f"typedef struct {name} {name};", f"typedef struct {name}Tx {name}Tx;"])
    fields = []
    for name, item in sorted(plan.providers.items()):
        if name in keywords:
            raise Rejected("C keyword: " + name)
        base = title(name)
        reserve(base + "Row", base + "Bindings", base + "Tx")
        args = [(t[2], f"arg{i}") for i, t in enumerate(item.types, 1)]
        params = ", ".join(f"{t} *{arg}" for t, arg in args)
        live = " ".join(f"{t} *{arg};" for t, arg in args)
        work = " ".join(f"{t}Tx *{arg};" for t, arg in args)
        missing = " || ".join(f"!{arg}" for _, arg in args)
        same = " && ".join(f"group.rows[i].{arg} == {arg}" for _, arg in args)
        out.extend(["", f"typedef struct {{ {live} }} {base}Row;",
                    f"typedef struct {{ const {base}Row *rows; size_t count; }} {base}Bindings;",
                    f"typedef struct {{ {work} void *state; }} {base}Tx;",
                    f"{base}Tx *{name}_begin({params});",
                    f"Outcome {name}_end({base}Tx *tx, Decision decision);",
                    f"static inline bool {name}_connected({base}Bindings group, {params}) {{",
                    f"    if (!group.rows || {missing}) return false;",
                    "    bool found = false;",
                    "    for (size_t i = 0; i < group.count; ++i) {",
                    f"        if ({same}) {{",
                    "            if (found) return false;",
                    "            found = true;",
                    "        }", "    }", "    return found;", "}"])
        fields.append(f"    {base}Bindings {name};")
    out.extend(["", "typedef struct {", *fields, f"}} {title(plan.name)};"])
    return "\n".join(out) + "\n"


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("platform", type=Path)
    parser.add_argument("--out", type=Path, help="生成先のディレクトリ。省略時は標準出力")
    args = parser.parse_args()
    try:
        plan = analyze(args.platform)
        text = header(plan)
    except (InvalidModule, Rejected, ValueError) as exc:
        parser.error(str(exc))
    if args.out:
        args.out.mkdir(exist_ok=True, parents=True)
        dest = args.out / (plan.name + ".h")
        dest.write_text(text)
        print(dest)
    else:
        print(text, end="")
