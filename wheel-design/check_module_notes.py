"""wheel 第14章の旧案用。公開宣言の抜粋と、その利用箇所の差分検査を照合する。"""

import argparse
from dataclasses import dataclass, replace
from itertools import product

from check_proofs import NATURAL, X, Y, Unproved, add, check_hit_chain


class InvalidModule(Exception):
    pass


PROOFS = {
    "expanded": ((X, Y), (add(X, Y),), (add(Y, X),), (Y, X)),
    "short": ((X, Y), (Y, X)),
    "invalid": ((X, Y), (X,), (Y, X)),
}
CLIENTS = ("call", "proof", "rule")
ROOTS = {"call": "remaining", "proof": "noGain", "rule": "post"}
ARGS = "h: Health, hits: Set[world.Bullet], power: hits → Damage"


@dataclass(frozen=True)
class Module:
    armor: int = 1
    body: str = "each"
    proof: str = "expanded"
    export_bound: bool = True
    nonempty: bool = False

    def execute(self, hp, powers):
        if self.body == "each":
            for d in powers:
                hp = max(0, hp - max(0, d - self.armor))
            return hp
        if self.body == "group":
            return max(0, hp - sum(max(0, d - self.armor) for d in powers))
        assert self.body == "raw"
        return max(0, hp - max(0, sum(powers) - self.armor))


@dataclass(frozen=True)
class Fact:
    text: str
    uses: tuple = ()


def declarations(m):
    # 名前解決後の宣言に相当する小さな表。uses はこの例で読んだ公開情報。
    condition = "\n    pre ¬empty(hits)" if m.nonempty else ""
    result = {
        "world.Bullet": Fact("pub entity world.Bullet"),
        "Health": Fact("pub type Health ≔ Hp(ℕ)"),
        "Damage": Fact("pub type Damage ≔ Power(ℕ)"),
        "points": Fact("pub fn points(h: Health): ℕ ≔ match h { Hp(n) ↦ n }",
                       ("Health",)),
        "loss": Fact("pub fn loss(d: Damage): ℕ ≔ "
                     f"match d {{ Power(n) ↦ max(0, n − {m.armor}) }}", ("Damage",)),
        "remaining": Fact(f"pub fn remaining({ARGS}): Health{condition}",
                          ("world.Bullet", "Health", "Damage")),
        "post": Fact("    post result = Hp(max(0, points(h) − ∑(b ∈ hits) loss(power[b])))",
                     ("remaining", "points", "loss")),
    }
    if m.export_bound:
        result["noGain"] = Fact(f"pub proof noGain({ARGS}){condition}\n"
                                "    post points(remaining(h, hits, power)) ≤ points(h)",
                                ("remaining", "points"))
    return result


def validate_exports(facts):
    for name, item in facts.items():
        for dep in item.uses:
            if dep not in facts:
                raise InvalidModule((name, dep))


def publish(m):
    # この模型だけの有限検査。実際の任意精度の型についての証明とは区別する。
    check_hit_chain(PROOFS[m.proof], NATURAL)
    for n in range(int(m.nonempty), 4):
        for powers in product(range(5), repeat=n):
            loss = sum(max(0, d - m.armor) for d in powers)
            for hp in range(11):
                actual = m.execute(hp, powers)
                if actual != max(0, hp - loss) or not 0 <= actual <= hp:
                    raise InvalidModule((hp, powers, actual))
    facts = declarations(m)
    validate_exports(facts)
    return facts


def view(facts, client):
    root = ROOTS[client]
    if root not in facts:
        # 欠けた公開名への問い合わせも結果の再利用に影響する。
        return (f"missing combat.{root}",)
    pending = [root]
    selected = set()
    while pending:
        name = pending.pop()
        if name not in selected:
            selected.add(name)
            pending.extend(facts[name].uses)
    return tuple(item.text for name, item in facts.items() if name in selected)


def check_client(m, client):
    # この小さな例での再検査の基準。依存表や前の答えは使わない。
    if client == "call":
        return "empty input rejected" if m.nonempty else "empty input accepted"
    if client == "proof":
        # 命中が二発ある箇所で、証明を明示的に名前で指定する。
        return "bound established" if m.export_bound else "no public proof"
    assert client == "rule"
    prediction = max(0, 10 - sum(max(0, n - m.armor) for n in (3, 4)))
    return "prediction matches" if prediction == 5 else "prediction failed"


def update(old, current, verified, previous):
    if current not in verified:
        raise InvalidModule("provider not verified")
    reads = {c for c in CLIENTS if view(verified[old], c) != view(verified[current], c)}
    reuse = previous.copy()
    for c in reads:
        reuse[c] = check_client(current, c)
    return reuse, reads


def check_all():
    versions = [Module(*v) for v in product(range(3), ("each", "group", "raw"),
                                           PROOFS, (False, True), (False, True))]
    verified = {}
    for m in versions:
        try:
            verified[m] = publish(m)
        except (Unproved, InvalidModule):
            pass
        assert (m in verified) == (m.proof != "invalid" and (m.body != "raw" or m.armor == 0))

    # 宣言に非公開の名前を紛れ込ませても、抜粋で隠して通すことはできない。
    broken = declarations(Module())
    broken["post"] = Fact("    post result = internal(...)", ("internal",))
    try:
        validate_exports(broken)
    except InvalidModule as exc:
        assert exc.args == (("post", "internal"),)
    else:
        raise AssertionError("private name escaped")

    total = blocked = 0
    for old in verified:
        previous = {c: check_client(old, c) for c in CLIENTS}
        for current in versions:
            try:
                result, reads = update(old, current, verified, previous)
            except InvalidModule:
                assert current not in verified
                blocked += 1
                continue
            assert result == {c: check_client(current, c) for c in CLIENTS}
            input_changed = old.nonempty != current.nonempty
            assert ("call" in reads) == input_changed
            assert ("proof" in reads) == (old.export_bound != current.export_bound
                                          or (current.export_bound and input_changed))
            assert ("rule" in reads) == (old.armor != current.armor or input_changed)
            total += 1
    assert (len(verified), total, blocked) == (56, 3136, 2912)

    base = Module()
    assert base.execute(10, (3, 4)) == 5
    assert replace(base, armor=2).execute(10, (3, 4)) == 7
    assert replace(base, body="raw").execute(10, (3, 4)) == 4
    # 引数・結果の型は同じで、参照先の公開等式だけが変わる。
    assert verified[base]["post"] == verified[replace(base, armor=2)]["post"]
    for key in CLIENTS:
        assert view(verified[base], key) == view(verified[replace(base, body="group")], key)
    print("exports: private name rejected, 56 of 108 providers passed finite checks")
    print("changes:", total, "match full checks,", blocked, "blocked at provider")
    print("HP: original 5, armor changed 7, incorrect aggregation 4 rejected")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--view", choices=CLIENTS, help="combat の公開宣言の抜粋を表示")
    parser.add_argument("--armor", type=int, choices=range(3), default=1)
    parser.add_argument("--nonempty", action="store_true", help="命中を 1 件以上に限定")
    args = parser.parse_args()
    if args.view:
        module = Module(armor=args.armor, nonempty=args.nonempty)
        print("\n".join(view(publish(module), args.view)))
    else:
        check_all()
