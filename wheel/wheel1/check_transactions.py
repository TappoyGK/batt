"""取引の開始、操作、確定、取り消しを、C の提供者を実際につないで確かめる。

    python3 -B wheel/wheel1/check_transactions.py <wheel1 の実行ファイル>

- 出口: 正常なら確定、fail なら取り消し。`or none` の不在は正常なので確定する。
- 停止: 開始できない、確定や取り消しを確かめられない、契約に反した。取引の中で反したときは、一度だけ取り消しを求めてから止まる。
- 二つの取引を続けて使う、複数のスレッドで同じ実体を使う。
- 設計側の bank の宣言から作ったヘッダーと提供者。
- 位置と作用の規則による受理と拒否。
"""
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import sys
import tempfile

from check_effects import CC, HERE, SAFE, asked, need, write

BANK = HERE.parent / "design" / "proposals" / "bank"

LEDGER = """type Reply ≔ Ok | Err(ℕ)
tx Ledger {
    total: ℕ

    fn add(n: ℕ): ℕ
        post ¬failed
        post after = before with { total ≔ before.total + n }
        post result = before.total + n
    fn draw(n: ℕ): Reply
        post failed ⇔ result ≠ Ok
        post result = Ok ⇒ n ≤ before.total
        post result = Ok ⇒ after = before with { total ≔ before.total − n }
    fn seek(n: ℕ): ℕ or none
        post ¬failed
        post after = before
}
"""
PLATFORM = """use ledger

entry fn move(db: ledger.Ledger; n: ℕ, m: ℕ): ℕ !{tx(db!add, db!draw)}
entry fn find(db: ledger.Ledger; n: ℕ): ℕ or none !{tx(db!seek)}
entry fn small(db: ledger.Ledger; n: ℕ): ℕ !{tx(db!add)}
entry fn twice(a: ledger.Ledger, b: ledger.Ledger; n: ℕ): ℕ !{tx(a!draw), tx(b!add)}
entry fn again(db: ledger.Ledger; n: ℕ): ℕ !{tx(db!seek), tx(db!add)}
"""
MOVES = """on bank

fn swap(s: tx ledger.Ledger; n: ℕ, m: ℕ): ledger.Reply !{s!add, s!draw}
    post failed ⇔ result ≠ ledger.Ok
    post result = ledger.Ok ⇒ after.s.total + m = before.s.total + n
"""
BODY = """on bank

impl fn swap(s: tx ledger.Ledger; n: ℕ, m: ℕ): ledger.Reply !{s!add, s!draw} {
    let _: ℕ ≔ s!add(n)
    s!draw(m)
}
"""
ENTRY = """on bank
use moves

impl fn move(db: ledger.Ledger; n: ℕ, m: ℕ): ℕ !{tx(db!add, db!draw)} {
    let r: ledger.Reply ≔ tx db as s {
        if n > 100 then fail ledger.Err(n) else moves.swap!(s; n, m)
    }
    match r {
        ledger.Ok ↦ 0
        ledger.Err(k) ↦ k + 1
    }
}

impl fn find(db: ledger.Ledger; n: ℕ): ℕ or none !{tx(db!seek)} {
    tx db as s { s!seek(n) }
}

impl fn small(db: ledger.Ledger; n: ℕ): ℕ !{tx(db!add)} {
    tx db as s {
        let k: ℕ ≔ s!add(n)
        let few: { m ∈ ℕ | m < 50 } ≔ k
        few
    }
}

impl fn twice(a: ledger.Ledger, b: ledger.Ledger; n: ℕ): ℕ !{tx(a!draw), tx(b!add)} {
    let first: ledger.Reply ≔ tx a as s { s!draw(n) }
    match first {
        ledger.Ok ↦ tx b as t { t!add(n) }
        ledger.Err(k) ↦ k
    }
}

impl fn again(db: ledger.Ledger; n: ℕ): ℕ !{tx(db!seek), tx(db!add)} {
    if let k: ℕ ≔ tx db as s { s!seek(n) } then tx db as s { s!add(k) } else 0
}
"""
FILES = {"ledger.tx.wh": LEDGER, "bank.platform.wh": PLATFORM, "moves.spec.wh": MOVES, "moves.wh": BODY, "main.entry.wh": ENTRY}

