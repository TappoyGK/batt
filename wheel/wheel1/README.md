# wheel1 を開発する

wheel1 は、wheel で書いた wheel のコンパイラである。保存した種 [bootstrap](../bootstrap/) から Clang だけで作る。batt で書いた初代の wheel0 は、役目を終えたので削除した。

ソースには、種が読める書き方を使う。新しい構文をソースで使うときは、それを読める世代を先に種にする。

```sh
make -C wheel                       # tmp/wheel/wheel を作る
make -C wheel quick                 # 変更を試すためのコンパイラ tmp/wheel/quick を作る。変わった所だけを作り直す
make -C wheel check                 # 今のソースを検査する。変わらない関数は調べ直さない
make -C wheel selfhost              # 自分で作り直しても同じ C が出ることを確かめる
make -C wheel update-bootstrap      # 今のコンパイラを次の種にする
tmp/wheel/wheel check <フォルダー>
tmp/wheel/wheel explain <フォルダー>  # unproven なら、示せない部分と使える条件も出す
python3 -B wheel/wheel1/check_all.py --quick tmp/wheel/wheel    # 日常の検査。約 20 秒
python3 -B wheel/wheel1/check_all.py tmp/wheel/wheel            # リリース前の検査
```

日常の変更では `--quick` を使う。手で書いた例は全部流し、自動で作る入力は 1/20 にする。サニタイザ、最適化の設定違い、Python のモデルで wheel1 全体を読む照合は省く。一つの検査が 20 秒を超えたら失敗にする。省いた分と性能の測定は、リリース前に行う。

macOS では、プログラムの起動に 1 回 1 ミリ秒ほど、新しい実行ファイルの初回起動に 0.2 秒ほどかかり、起動は並列にしても速くならない。そこで `--quick` は、起動したプログラムを [serve.c](quick/serve.c) で続けて使い、C が前と同じなら [clang](quick/clang) が前の実行ファイルを使う。検査を加えるときは、小さな入力ごとの起動に [amount.py](amount.py) の `run` を使う。

次にすることは [implementation.md のこれからの順序](implementation.md#これからの順序)、仕様のどこまでを実装したかは [features.md](features.md)、設計側に確認したいことは [questions.md](questions.md)、これまでの結果は [implementation.md](implementation.md)、最適化と測定の手順は [optimization.md](optimization.md) にある。

## 判断の根拠

| 判断すること | 読むもの |
| --- | --- |
| 入力の意味、受理、拒否、残す検査 | [wheel/design/roadmap.md](../design/roadmap.md#第3段階の言語仕様) から該当する仕様 01〜10 を引く。具体例では仕様と人が書いた期待値の両方を満たす |
| その設計を選んだ理由 | [wheel/design/README.md](../design/README.md#草案の目次) から該当する章だけを読む。草案には検討中の案、採用しなかった案、省略した定義もある |
| 変換の条件と各層が渡す情報 | [wheel/design/ir.md](../design/ir.md#全体構成) と [wheel/wheel1/optimization.md](optimization.md)。Python の照合モデルは例を調べるために使える |

仕様と期待値が矛盾したら、最小の入力、双方の根拠、結果が分かれる点を記録する。言語の意味を変更する判断は設計側に戻す。モデルの挙動に合わせて仕様や期待値を書き換えない。未対応の入力は、言語上の拒否や証明成功と区別して報告する。

## 実装で守ること

- **公開仕様だけで利用側を判断できる。** 作者が書く `.spec.wh` と実装のシグネチャを照合する。依存先の本体にしかない事実は、受理後の最適化で使える。利用側の検査にその本体を要求しない。
- **仕様を直接書ける。** 明示した型、契約、Unicode の記号を保つ。個体を添字として公開しない。値を不変として扱い、配置、複製、実行順、数値幅を処理系が選ぶ。数学的な整数の値域を C の整数幅で制限しない。
- **標準ライブラリは同梱しない。** 組み込みの範囲は [wheel/design/spec/06-operations.md](../design/spec/06-operations.md#組み込みにする判断基準) に従う。`max`、`image`、`len` も宣言と意味を調べる。処理系内部の補助関数を利用側の名前空間に足さない。
- **観測できる振る舞いを保つ。** 不在を値にしない。正常・異常と値の有無、違反位置、取引の境界を区別する。外部実装には宣言した契約を仮定する。利用者に単体テストの手書きや配置指定を求めない。

モジュール分割、構文木や中間表現のデータ構造、各層を通す回数、証明・費用評価の実装、C の内部表現、CLI の名前は実装者が決める。変更ごとに再現コマンド、対象入力、得た結果、まだ判定できない範囲を残す。最適化の変更では、変換を許す根拠と採用した理由を両方示す。
