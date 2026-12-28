"""第18章の明示した取引の範囲を、振込と対戦の例で照合する。"""
from dataclasses import dataclass
from itertools import product
from pathlib import Path
import re

from check_effects import Tx, check_limit, effect_declarations, parse
from check_modules import read_entry
from check_transactions import (
    FAILED_IFF_ERR, NORMAL, State, Store, Violation, check_context, fail, normal, submit, transfer,
)


ROOT = Path(__file__).parent / "examples" / "turns"


def check_declarations():
    platform, main = read_entry(ROOT / "main.entry.wh", "matchday")
    effect = (ROOT / "game.tx.wh").read_text(encoding="utf-8")
    assert "use game" in platform.splitlines()
    kinds, ops = effect_declarations(effect, "game")
    assert kinds == {"game.Progress": "tx", "tx game.Progress": "active"}
    assert "    fn save(score: Score): Score or none" in effect.splitlines()
    assert "        failed ⇔ ¬defined" in effect.splitlines()
    assert "    failed ⇔ ¬defined" in platform.splitlines()

    def declaration(source):
        # 第16章のモデルに渡す前に、この例の結果の不在と作用の上限を分離する。
        line, = [s for s in source.replace("\n    !{", " !{").splitlines()
                 if s.startswith(("entry fn ", "impl fn "))]
        signature, optional, limit = line.partition(" or none ")
        assert optional and limit.startswith("!{")
        return parse(signature + " " + limit, ops, set())

    entry, _, _ = declaration(platform)
    implementation, _, resolve = declaration(main)
    assert entry == implementation and entry.result == "game.Step"
    body = main.split("\n{\n", 1)[1]
    owner, = re.findall(r"tx (\w+) as s \{ s!save\(total\) \}\?", body)
    required = {Tx(frozenset({resolve(owner + "!save")}))}
    check_limit(required, entry.allowed)
    assert required == entry.allowed
    check_context(required, entry.effects, kinds, ("game",), False)
    print("turn: platform and entry agree on signature, optional result and save operation")


def pair(db, amounts):
    # 二件とも同じ取引に参加する。途中で失敗すれば残りは実行しない。
    for amount in amounts:
        reply = db.call(lambda: transfer(db, amount, False, False), FAILED_IFF_ERR)
        assert reply == normal("Ok")
    return normal("Ok")


def check_bank():
    cases = differences = 0
    for balance, first, second in product(range(11), range(1, 6), range(1, 6)):
        initial = State(balance, 0)
        amounts = first, second
        together = Store(initial)
        result = together.tx(lambda: together.call(lambda: pair(together, amounts), FAILED_IFF_ERR))
        enough = first + second <= balance
        target = State(balance - first - second, first + second, ("accepted",) * 2)
        assert result == (normal("Ok") if enough else fail("Insufficient"))
        assert together.visible == (target if enough else initial)
        assert together.publications == ([target] if enough else [])

        # 同じ transfer を今度は別々の tx で呼ぶ。拒否記録のない場合を比べる。
        separate = Store(initial)
        ledger = Store(initial)
        expected = initial
        transfers = []
        receipts = []
        for amount in amounts:
            approved = expected.source >= amount
            result = separate.tx(lambda: separate.call(
                lambda: transfer(separate, amount, False, False), FAILED_IFF_ERR))
            assert result == (normal("Ok") if approved else fail("Insufficient"))
            reply = ledger.call(
                lambda: submit(ledger, lambda: transfer(ledger, amount, False, False)), NORMAL)
            assert reply == normal(*result.values)
            if approved:
                expected = State(expected.source - amount, expected.target + amount,
                                 expected.history + ("accepted",))
                transfers.append(expected)
                receipts.append("accepted")
            else:
                receipts.append(("rejected", "Insufficient"))
            assert separate.publications == transfers
            assert separate.visible == expected
            assert ledger.visible == State(expected.source, expected.target, tuple(receipts))
            assert len(ledger.publications) == len(receipts)
        assert (together.visible != separate.visible) == (not enough and min(amounts) <= balance)
        differences += int(together.visible != separate.visible)
        cases += 1
    print(f"bank: {cases} input pairs, {differences} different final states, submit checked")