PROVIDER = r"""
#include "bank.platform.h"
#include "platform.h"
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Wheel_ledger_Ledger { pthread_mutex_t gate; int64_t total; char name; bool shut, lost; int begun, committed, undone; };
struct Wheel_ledger_Ledger__Tx { Wheel_ledger_Ledger *owner; int64_t work; };
static bool loud = true;
static void say(char c, const char *what) { if (loud) printf("%c%s ", c, what), fflush(stdout); }
Wheel_ledger_Ledger__Tx *Wheel_ledger_Ledger__begin(Wheel_ledger_Ledger *db) {
    if (db->shut) return nullptr;
    Wheel_ledger_Ledger__Tx *s = malloc(sizeof *s);
    if (s == nullptr) abort();
    pthread_mutex_lock(&db->gate);
    db->begun++;
    *s = (Wheel_ledger_Ledger__Tx){ db, db->total };
    say(db->name, "begin");
    return s;
}
static Wheel_Outcome done(Wheel_ledger_Ledger__Tx *s, bool keep) {
    Wheel_ledger_Ledger *db = s->owner;
    if (keep) db->total = s->work, db->committed++;
    else db->undone++;
    say(db->name, keep ? "commit" : "rollback");
    bool lost = db->lost;
    pthread_mutex_unlock(&db->gate);
    free(s);
    return lost ? Wheel_Unknown : keep ? Wheel_Committed : Wheel_RolledBack;
}
Wheel_Outcome Wheel_ledger_Ledger__commit(Wheel_ledger_Ledger__Tx *s) { return done(s, true); }
Wheel_Outcome Wheel_ledger_Ledger__rollback(Wheel_ledger_Ledger__Tx *s) { return done(s, false); }
Wheel_Int__Exit Wheel_ledger_Ledger_add(Wheel_Allocator *a, Wheel_ledger_Ledger__Tx *s, Wheel_Int n) {
    (void)a, say(s->owner->name, "add");
    s->work += n.small;
    return (Wheel_Int__Exit){ false, true, { .small = s->work } };
}
Wheel_ledger_Reply__Exit Wheel_ledger_Ledger_draw(Wheel_Allocator *a, Wheel_ledger_Ledger__Tx *s, Wheel_Int n) {
    (void)a, say(s->owner->name, "take");
    if (n.small > s->work) return (Wheel_ledger_Reply__Exit){ true, true, { .tag = Wheel_ledger_Reply__Case_Err, .as_Err = { .small = s->work } } };
    s->work -= n.small;
    return (Wheel_ledger_Reply__Exit){ false, true, { .tag = Wheel_ledger_Reply__Case_Ok } };
}
Wheel_Int__Exit Wheel_ledger_Ledger_seek(Wheel_Allocator *a, Wheel_ledger_Ledger__Tx *s, Wheel_Int n) {
    (void)a, say(s->owner->name, "seek");
    return (Wheel_Int__Exit){ false, n.small == s->work, { .small = s->work } };
}
static Wheel_Int whole(const char *text) { return (Wheel_Int){ .small = atoll(text) }; }
static void show(Wheel_Int__Exit e) {
    printf("%s ", e.failed ? "fail" : "ret");
    if (e.defined) printf("%lld", (long long)e.value.small);
    else printf("none");
}
static void *work(void *db) {
    for (int i = 0; i < 500; i++) {
        Wheel_Allocator *a = Wheel_Allocator__create();
        Wheel_bank__Entry_move(a, db, (Wheel_Int){ .small = i % 3 == 0 ? 101 : 3 }, (Wheel_Int){ .small = 2 });
        Wheel_Allocator__destroy(a);
    }
    return nullptr;
}
int main(int argc, char **argv) {
    static Wheel_ledger_Ledger a = { .name = 'a', .total = 10 }, b = { .name = 'b', .total = 1 };
    pthread_mutex_init(&a.gate, nullptr), pthread_mutex_init(&b.gate, nullptr);
    a.shut = getenv("SHUT") != nullptr, a.lost = getenv("LOST") != nullptr;
    if (argc < 2) return 2;
    if (strcmp(argv[1], "threads") == 0) {
        loud = false;
        pthread_t all[4];
        for (int i = 0; i < 4; i++) if (pthread_create(&all[i], nullptr, work, &a) != 0) return 2;
        for (int i = 0; i < 4; i++) pthread_join(all[i], nullptr);
        printf("%lld %d %d %d\n", (long long)a.total, a.begun, a.committed, a.undone);
        return 0;
    }
    Wheel_Allocator *m = Wheel_Allocator__create();
    Wheel_Int n = whole(argv[2]);
    show(strcmp(argv[1], "move") == 0 ? Wheel_bank__Entry_move(m, &a, n, whole(argv[3]))
       : strcmp(argv[1], "find") == 0 ? Wheel_bank__Entry_find(m, &a, n)
       : strcmp(argv[1], "small") == 0 ? Wheel_bank__Entry_small(m, &a, n)
       : strcmp(argv[1], "again") == 0 ? Wheel_bank__Entry_again(m, &a, n) : Wheel_bank__Entry_twice(m, &a, &b, n));
    printf(" | %lld %lld\n", (long long)a.total, (long long)b.total);
    Wheel_Allocator__destroy(m);
}
"""
RUNS = [  # 引数、環境、標準出力、止まるときの標準エラー
    ("move 5 3", {}, "abegin aadd atake acommit ret 0 | 12 1", ""),
    ("move 5 99", {}, "abegin aadd atake arollback ret 16 | 10 1", ""),
    ("move 101 1", {}, "abegin arollback ret 102 | 10 1", ""),
    ("find 10", {}, "abegin aseek acommit ret 10 | 10 1", ""),
    ("find 3", {}, "abegin aseek acommit ret none | 10 1", ""),
    ("small 2", {}, "abegin aadd acommit ret 12 | 12 1", ""),
    ("small 70", {}, "abegin aadd arollback", "violation"),
    ("again 10", {}, "abegin aseek acommit abegin aadd acommit ret 20 | 20 1", ""),
    ("again 3", {}, "abegin aseek acommit ret 0 | 10 1", ""),
    ("twice 4", {}, "abegin atake acommit bbegin badd bcommit ret 5 | 6 5", ""),
    ("twice 40", {}, "abegin atake arollback ret 10 | 10 1", ""),
    ("move 5 3", {"SHUT": "1"}, "", "did not begin"),
    ("move 5 3", {"LOST": "1"}, "abegin aadd atake acommit", "not confirmed as committed"),
    ("move 5 99", {"LOST": "1"}, "abegin aadd atake arollback", "not confirmed as rolled back"),
    ("small 70", {"LOST": "1"}, "abegin aadd arollback", "violation"),
    ("threads", {}, "1342 2000 1332 668", ""),
]


