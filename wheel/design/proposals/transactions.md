# 実装案　取引の提供宣言と C ヘッダー

**一つのプラットフォームにつき、公開宣言だけから取引の C ヘッダーを一枚作る。** [wheel/design/spec/09-effects.md 第5節](../spec/09-effects.md#5実体の接続と取引の完了)の提供者の保証を、プラットフォーム作者がどこに書き、どう実装するかを定める案。試作の入口は [tx.py](tx.py)。採用前の構文を試すため既存のコンパイラから独立させた。

## 1　プラットフォーム作者が書くもの

[bank.platform.wh](bank/bank.platform.wh) は [ledger.effect.wh](bank/ledger.effect.wh) の実体を受け取る。末尾の `tx(…) by 名前` が提供宣言である。

```text
use ledger

entry fn transfer(a: ledger.Accounts, j: ledger.Journal; t: ledger.Request): ledger.Reply
    !{tx(a!debit, a!credit, j!accept)}
    tx(a, j) by banking

entry fn refund(a: ledger.Accounts, j: ledger.Journal; t: ledger.Request): ledger.Reply
    !{tx(a!credit, j!refund)}
    tx(a, j) by banking

entry fn reject(j: ledger.Journal; t: ledger.Request): ledger.Reply
    !{tx(j!reject)}
    tx(j) by logging
```

| 宣言 | 書く人 | 意味 |
| --- | --- | --- |
| `tx effect Accounts` | エフェクト作者 | 操作は取引内だけで呼べる |
| `!{tx(a!debit, a!credit, j!accept)}` | プラットフォーム作者とアプリ作者 | この入口は三操作を同じ取引に入れてよい。両側で照合する |
| `tx(a, j) by banking` | プラットフォーム作者 | この二つの実体の共同確定を `banking` が引き受ける。どの実体の組を渡せるかは実行前に検査する |

```ebnf
platformEntry = entry { NL clause } { NL provider } .
provider      = "tx" "(" name { "," name } ")" "by" name .
```

`entry` は [wheel/design/spec/03-declarations.md 第3節](../spec/03-declarations.md#3宣言と本体の境界)の `entry fn` から戻り型・作用上限まで。提供宣言は `.platform.wh` の入口の契約の後だけに置く。`impl fn` には従来どおり型と上限を再掲する。提供者名はアプリから呼べず、操作の許可も増やさない。

## 2　ヘッダーの入力と集約

1. 対象の `.platform.wh` から参照される `.effect.wh` と `.spec.wh` を読み、型を宣言元まで解決する。`.entry.wh`、通常の関数本体、別のプラットフォームを読まない。
2. 全入口の提供宣言を走査する。括弧内の各名はその入口の `;` より左にある `tx effect` の仮引数に限る。空、同じ仮引数の重複、未宣言名、値引数、`final effect` を拒否する。異なる引数が同じ型でもよい。
3. 提供者名をキーとして、**提供宣言に書いた順**の型列を登録する。同名・同型列なら一つにまとめる。同名・異なる型列なら双方の位置と型列を示して拒否する。異なる提供者名は型列が等しくても別に残す。入口ごとに、各列がどの実体引数位置かも保存する。
4. 提供者名順で出力する。型は宣言元と型名の順。入口名、入口の列挙順、引数名、操作名をヘッダーのキーに含めない。提供宣言がなければ取引関連の型も関数も出さない。

例えば入口が `(j: ledger.Journal, a: ledger.Accounts; …)` の順でも、提供宣言が `tx(a, j) by banking` なら `banking_begin(a, j)` を呼ぶ。`tx(j, a) by banking` と書けば C 引数の順も逆になり、上の宣言と衝突する。

## 3　一つの入口に複数の取引がある場合

[振込の受付](../examples/database/main.entry.wh)に対応する宣言を示す。

```text
entry fn submit(a: ledger.Accounts, j: ledger.Journal; t: ledger.Request): ledger.Reply
    !{tx(a!debit, a!credit, j!recordWithFee), tx(j!reject)}
    failed ⇔ false
    tx(a, j) by banking
    tx(j) by logging
```

| 上限の一組 | 必要な引数位置 | 開始 | 渡す作業用実体 |
| --- | --- | --- | --- |
| 出金・入金・手数料付き記録 | a, j | `banking_begin(a, j)` | a は `tx->arg1`、j は `tx->arg2` |
| 拒否記録 | j | `logging_begin(j)` | j は新しい取引の `tx->arg1` |

各入口の各 `tx(操作…)` について、操作の対象となる引数位置の集合を求める。提供者を探す範囲はその入口の宣言に限る。

1. 集合が完全に一致する提供宣言があれば、その中から一つを選ぶ。同一の宣言の繰り返しは一つと数える。
2. 一致がなければ、必要な位置をすべて含む宣言を候補にする。どちらの段階でも候補が複数なら曖昧、候補がなければ保証不足として拒否する。複数の宣言を足し合わせない。
3. 上の `logging` の行を省くと、拒否記録にも `banking_begin(a, j)` を使う。この場合も振込の取り消しを確認した後に**新しく開始する**。提供者は組全体を準備するので、口座までロックする費用が生じ得る。許された操作は引き続き `j!reject` だけである。

呼び出し先の上限を実引数の位置に写し、同じ取引の操作をまとめる規則は [wheel/design/spec/09-effects.md 第3節](../spec/09-effects.md#3呼び出しと上限の検査)に従う。実装の取引が複数の許可に収まる場合は、操作集合の完全一致を優先し、それ以外では含む許可をすべて調べる。提供者名とその引数位置列が一つに定まらなければ、対応する呼び出しと候補を示して拒否する。入口から取引を開始する関数までこの対応を引き渡す。関数本体を別のモジュールから読み直す必要はない。

## 4　ホストとの境界

ヘッダーの生成とホスト単体のコンパイルはリポジトリのルートから行える。

```sh
python3 -B wheel/design/proposals/tx.py wheel/design/proposals/bank/bank.platform.wh --out tmp/wheel-tx
clang -std=c23 -I tmp/wheel-tx -c wheel/design/proposals/bank/bank.c -o tmp/wheel-tx/bank.o
```

生成する `bank.h` の抜粋。型名では提供者名の先頭だけを大文字にする。各 `argN` は提供宣言の 1 始まりの位置である。

```c
typedef struct { AccountsTx *arg1; JournalTx *arg2; void *state; } BankingTx;
BankingTx *banking_begin(Accounts *arg1, Journal *arg2);
Outcome banking_end(BankingTx *tx, Decision decision);

typedef struct { JournalTx *arg1; void *state; } LoggingTx;
LoggingTx *logging_begin(Journal *arg1);
Outcome logging_end(LoggingTx *tx, Decision decision);
```

[bank.c](bank/bank.c) が実装する取引関数はこの四つ。実体と作業用実体の中身はホストが定める。ホストと生成コードは同じヘッダーを読み込む。[client.c](bank/client.c) では提供者を知らない `deposit(AccountsTx *, Request)` が振込と返金の両方から作業用実体を受け取る。

1. **接続**　ホストが `Bank` の各欄に、共同確定を保証する実体の組の配列と件数を登録する。入口を呼ぶ前に、その入口が使える全提供者について生成した `banking_connected` などを呼ぶ。引数ごとに同じ実体を同じポインタで表し、一行の全位置が一致することを要求する。未登録、二重登録、空ポインタなら本体を始めない。表と実体は呼び出し中有効で、対応が変わらないことをホストが保証する。
2. **開始**　各 `tx { … }` に入るたびに一回 `begin` を呼ぶ。失敗時はホストが資源を片付け `nullptr` を返す。処理系は本体も `end` も呼ばず開始不能を報告する。成功時はホスト所有の取引と全列の有効な作業用実体を受け取る。`state` はホスト専用で、処理系は解釈しない。
3. **実行**　外部操作と参加する関数に対応する `tx->argN` を渡す。同じ実体が二位置に現れたら、ホストは同じ作業用実体を両方に入れ、一度だけ反映する。作業用実体は `end` を呼ぶまでの借用とし、外へ返さない。取引外へ渡す値は `end` 後も有効な形で保持しておく。
4. **終了**　取引内の契約検査を終えてから同じ提供者の `end` に同じ取引を一度渡す。ホストは作業用実体と取引の後始末を引き受ける。終了後にハンドルを再使用しない。実体をまとめて更新する方法と、利用者から途中の変更を隠す方法はホストが決める。

| 本体 | 要求 | 確認後の動作 |
| --- | --- | --- |
| `ret v`、`ret none` | `Commit` | `Committed` なら元の出口。`RolledBack` なら確定不能 |
| `fail v`、`fail none` | `Rollback` | `RolledBack` なら元の出口。`Committed` なら提供者の保証違反 |
| 取引中の契約違反 | `Rollback` | 元の違反を報告して停止する。取り消しを確認できなければその状態も報告する |

この C 接続では結果を待つ処理をホストの `end` 内に閉じる。`Unknown` が返れば対象の実行と理由をホスト側に残して打ち切る。確定不能、保証違反、結果不明から wheel の出口を作らない。`end` の再呼び出し、本体の再実行、後続の取引も行わない。外部の保証を処理系が証明することはない。

## 5　照合と実装範囲

```sh
python3 -B wheel/design/proposals/check_tx.py
python3 -B wheel/design/proposals/replay/check.py --out tmp/wheel-tx
```

- [check_tx.py](check_tx.py) は集約結果のバイト一致、振込の二つの許可と提供者の対応、ホストと C の呼び出し側の個別ビルド、誤った型の拒否を調べる。銀行の呼び出し側は C で書いた検査用のコード。
- [wheel/design/proposals/replay/README.md](replay/README.md) の例は `.entry.wh` の操作列から C を生成して取引の境界を実行する。処理できる本体はその例の形に限る。
- [tx.py](tx.py) は同じディレクトリに公開依存先を置いて使用する。出力は取引に関する C23 宣言と接続検査。値と個々の操作の C 宣言は例ごとに手書きしている。試作では実体引数のある入口の未具体化の作用変数、C 名の衝突を拒否する。一般の関数間での提供者の引き渡し、全契約違反の後始末、同一実体の複数位置への割り当ては実装者向けの規則で、一般の wheel コードの生成・実行までは検証していない。
