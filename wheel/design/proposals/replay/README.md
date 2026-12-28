# 提案　得点とリプレイを一つの取引で更新する

[main.entry.wh](main.entry.wh) の `turn(p, r; score, move)` は得点を保存してからリプレイに一手追加する。リプレイは二手で満杯になる。追加に失敗したら得点も変わらない。

## プラットフォーム側に一行加える

[arcade.platform.wh](arcade.platform.wh) の最後の行を提案する。

```text
entry fn turn(p: game.Progress, r: game.Replay; score: ℕ, move: game.Move): game.Reply
    !{tx(p!save, r!append)}
    tx(p, r) by saveTurn
```

- `!{tx(p!save, r!append)}` はアプリに与える許可。入口実装にも再掲する。ここだけから実体を共同確定できるとは判断しない。
- `tx(p, r) by saveTurn` はプラットフォームが提供する取引。括弧内はこの入口の実体引数。接続先の名前 `saveTurn` はプラットフォームの C 実装が供給する。アプリの入口実装には書かない。アプリからこの名前は参照できない。

[wheel/design/proposals/transactions.md](../transactions.md) の規則で、必要な実体の組に一致する提供者を選ぶ。ここでは `saveTurn` が一つだけある。

## 誰が何を結び付けるか

1. [game.effect.wh](game.effect.wh) は二つの操作を `tx effect` に属させる。[tx.py](../tx.py) がプラットフォームの提供宣言から `arcade.h` に `SaveTurnTx`、`saveTurn_begin`、`saveTurn_end` と接続検査を生成する。
2. ホストは [arcade.c](arcade.c) の `main` で `Progress` と `Replay` を別々に作り、共同確定できる組を `SaveTurnRow` の一行に置く。得点の実体 `pA` を `rA` とも `spare` とも組める。両方の行に同じ `&pA` を渡す。
3. [入口のテンプレート](turn.c.in) から生成した `turn.c` が、今回渡された二つの実体が一行で一致するかを入口の実行前に調べる。`pA` と `rB` を別々の行から取って組むことはできない。
4. `saveTurn_begin(p, r)` がロックを取り、二つの現在値をコピーする。`save(tx->arg1, score)` と `append(tx->arg2, move)` には作業用の実体を渡す。ホストは `tx->state` に反映先と作業用実体を保持する。
5. `append` の出口を保持して `saveTurn_end` を一度呼ぶ。`Commit` ならロック中に両方を書き戻す。`Rollback` なら両方を捨てる。読み手の `readBoth` も同じロックを取る。終了後は作業用実体に触れない。

| 試行 | 公開状態 | wheel の出口 |
| --- | --- | --- |
| `pA` と `rA` で二手目を保存 | 7 点から 10 点、二手目を追加 | `ret Saved` |
| 同じ組で 13 点にしてから追加に失敗 | 10 点、二手のまま | `fail Full` |
| 未登録の `pA` と `rB` | 開始前に接続を拒否 | なし |
| `pA` と `spare` で保存 | 13 点、予備に一手追加。元の履歴は二手のまま | `ret Saved` |
| `pB` と `rB` で開始不能または確定拒否を注入 | 20 点、空のまま | なし |
| `pB` と `rB` で確定後に応答を失う | 23 点、一手追加済み | なし。ホストに未確認と報告して打ち切る |

## 手元での確認

リポジトリのルートで実行する。

```sh
python3 -B wheel/design/proposals/replay/check.py --out tmp/wheel-replay-proposal
```

三つの `.wh` を読み、設計側の名前解決・作用検査を使う。提供者の節はこの試案の読み取り処理だけが扱う。出力先の `arcade.h`、`turn.h` と `turn.c` を開くと接続先と操作列を確認できる。Clang の `-O0` と `-O2` で動かし、提供者の欠落・分割・誤指定・重複も検査する。

これは試案を比較するための専用スクリプトで、wheel0 と wheel1 は使わない。`game.h` の C 型、取引の制御を担う `turn.c.in`、プラットフォームの `arcade.c` は手書き。入口の本体で扱えるのは `save` の結果を捨てて末尾で `append` を呼ぶ形に限る。任意の型や契約を検査する機能はない。

この例では一つの入口に一つの取引、各型の実体は取引ごとに一つ、得点は `unsigned` に収まるものとした。二つの書き戻しが一組に見えるのは、全員が同じロックを守るためである。独立した二つのサービスが個別に確定する場合、この登録だけでは共同確定を提供できない。
