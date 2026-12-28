# 取引の宣言から C の提供者を接続する

[仕様09](../spec/09-effects.md)の取引を、[二口座の例](bank/ledger.tx.wh)と[得点と操作履歴の例](replay/README.md)で試す。以下の C の名前と値の表現はこの試作の規約である。

## 誰が何を書くか

| 担当 | 書くもの | 依存する宣言 |
| --- | --- | --- |
| 取引の作者 | `ledger.tx.wh` に状態、メソッド、契約を宣言する。C で資源の取得、作業状態、各操作、確定と取り消しを実装する | 自分の取引と値の型 |
| プラットフォームの作者 | [bank.platform.wh](bank/bank.platform.wh) で `use ledger` と入口の型・作用上限を書く。ホストで実体を初期化して渡す | 入口と公開された取引の型 |
| アプリの作者 | どこで取引を始め、何を読み書きし、どの条件で `fail` にするかを書く | 入口、取引、呼び出す関数の公開宣言と契約 |
| 処理系 | 宣言単位のヘッダーを出力する。各 `tx db as s` の開始、メソッドの呼び出しと終了処理を挿入する | ヘッダーの出力には `.tx.wh`、呼び出しの生成には利用側の本体と公開宣言 |

[銀行の入口](bank/bank.platform.wh)には振込、返金、拒否記録がある。どの入口を追加、削除しても `ledger.tx.h` は変わらない。`!{tx(db!debit, db!credit, db!accept)}` はその入口の許可を調べるために使う。`tx(…) by …` やプラットフォーム側の接続表は廃止した。

## ヘッダーの生成

リポジトリのルートで実行する。生成物は標準出力に表示される。

```sh
python3 -B wheel/design/proposals/tx.py wheel/design/proposals/bank/ledger.tx.wh
```

```wheel
tx Ledger {
    fn debit(t: Request): Reply
    fn credit(t: Request): Reply
    fn accept(t: Request): Reply
    fn refund(t: Request): Reply
    fn reject(t: Request): Reply
}
```

[生成器](tx.py) は開始前と開始中の構造体を不完全型にする。C の試作では、wheel の名前に使えない `_` を生成名の区切りに使う。`Ledger` は利用者が宣言した取引、`Ledger_Tx` は開始中の取引を扱う C の型、`Ledger_Tx_debit_Exit` は出金の出口を渡す C の型である。利用者の型 `LedgerTx` やメソッド `debitExit` と共存できる。契約の状態型 `$ledger.Ledger.State` はこのヘッダーには出力しない。

以下は出金までの出力である。

```c
typedef enum { Wheel_Committed, Wheel_RolledBack, Wheel_Unknown } Wheel_Outcome;
typedef struct Ledger Ledger;
typedef struct Ledger_Tx Ledger_Tx;
Ledger_Tx *Ledger_begin(Ledger *);
Wheel_Outcome Ledger_commit(Ledger_Tx *);
Wheel_Outcome Ledger_rollback(Ledger_Tx *);
typedef struct { bool failed; Reply value; } Ledger_Tx_debit_Exit;
Ledger_Tx_debit_Exit Ledger_Tx_debit(Ledger_Tx *, Request);
```

`or none` のメソッドでは `failed` の後ろに `bool defined` を足す。`defined` が偽なら `value` は読まない。受け手の構造体の定義は[提供者の C ファイル](bank/bank.c)に閉じる。

```c
struct Ledger { pthread_mutex_t gate; Books published; };
struct Ledger_Tx { Ledger *owner; Books work; };
```

1. `Ledger_begin(db)` は作業領域を確保し、db のロックを取得して公開状態をコピーする。失敗時は確保した分を解放し、空ポインタを返す。処理系は本体を実行せずに打ち切る。
2. メソッドと参加する関数は同じ `Ledger_Tx *` を使う。メソッドは `work` だけを更新する。途中の関数が正常に戻っても公開しない。
3. 契約の検査後、本体が正常に終われば `Ledger_commit` が `work` を公開する。異常終了では `Ledger_rollback` が変更を破棄する。両方ともロックと作業領域を解放する。読者も同じロックで公開状態を取得する。
4. 要求に合う終了を確認してから出口を渡す。`Wheel_Unknown` や確定拒否では、この試作は打ち切る。`commit` の後に `rollback` を呼んだり、本体を再実行したりしない。確認待ちや復旧のための実行識別子はこの C の例に含めていない。