@dataclass(frozen=True)
class Move:
    reward: int
    last: bool
    saved: bool


def save(db, total, available):
    assert db.active
    db.work = total
    result = normal(total) if available else fail()
    result.check(failed_iff=lambda defined: not defined)
    return result


def turn(db, score, move):
    total = score + move.reward
    saved = db.tx(lambda: db.call(lambda: save(db, total, move.saved), defined=None))
    if not saved.values:
        return saved
    return normal(("Done" if move.last else "Next", saved.values[0]))


def run_session(db, moves, *, bad_result_at=None, lost_output_at=None):
    # 入口が戻るまで次の入力を消費せず、未確定の結果を画面に渡さない。
    score = db.visible
    outputs = []
    for index, move in enumerate(moves):
        previous = len(db.publications)

        def entry():
            result = turn(db, score, move)
            assert not db.active and len(db.publications) == previous + int(move.saved)
            assert db.visible == (score + move.reward if move.saved else score)
            if index == bad_result_at:
                result = normal(("Next", score + move.reward + 1))
            result.check(failed_iff=lambda defined: not defined)
            if result.values:
                expected = ("Done" if move.last else "Next", score + move.reward)
                if result.values != (expected,):
                    raise Violation("post")
            return result

        result = db.call(entry, defined=None)
        if result.failed:
            assert not result.values and db.visible == score
            assert len(db.publications) == previous
            break
        (direction, score), = result.values
        assert db.visible == score and len(db.publications) == previous + 1
        if index == lost_output_at:
            break
        outputs.append((direction, score))
        if direction == "Done":
            break
    return outputs


def check_game():
    choices = [Move(*args) for args in product((0, 1, 3), (False, True), (False, True))]
    cases = 0
    for size in range(5):
        for moves in product(choices, repeat=size):
            # 最初の保存失敗または最終手までの接頭列から期待値を直接計算する。
            stop = next((i + int(m.saved) for i, m in enumerate(moves)
                         if m.last or not m.saved), size)
            scores = [10 + sum(m.reward for m in moves[:n]) for n in range(1, stop + 1)]
            expected = [("Done" if m.last else "Next", s) for m, s in zip(moves, scores)]
            db = Store(10)
            assert run_session(db, moves) == expected
            assert db.publications == scores
            assert db.work == db.visible == (scores[-1] if scores else 10)
            cases += 1

    moves = [Move(3, False, True), Move(2, False, True), Move(7, True, True)]
    db = Store(10)
    try:
        run_session(db, moves, bad_result_at=1)
    except Violation as exc:
        assert exc.args == ("post",)
    else:
        raise AssertionError("bad second result went undetected")
    # 入口の事後条件を調べる時点で、二手目の tx はすでに確定した。
    assert db.visible == db.work == 15 and db.publications == [13, 15]

    db = Store(10)
    assert run_session(db, moves, lost_output_at=1) == [("Next", 13)]
    assert db.visible == 15 and db.publications == [13, 15]

    # 二度の保存を同じ tx に含めれば、二手目の失敗で一手目の保存も消える。
    def both_moves():
        score = 10
        for move in (moves[0], Move(2, True, False)):
            total = score + move.reward
            reply = grouped.call(lambda: save(grouped, total, move.saved), defined=None)
            assert grouped.visible == 10 and not grouped.publications
            score, = reply.values
        raise AssertionError("expected failure on second move")

    grouped = Store(10)
    assert grouped.tx(both_moves) == fail()
    assert grouped.visible == grouped.work == 10 and not grouped.publications
    print(f"game: {cases} input sequences, contract violation, lost output and grouped moves OK")


if __name__ == "__main__":
    check_declarations()
    check_bank()
    check_game()
