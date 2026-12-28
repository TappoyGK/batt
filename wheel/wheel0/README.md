# wheel0 を実装する

**通常の `effect` の実装は [wheel/wheel0/implementation.md の手順 7](implementation.md#7-通常の-effect-を-c-に接続する) から始める。** 初版では `Fs` の読み書きを通す。`tx` は初版後に扱う。手書き C との比較は[手順 8](implementation.md#命中の測定結果) で命中処理だけを測り、実用性能の目標は未達である。

wheel0 は batt で書く初代 wheel コンパイラ。wheel1 をビルドし、動作を確認するところまでを担う。セルフホスト以降の実装先は wheel1 である。

## 作業を始める

**wheel0 を最初から追う場合は、依存先の実装を渡さずに [client.wh](../design/conformance/readings/client.wh) を検査する。** 同じソースの同じ束縛に対し、公開宣言を替えるだけで所属検査が 1 個から 0 個になるところまでを最初の変更とする。

リポジトリ直下で実行する。batt 0.3.3 を使う。`tmp/batt` がなければ C23 を扱える環境で `make` を実行する。

```sh
tmp/batt version
tmp/batt check wheel/wheel0
tmp/batt run wheel/wheel0 -- help
python3 -B wheel/design/check_conformance.py --case integerHeader --case naturalHeader --requests
```

[batt.toml](batt.toml) が sys プラットフォームを選び、[main.p.bt](main.p.bt) がコマンドの入口になる。実装済みの範囲は[手順 2](implementation.md#2-四つの出口を生成した-c-で確かめる)まで。手順 3 では wheel で書いた [wheel1](../wheel1/) をビルドし、[C 出力と入口](implementation.md#c-出力と入口)までつながった。[手順 4](implementation.md#結果) でセルフホストし、以後は [wheel/Makefile](../Makefile) が保存した種からコンパイラを作る。[手順 5](implementation.md#五層と最適化の結果) の命中処理と、`tx` を除く[手順 6](implementation.md#適合例の結果)、通常の effect を C に接続する[手順 7](implementation.md#接続の結果) まで通り、[対戦ゲーム](implementation.md#対戦ゲームの結果)も C のプラットフォームから動く。最後のコマンドは期待値を含まない入力を表示する。初回は次の三つを読めば、実装範囲と合否が分かる。

1. [wheel/wheel0/implementation.md](implementation.md#1-公開宣言から検査を決める) の手順 1 で、読む仕様と作業の区切りを確認する。
2. [wheel/design/conformance/README.md](../design/conformance/README.md#最初に比較する三つの書き方) で、二つの公開宣言と呼び出し側を比べる。
3. [wheel/design/conformance/cases.json](../design/conformance/cases.json) の対象ケースで、処理系から取り出す結果を確認する。比較は [check_conformance.py](../design/check_conformance.py) が行う。

## 判断の根拠

| 判断すること | 読むもの |
| --- | --- |
| 入力の意味、受理、拒否、残す検査 | [wheel/design/roadmap.md](../design/roadmap.md#第3段階の言語仕様) から該当する仕様 01〜10 を引く。具体例では仕様と人が書いた期待値の両方を満たす |
| その設計を選んだ理由 | [wheel/design/README.md](../design/README.md#草案の目次) から該当する章だけを読む。草案には検討中の案、採用しなかった案、省略した定義もある |
| 変換の条件と各層が渡す情報 | [wheel/design/ir.md](../design/ir.md#全体構成) と [wheel/wheel0/optimization.md](optimization.md)。Python の照合モデルは例を調べるために使える |
| batt 自身の制約 | [docs/spec.md](../../docs/spec.md)、[docs/cli.md](../../docs/cli.md)、[docs/platform.md](../../docs/platform.md)。wheel 用の規則を batt の構文から推定しない |

仕様と期待値が矛盾したら、最小の入力、双方の根拠、結果が分かれる点を記録する。言語の意味を変更する判断は設計側に戻す。モデルの挙動に合わせて仕様や期待値を書き換えない。未対応の入力は、言語上の拒否や証明成功と区別して報告する。

## 実装で守ること

- **公開仕様だけで利用側を判断できる。** 作者が書く `.spec.wh` と実装のシグネチャを照合する。依存先の本体にしかない事実は、受理後の最適化で使える。利用側の検査にその本体を要求しない。
- **仕様を直接書ける。** 明示した型、契約、Unicode の記号を保つ。個体を添字として公開しない。値を不変として扱い、配置、複製、実行順、数値幅を処理系が選ぶ。数学的な整数の値域を C の整数幅で制限しない。
- **標準ライブラリは同梱しない。** 組み込みの範囲は [wheel/design/spec/06-operations.md](../design/spec/06-operations.md#組み込みにする判断基準) に従う。`max`、`image`、`len` も宣言と意味を調べる。処理系内部の補助関数を利用側の名前空間に足さない。
- **観測できる振る舞いを保つ。** 不在を値にしない。正常・異常と値の有無、違反位置、取引の境界を区別する。外部実装には宣言した契約を仮定する。利用者に単体テストの手書きや配置指定を求めない。

モジュール分割、構文木や中間表現のデータ構造、各層を通す回数、証明・費用評価の実装、C の内部表現、CLI の名前は実装者が決める。変更ごとに再現コマンド、対象入力、得た結果、まだ判定できない範囲を残す。最適化の変更では、変換を許す根拠と採用した理由を両方示す。