def headers(wheel, folder, out):
    (out / "include").mkdir(parents=True)
    for file in [*folder.glob("*.tx.wh"), *folder.glob("*.effect.wh"), *folder.glob("*.platform.wh")]:
        code, text, error = asked(wheel, "header", file.name, folder)
        need(code == 0, f"no header of {file}", error)
        (out / "include" / file.with_suffix(".h").name).write_text(text)
    return ["-I", out / "include", "-I", HERE / "include"]


def runs(wheel, root, name, options, flags):
    import os, subprocess
    folder, out = write(root / f"{name}-src", FILES), root / name
    include = headers(wheel, folder, out)
    code, text, error = asked(wheel, "app", *options, folder)
    need(code == 0, "no program", error)
    (out / "app.c").write_text(text)
    (out / "platform.c").write_text(PROVIDER)
    done = asked(*CC, *flags, *include, "-o", out / "app", out / "app.c", out / "platform.c", HERE / "allocator.c")
    need(done[0] == 0, f"{name}: clang", done[2])
    for given, env, wanted, stops in RUNS:
        got = subprocess.run([out / "app", *given.split()], capture_output=True, text=True, env={**os.environ, **env})
        ok = got.stdout.strip() == wanted and (stops in got.stderr and got.returncode < 0 if stops else got.returncode == 0)
        need(ok, f"{name}: {given} {env}", got.returncode, got.stdout, got.stderr, wanted)
    return len(RUNS)


# 設計側の bank。取引の本体だけを wheel で書く。
BANK_ENTRY = """on bank

impl fn transfer(db: ledger.Ledger; t: ledger.Request): ledger.Reply !{tx(db!debit, db!credit, db!accept)} {
    tx db as s {
        let ledger.Ok ≔ s!debit(t)?
        let ledger.Ok ≔ s!credit(t)?
        s!accept(t)
    }
}
impl fn refund(db: ledger.Ledger; t: ledger.Request): ledger.Reply !{tx(db!debit, db!credit, db!refund)} {
    tx db as s {
        let ledger.Ok ≔ s!debit(t)?
        let ledger.Ok ≔ s!credit(t)?
        s!refund(t)
    }
}
impl fn reject(db: ledger.Ledger; t: ledger.Request): ledger.Reply !{tx(db!reject)} {
    tx db as s { s!reject(t) }
}
"""


