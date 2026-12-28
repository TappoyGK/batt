# 得点と操作履歴の一括保存

[取引の宣言](game.tx.wh)で `Game` に得点と履歴を置く。[プラットフォーム](arcade.platform.wh)が Game を一つ渡し、[入口](main.entry.wh)で保存の順序を決める。

```wheel
tx g as s {
    let _: ℕ ≔ s!save(score)
    s!append(move)
}
```

[生成器](check.py) は入口と実装の署名、操作の上限、取引の受け手を照合する。上の形の構文木を読み、[終了処理](turn.c.in)を含む C コードを出力して、[手書きの提供者](arcade.c)とコンパイルする。ヘッダーは [game.tx.wh](game.tx.wh) だけから生成する。

| 操作 | 公開状態 | 呼び出し側 |
| --- | --- | --- |
| 得点 7、履歴 [Left] から 10 と Right を保存 | 10 と [Left, Right] | `ret Saved` |
| 続けて 13 を保存、履歴が満杯 | 10 と [Left, Right] のまま | 取り消しを確認して `fail Full` |
| 別の実体で開始失敗 | 20 と空の履歴のまま | 本体も終了処理も呼ばない |
| 同じ実体で確定拒否 | 20 と空の履歴のまま | 出口を渡さない |
| 23 と Right を確定後、確認だけ喪失 | 23 と [Right] | 出口を渡さず打ち切る。再実行しない |

リポジトリのルートで `python3 -B wheel/design/proposals/replay/check.py` を実行する。`--out` にディレクトリを指定するとヘッダー、入口の C、実行ファイルを残す。試作の範囲は[接続の説明](../transactions.md)を参照。
