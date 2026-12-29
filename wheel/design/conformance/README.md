# wheel 処理系の適合例

[入力と期待結果](cases.json)　[照合コマンド](../check_conformance.py)　[Python の照合モデル](../case_model.py)　[設計と実装の計画](../roadmap.md)

[言語仕様](../roadmap.md#第3段階の言語仕様)を別々に実装した処理系が、同じ入力に対して判断を揃えられるかを調べる。判定の根拠は各仕様と人が書いた `expect` に置く。Python モデルの出力から期待値を作り直す手順は設けない。利用者のプログラムには適合例のための宣言を追加しない。

## 最初に比較する三つの書き方

[`reading.read` の公開仕様](readings/reading.spec.wh)は、`present` が値の有無を、`broken` が失敗の有無を決めると定める。値があれば引数 `n` と等しい。[実装](readings/reading.wh)は四つの出口を持つ。[呼び出し側](readings/client.wh)の三関数は同じ戻り型を宣言し、結果の受け方だけを変えている。

| 取引外で `read` が返す出口 | `forward` は末尾で委譲 | `receive` は `ℤ` で受ける | `narrow` は `ℕ` で受ける |
| --- | --- | --- | --- |
| `ret 3` | `ret 3` | `ret 3` | `ret 3` |
| `fail 3` | `fail 3` | `ret 3` | `ret 3` |
| `ret none` | `ret none` | `ret none` | `ret none` |
| `fail none` | `fail none` | `fail none` | `fail none` |
| `ret −1` または `fail −1` | そのまま | `ret −1` | 最初の `let` で所属違反 |

[出口の規則](../spec/07-evaluation.md)により、`?` は不在の出口をそのまま渡す。値があれば、取引外で受け取った後の末尾式 `value` は正常にその値を返す。所属に違反した経路ではその末尾式に達しない。

- `integerHeader` は依存先の [`ℤ or none` の宣言](readings/reading.spec.wh)だけを渡す。`narrow` の最初の `let` に所属検査が一つ残り、次の `let` は通過済みの事実を使える。
- `naturalHeader` は同じ呼び出し側に [`ℕ or none` の宣言](natural/reading.spec.wh)を渡す。最初から所属を保証できる。どちらの入力にも `reading.wh` は含めない。
- `fourExits` は提供側の実装を加える。先の三関数について `n = 3` の全四経路を照合し、`narrow` では負の値での正常・異常と、負の引数でも値を受け取らない `fail none` を加えた計 15 呼び出しを調べる。

### 所属検査と契約の検査

`checks` で照合するのは、値を受け渡す位置に残る所属検査である。提供側が `read` の出口で検査する `defined`、`failed`、`post` の節数は含めない。契約そのものは[wheel/design/spec/08-contracts.md](../spec/08-contracts.md) 第2節の順序で守る必要がある。

例えば `present` が真、`broken` が偽の枝は非公開の `keep(n)` に末尾委譲する。`keep` は転送先の検査を試すために `may fail` を宣言している。戻り型 `ℤ` により、出口に達すれば値がある。正常か異常か、その値が n と等しいかは宣言からは分からない。提供側で本体から示せれば検査を省ける。未確認なら `failed ⇔ broken` と `post result = n` をその出口で検査する。利用側が `keep` の本体を読む必要はない。

元の 15 呼び出しではこの二つの節は破れない。検査の有効性は [reading.wh](readings/reading.wh) を一箇所ずつ変え、`read(3, true, false)` で別に確かめられる。

| 変更 | 判定と [reading.spec.wh](readings/reading.spec.wh) での位置 |
| --- | --- |
| `read` の `else keep(n)` を `else fail n` に替える | 入力と枝の条件だけで反例が成立する。静的に `contract` で拒否する（`failed`、86 バイト目） |
| `keep` の本体を `fail n` に替える | 実行時に `failed` 違反（86 バイト目） |
| `keep` の本体を `n + 1` に替える | 実行時に `post` 違反（108 バイト目） |

`contract` は契約の反例による拒否、`membership` は所属の反例による拒否を表す。非公開関数の本体を[追加で解析](../13-proofs.md#規則の外で証明や反例が見つかった場合)して違反を予告できても、受理判定と実行時の違反位置は変えない。

## 一覧

| 仕様 | ケース | 一致を求める点 |
| --- | --- | --- |
| [01](../spec/01-lexical.md)・[02](../spec/02-expressions.md)・[03](../spec/03-declarations.md) | `nameCharacter`、`ordinaryAssert` | 名前の途中の `_` と通常の本体の `assert` を拒否する。UTF-8 のバイト位置、行、列も照合する |
| [02](../spec/02-expressions.md)・[06](../spec/06-operations.md) | `arithmetic` | `n − 2 × 3 − 1` の優先順位と左結合。入力 10 と 0 の結果 |
| [04](../spec/04-names.md) | `signature`、`privateName` | 戻り型の食い違いと、別モジュールからの非公開関数の参照を拒否する |
| [05](../spec/05-types.md)・[07](../spec/07-evaluation.md) | `optionalRet`、`negativeConstant` | 不在を含む呼び出しを `ret` の値にする場合と、負の定数を `ℕ` に束縛する場合を拒否する |
| [05](../spec/05-types.md)・[07](../spec/07-evaluation.md)・[08](../spec/08-contracts.md) | `integerHeader`、`naturalHeader`、`fourExits` | 上の三例。実行時に残る所属検査と、出口を別々に照合する |
| [08](../spec/08-contracts.md) | `length`、`emptySequence` | 任意長の列の長さについて公開証明を検査する。非負を正に強めた証明は空列で破れる |
| [09](../spec/09-effects.md) | `allowedRead`、`missingPermission` | 本体の読み取りに必要な許可を求める。宣言と実装の上限を両方空にしても、読み取りが残れば拒否する |
| [09](../spec/09-effects.md)・[10](../spec/10-tests.md) | `transactionBounds` | `fees.wh` を渡さず、入口から振込と拒否記録の二つの組を得る。`main.entry.submit(0)!tx(credit,debit,recordWithFee)` の 0 は開始前の仮引数の位置。組の中のメソッド名は昇順で並べる |
| [09](../spec/09-effects.md)・[10](../spec/10-tests.md) | `transaction` | 振込元 4 円、振込先 1 円、振込額 2 円。手数料付き記録が成功したときの残高と履歴の確定と、記録不能で取り消す場合の両方を要求する |
| [10](../spec/10-tests.md) | `allButtons`、`someButtons` | 同じ `duel.damage` を空のキャッシュから全数検査する。16 組の完了と 15 組での打ち切りを区別する |

## 使い方

リポジトリ直下で実行する。引数なしでは Python モデルの全件を照合する。`--case` は複数指定できる。

```sh
python3 -B wheel/design/check_conformance.py
python3 -B wheel/design/check_conformance.py --case fourExits
python3 -B wheel/design/check_conformance.py --case integerHeader --case naturalHeader --case fourExits
```

別の処理系を調べるときは、`--adapter` に続けて起動コマンドと引数を書く。対象の `--case` はその前に指定する。照合器は `--requests` と同じ UTF-8 JSON を標準入力へ渡し、標準出力の JSON を期待値と比較する。アダプターはログを標準エラーへ出し、言語上の拒否も結果に含めて終了コード 0 で返す。実行不能、非ゼロ終了、結果の欠落は照合失敗になる。以下の `adapter` は実装したコマンドに置き換える。

```sh
python3 -B wheel/design/check_conformance.py --case integerHeader --case naturalHeader --adapter adapter
python3 -B wheel/design/check_conformance.py --case fourExits --adapter adapter
```

ファイルからも照合できる。`--results` は Python モデルの観測値を表示する。どの操作でも `--case` を併用できる。

```sh
python3 -B wheel/design/check_conformance.py --requests
python3 -B wheel/design/check_conformance.py --results
python3 -B wheel/design/check_conformance.py --compare results.json
```

### 入力と出力

入出力ともに最上位はケース名をキーとする JSON オブジェクトである。各ケースを独立に処理する。同じファイル名でも別ケースの宣言を混ぜない。

- 入力の `files` は論理ファイル名からソース全文への写像。`cases.json` 内の相対パスは書き出し時に解決し、格納場所と `expect` を渡さない。`roots` があれば、そこから参照できる宣言と手元の実装を読む。省略時はパッケージ全体を照合する。
- `inspect` が `functions` なら、型検査までに判断できる受理・拒否と、値の受け渡しで残す所属検査を求める。`checks` は最適化前の論理上の検査の列。各要素は `{"function":"client.narrow","kind":"let","type":"ℕ","file":"client.wh","byte":323}` の形。論理ファイル名と 0 起算の UTF-8 バイト位置で元の `let` の先頭を指定する。
- `calls` があれば各行の先頭を関数名、続く値を引数として取引外で独立に実行し、同じ順序で `exits` を返す。`ret none` と `fail none` は出口を表す文字列である。負号は結果の JSON で ASCII の `-` に揃える。所属違反は実行中の検査位置から `{"violation":"ℕ","file":"client.wh","byte":323}` を返す。二つ目の `let` は 374 なので、検査数が同じでも違反をそこへ移すと一致しない。
- `proofs` は確認できた証明名を `verified` に、`effects` は本体が必要とする操作を `required` に返す。`source.load(0)!readFile` は最初のエフェクト引数への操作を表す。`enumerate` は `target` に対し `cases` 件を上限に列挙し、完了した件数を `checked` に返す。
- `transfer` は[振込の入力形式](../17-tests.md#5照合モデルの範囲)で口座と履歴を復元する。同じ Ledger の残高と履歴を一緒に確定でき、直ちに結果を確認できる環境で `fees.transfer` を一つの取引として実行する。操作の契約が許す各経路について、出口、外から見える残高、履歴のケース名の列、確定回数を `outcomes` に返す。
- 拒否時には `status` と `rule` を返す。診断文の翻訳や書式を照合しない。字句と構文の二例ではファイル名、0 起算のバイト位置、1 起算の行と列も求める。空列の反例では `length` を返す。
- `checks`、`required`、`verified`、`outcomes`、`balances` は並び順を問わない。重複は保持する。呼び出し結果や履歴の順序は照合する。ケースの不足・余分なケース・キーの重複・結果の不一致で照合コマンドが失敗する。

### 今回の範囲

18 件は仕様 01〜10 から選んだ判定例である。各 `inspect` が求める観測に範囲を限定している。例えば `length` の成功は列の長さの証明を扱えたことを示す。任意の証明やすべての関数本体を検査できたことまでは示さない。[wheel/wheel1/implementation.md](../../wheel1/implementation.md) の案では試作で先頭に説明した三例、次の処理系の起動確認では `signature` を加えた四例を使う。初版の `allowedRead` と `missingPermission` は作用の検査を対象とする。外部実装への呼び出しは [wheel/design/proposals/effects/README.md](../proposals/effects/README.md) の例で別途確認する。取引を含む 18 件すべてを最適化の有無を変えて照合するのは、[wheel/design/roadmap.md](../roadmap.md#実用性の完成条件) の実用性の判定時である。