同じ資源を別のロックで保護する実体を作れば、この保証は崩れる。外部の別経路も含む排他、作業状態の完全性、データの永続性は提供者が保証する。二つの独立した保存先について、ロックを取るだけで一方の書き込み後の障害を取り消せるとは仮定しない。両方を扱える提供者がなければ、その組を一つの取引として公開できない。

## 再現できる範囲

```sh
python3 -B wheel/design/proposals/check_tx.py
python3 -B wheel/design/proposals/replay/check.py
```

- [振込](check_tx.py) は手書きの [C 利用側](bank/client.c)と提供者を生成ヘッダーに対して独立にコンパイルする。二つのスレッドがそれぞれ 1,000 回ずつ振込、返金、取り消しを行う。残高と履歴の件数を検査する。開始前の実体をメソッドに渡す C コードと、引数を追加した後の古い提供者をコンパイル時に拒否する。
- [対戦](replay/README.md) は `.entry.wh` を読み、対応する二つの操作を持つ本体に限って入口の C コードも生成する。開始失敗、変更後の失敗、確定拒否、通知喪失を別々に起こす。
- 両方とも Clang の C23 と pthread を使う。生成器は単独の `.tx.wh`、この例の単純な型名、自然数、真偽値を対象にする。値型はホストが提供する。`Wheel_Nat` の `unsigned` 表現は例の入力範囲に限る。汎用の C ABI、任意の契約のコンパイル、外部実装の検証、障害後の復旧は試していない。

## wheel1 に反映する箇所

次はコンパイラ側の移行項目である。上の動作例は設計側の Python と C で実行した。

| 対象 | 必要な変更 | 照合先 |
| --- | --- | --- |
| `wheel/wheel1/lexer.wh`、`wheel/wheel0/token.bt` | `final` を予約語から外す。`tx`、`as`、`effect` は残す | [字句](../spec/01-lexical.md) |
| `wheel/wheel1/parser.spec.wh`、`wheel/wheel1/parser.wh`、`wheel/wheel1/check_parser.py` | `.tx.wh` の役割を追加する。`effect T` と `tx T { … }` の構文を分ける。メソッドには本体、追加の実体引数、作用上限を許さない | [宣言](../spec/03-declarations.md)、[拒否例](../check_declarations.py) |
| `wheel/wheel1/phrase.wh`、`wheel/wheel1/tree.spec.wh` | 取引式に開始元、束縛名、本体を保持する。`tx T` を借りた引数の型として区別する。上限の `tx(…)` は従来どおり組を保持する | [式](../spec/02-expressions.md) |
| `wheel/wheel1/package.wh`、`wheel/wheel1/scope.wh`、`wheel/wheel1/pairing.wh` | プラットフォームの `use` の候補に追加し、複数候補を拒否する。メソッドは取引型ごとに登録し、束縛名は取引本体内だけで有効にする。公開署名と実装で開始前・開始中の型を区別する | [名前解決](../spec/04-names.md) |
| `wheel/wheel1/typing.wh` と後続の処理 | 作用検査では借りた引数への許可を呼び出し元に写し、境界で開始元の許可にまとめる。出力では生きている取引と失敗の伝播先を追跡する | [作用](../spec/09-effects.md)、[評価](../spec/07-evaluation.md) |

[処理系共通の適合例](../conformance/cases.json) は 18 件。`transactionBounds` では `fees.wh` を与えず、宣言だけで二組を区別する。`transaction` では `ledger.tx.wh` と `fees.wh` を使って確定と取り消しを調べる。`allowedRead` と `missingPermission` は無修飾の `effect Fs` を使う。