def bank(wheel, root):
    given = {x.name: x.read_text() for x in BANK.glob("*.wh")}
    folder, out = write(root / "bank-src", {**given, "main.entry.wh": BANK_ENTRY}), root / "bank"
    include = headers(wheel, folder, out)
    code, text, error = asked(wheel, "app", folder)
    need(code == 0, "bank: no program", error)
    (out / "app.c").write_text(text)
    done = asked(*CC, "-O1", *include, "-c", "-o", out / "app.o", out / "app.c")
    need(done[0] == 0, "bank: clang", done[2])
    return 1


# 規則。R は借りる側、E は入口の本体。受理なら空、拒否ならその理由。
STORE = """tx Store {
    n: ℕ
    fn get(k: ℕ): ℕ
        post ¬failed
    fn put(k: ℕ): ℕ
        post ¬failed
}
"""
LOG = "effect Log\nfn Log!put(k: ℕ): ℕ\n"


def one(bound, body, more={}, kind="a: store.Store, b: store.Store, l: log.Log"):
    return {**more, "store.tx.wh": STORE, "log.effect.wh": LOG,
            "host.platform.wh": f"use store\nuse log\nentry fn go({kind}; k: ℕ): ℕ !{{{bound}}}\n",
            "main.entry.wh": f"on host\n{'use both' if more else ''}\nimpl fn go({kind}; k: ℕ): ℕ !{{{bound}}} {{\n    {body}\n}}\n"}


BOTH = {"both.spec.wh": "on host\n\nfn both(s: tx store.Store; k: ℕ): ℕ !{s!get, s!put}\n",
        "both.wh": "on host\n\nimpl fn both(s: tx store.Store; k: ℕ): ℕ !{s!get, s!put} {\n    let _: ℕ ≔ s!get(k)\n    s!put(k)\n}\n"}
RULES = [
    ("one", one("tx(a!get)", "tx a as r { r!get(k) }"), ""),
    ("joint", one("tx(a!get, a!put)", "tx a as r { both.both!(r; k) }", BOTH), ""),
    ("wider", one("tx(a!get, a!put)", "tx a as r { r!get(k) }"), ""),
    ("both orders", one("tx(a!get), tx(b!put)", "let x: ℕ ≔ tx a as r { r!get(k) }\n    tx b as r { r!put(x) }"), ""),
    ("beside an effect", one("tx(a!get), l!put", "let x: ℕ ≔ tx a as r { r!get(k) }\n    l!put(x)"), ""),
    ("missing", one("tx(a!get)", "tx a as r { r!put(k) }"), "permission"),
    ("split", one("tx(a!get), tx(a!put)", "tx a as r { both.both!(r; k) }", BOTH), "permission"),
    ("other owner", one("tx(b!get)", "tx a as r { r!get(k) }"), "permission"),
    ("before it begins", one("tx(a!get)", "a!get(k)"), "effect"),
    ("the unstarted one inside", one("tx(a!get), tx(b!get)", "tx a as r { b!get(k) }"), "effect"),
    ("nested", one("tx(a!get), tx(b!get)", "tx a as r { tx b as q { q!get(k) } }"), "effect"),
    ("an effect inside", one("tx(a!get), l!put", "tx a as r { l!put(k) }"), "effect"),
    ("nothing inside", one("tx(a!get)", "tx a as r { 0 }"), "effect"),
    ("a limit not determined", {**one("tx(a!get)", "tx a as r { r!get(k) }"),
        "w.spec.wh": "on host\n\nfn w[E](a: store.Store; g: fn(ℕ): ℕ !E, k: ℕ): ℕ !E\n",
        "w.wh": "on host\n\nimpl fn w[E](a: store.Store; g: fn(ℕ): ℕ !E, k: ℕ): ℕ !E {\n    tx a as r { r!get(g!(k)) }\n}\n"}, "effect"),
    ("kept", one("tx(a!get)", "let q: store.Store ≔ tx a as r { r }\n    k"), "effect"),
    ("not in tx", one("a!get", "k"), "effect"),
    ("two owners in one", one("tx(a!get, b!get)", "k"), "effect"),
    ("a semicolon", {"m.spec.wh": "fn f(x: tx ℕ): ℕ\n", "m.wh": "impl fn f(x: tx ℕ): ℕ { 0 }\n"}, "syntax"),
]


def rule(wheel, root, i):
    name, files, wanted = RULES[i]
    code, _, error = asked(wheel, "check", write(root / f"rule{i}", files))
    need(code == (1 if wanted else 0) and (not wanted or f": {wanted}" in error), f"rule: {name}", code, error, wanted)
    return 1


TRANSFER = BANK.parents[1] / "examples" / "transfer"
DATABASE = TRANSFER.parent / "database"
P, F, I, L = "payment.spec.wh", "fees.spec.wh", "payment.wh", "ledger.tx.wh"
WRONG = [  # 振込の契約、本体、台帳の契約を一か所だけ誤らせたもの。どれも受理しない
    (P,"(if p = t.target then n else 0) −","(if p = t.target then n + 1 else 0) −"),(P,"(if p = t.source then n else 0)","(if p = t.source then n + 1 else 0)"),
    (P,"(if p = t.target then n else 0) −\n                        (if p = t.source then n else 0)","(if p = t.target then n else if p = t.source then −n else 0)"),
    (P,"after.s.balance[p] =\n","after.s.balance[p] + 1 =\n"),(F,"after.s.balance[p] + 1 =","after.s.balance[p] ="),(P,"balance[t.source] ≥ n","balance[t.source] > n"),
    (P,"balance[t.source] ≥ n","balance[t.target] ≥ n"),(P,"balance[p ∈ {t.source, t.target}]","balance[p ∈ {t.source}]"),(P,"{t.source, t.target} ⊆ (dom(before.s.balance) ∖ before.s.closed)","{t.source, t.target} ⊆ before.s.closed"),
    (I,"s!credit(t.target, n)?","s!credit(t.source, n)?"),(I,"    let ledger.Ok ≔ s!credit(t.target, n)?\n",""),(I,"s!debit(t.source, n)?","s!debit(t.target, n)?"),
    (L,"{ balance[p] ≔ before.balance[p] + n }","{ balance[p] ≔ before.balance[p] + n + 1 }"),(L,"{ balance[p] ≔ before.balance[p] − n }","{ balance[p] ≔ 0 }"),
    (P,"{t.source, t.target}] ≔\n                    before.s.balance[p]","{t.source, t.target}] ≔\n                    after.s.balance[p]")]


def examples(wheel, root):
    """設計側の振込の二つの例を、合計の保存まで含めて受理すること"""
    given = {x.name: x.read_text() for x in TRANSFER.glob("*.wh")}
    both = {**{k: given[k] for k in (F, "fees.wh", L)}, **{x.name: x.read_text() for x in DATABASE.glob("*.wh")}}
    for name, files in (("transfer", given), ("database", both)):
        code, _, error = asked(wheel, "check", write(root / f"example-{name}", files))
        need(code == 0, name, error)


def wronged(wheel, root, i):
    file, old, new = WRONG[i]
    given = {x.name: x.read_text() for x in TRANSFER.glob("*.wh")}
    need(old in given[file], f"wrong {i}: the example has changed")
    code, _, error = asked(wheel, "check", write(root / f"wrong{i}", {**given, file: given[file].replace(old, new, 1)}))
    need(code in (1, 3), f"wrong {i} is accepted", code, error, new)


def main():
    wheel = Path(sys.argv[1]).resolve()
    with tempfile.TemporaryDirectory() as where, ThreadPoolExecutor(6) as pool:
        root = Path(where)
        jobs = [pool.submit(runs, wheel, root, *x) for x in [("fast", [], ["-O2"]), ("direct", ["--direct"], ["-O0"]), ("safe", [], SAFE)]]
        jobs += [pool.submit(bank, wheel, root), pool.submit(examples, wheel, root)] + [pool.submit(wronged, wheel, root, i) for i in range(len(WRONG))] + [pool.submit(rule, wheel, root, i) for i in range(len(RULES))]
        wrong = [str(x.exception()) for x in jobs if x.exception() is not None]
        need(not wrong, *wrong)
    print(f"transactions: {len(RUNS)} runs in 3 builds, the bank of the design, {len(RULES)} rules, the two transfers of the design, {len(WRONG)} wrong transfers")


if __name__ == "__main__":
    main()
