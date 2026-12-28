# wheel の設計草案 18　終了の仕方とトランザクション

[草案の目次](README.md) · [記法一覧](notation.md) · [振込の全ファイル](examples/transfer)

**一つの `tx { … }` に含めた操作を、まとめて確定するか、まとめて取り消す。** その中で呼ぶ関数は同じ取引に参加する。途中の関数が正常に戻っても確定しない。どこかで `fail` に到達したら、残りを実行せずに取引全体を取り消す。`tx` の外で続きを実行できるのは、取引全体の確定または取り消しを確認した後に限る。

## 1　振込と拒否記録

口座 A の残高は 10、B は 2。A から B へ 3 を送る。B が閉鎖済みだと入金時に分かったら、先の出金を取り消す。受付ではその結果を使って、振込を拒否した事実を記録する。

[main.entry.wh](examples/transfer/main.entry.wh)

```wheel
on bank
use payment

impl fn submit(a: ledger.Accounts, j: ledger.Journal; t: ledger.Request): ledger.Reply
    !{tx(a!debit, a!credit, j!accept), tx(j!reject)}
{
    let reply: ledger.Reply ≔ tx { payment.transfer!(a, j; t) }
    match reply {
        ledger.Ok ↦ ret ledger.Ok
        ledger.Err(e) ↦
            let _: ledger.Entry ≔ tx { j!reject(t, e) }
            ret ledger.Err(e)
    }
}
```

| 実行したところ | 結果 | A | B | 新しく残る履歴 |
| --- | --- | ---: | ---: | --- |
| 振込が成立し、最初の `tx` が確定 | `Ok` | 7 | 5 | 成立 1 件 |
| 入金が失敗し、最初の `tx` を取り消した直後 | `Err(Closed)` | 10 | 2 | なし |
| その後、拒否を記録する `tx` が確定 | `Recorded` | 10 | 2 | 拒否 1 件 |

`submit` は拒否を記録した後、最初の取引から受け取った理由を `ret ledger.Err(e)` で返す。二つの取引は独立している。最初の取り消しと次の確定の間に停止すれば、拒否記録は残らない。`reject` の操作が `Recorded` を返しても、その取引の確定を確認するまでは受付から `Err` を返さない。

## 2　呼び出し側が読む宣言

[payment.spec.wh](examples/transfer/payment.spec.wh)

```wheel
on bank

fn transfer(a: ledger.Accounts, j: ledger.Journal; t: ledger.Request): ledger.Reply
    !{a!debit, a!credit, j!accept}
    post failed ⇔ result ≠ ledger.Ok
    post result = ledger.Ok ⇒
        {t.source, t.target} ⊆ (dom(before.a.balance) ∖ before.a.closed)
    post result = ledger.Ok ⇒ (match t.amount {
        ledger.Yen(n) ↦
            before.a.balance[t.source] ≥ n ∧
            after.a = before.a with {
                balance[p ∈ {t.source, t.target}] ≔
                    before.a.balance[p] + (if p = t.target then n else 0) −
                        (if p = t.source then n else 0)
            }
    })
    post result = ledger.Ok ⇒
        after.j = before.j with { history ≔ before.j.history ++ [ledger.Accepted(t)] }
    post result = ledger.Ok ⇒
        ∑(p ∈ dom(after.a.balance)) after.a.balance[p] =
        ∑(p ∈ dom(before.a.balance)) before.a.balance[p]
```

`transfer` は呼び出し側の取引に参加する。公開契約から、次のことが分かる。

- `Ok` で戻った時点で、振込元と振込先が存在し、閉鎖されておらず、振込元には呼び出し前に指定額以上あった。指定した二口座の増減、他の口座の保存、成立履歴の末尾への `Accepted(t)` 一件の追加が同じ取引内で見える。
- `Err` なら `fail` により取引全体を取り消す。`transfer` に入る前に同じ取引で行った更新も対象になる。取り消しを確認できるまで後続の計算には進まない。
- `after` の基準は `transfer` が戻る時点である。続く処理がその状態を変えることも、後で `fail` になり振込ごと消えることもある。第1節では `transfer` が取引の最後の式なので、`tx` から `Ok` を受け取った時点で、この更新の確定も確認できている。

この契約は、どの依頼を必ず受理するかや、失敗時の理由の優先順位までは約束しない。

[bank.platform.wh](examples/transfer/bank.platform.wh)

```wheel
use ledger

// 受付番号に依頼内容を結び付け、同じ番号で submit を二度始めない。
// 再送には同じ依頼の保存済みの応答だけを返す。依頼内容が違えば受け付けない。
// 振込と拒否記録の各実行を区別し、全体の確定または取り消しを照会する。
// Ok を通知するには、この依頼の振込の確定が要る。
// Err(e) を通知するには、振込の取り消しと、この依頼の理由 e の拒否記録の確定が要る。
// 確認を打ち切ったら受付番号と対象の実行を報告する。
entry fn submit(a: ledger.Accounts, j: ledger.Journal; t: ledger.Request): ledger.Reply
    !{tx(a!debit, a!credit, j!accept), tx(j!reject)}
    post ¬failed
```

`submit` は自分で取引を開始し、結果を受け取って処理できる。`post ¬failed` により、`Err` を返す場合も正常終了する。二つの関数の戻り型は同じ `ledger.Reply` である。`post ¬failed` は、必ず応答が届くという保証を含まない。コメントは第7節で扱う `bank` の運用方針で、wheel の契約検査の対象には含めない。

| [第16章](16-effects.md) の作用の上限 | この宣言で許されること |
| --- | --- |
| `!{a!debit, a!credit}` | 呼び出し側が始めた取引の中で、出金と入金を行う |
| `!{tx(a!debit, a!credit)}` | 出金と入金の両方を含められる取引を始める |
| `!{tx(a!debit), tx(a!credit)}` | 出金だけの取引と入金だけの取引を始める。両方を一つの取引に含める許可はない |

`tx(…)` 一つが、一度の取引に含められる操作の上限を表す。より少ない操作でもよい。回数、順序、実行する義務は表さない。例えば、何もしないで `ret ledger.Ok` と書いても、`submit` の上限と `post ¬failed` だけは満たす。これを振込成立として通知すれば、[受付の規則](#受付で結果を通知する条件)に違反する。

### エフェクトの保証

[ledger.effect.wh](examples/transfer/ledger.effect.wh)

```wheel
entity Account
type Ticket ≔ Receipt(ℕ)
type Amount ≔ Yen({ n ∈ ℕ | n > 0 })
record Request {
    ticket: Ticket
    source: Account
    target: Account
    amount: Amount
}
type Reason ≔ Insufficient | Closed | Unavailable
type Reply ≔ Ok | Err(Reason)
type Entry ≔ Recorded
type Event ≔ Accepted(Request) | Rejected(Request, Reason)

// 残高と閉鎖口座の集合は、この Accounts を通して変更する。
tx effect Accounts {
    balance: Account ⇀ ℕ
    closed: Set[Account]
}
tx effect Journal {
    history: Seq[Event]
}
final effect Numbers

fn Accounts!debit(p: Account, n: ℕ): Reply
    post result = (
        if p ∉ dom(before.balance) ∨ p ∈ before.closed then Err(Closed)
        else if n > before.balance[p] then Err(Insufficient)
        else Ok
    )
    post failed ⇔ result ≠ Ok
    post result = Ok ⇒ after = before with { balance[p] ≔ before.balance[p] − n }

fn Accounts!credit(p: Account, n: ℕ): Reply
    post result = (
        if p ∉ dom(before.balance) ∨ p ∈ before.closed then Err(Closed)
        else Ok
    )
    post failed ⇔ result ≠ Ok
    post result = Ok ⇒ after = before with { balance[p] ≔ before.balance[p] + n }

fn Journal!accept(t: Request): Reply
    post ¬failed
    post result = Ok ⇒ after = before with { history ≔ before.history ++ [Accepted(t)] }
    post result = Ok ∨ result = Err(Unavailable)

fn Journal!reject(t: Request, reason: Reason): Entry
    post ¬failed
    post after = before with { history ≔ before.history ++ [Rejected(t, reason)] }

fn Numbers!issue(): Ticket

fn Journal!recordWithFee(a: Accounts; t: Request): Reply
    !{a!debit}
    pre t.source ∈ dom(before.a.balance)
    pre t.source ∉ before.a.closed
    post failed ⇔ result ≠ Ok
    post before.a.balance[t.source] = 0 ⇒ result = Err(Insufficient)
    post before.a.balance[t.source] ≥ 1 ⇒ (result = Ok ∨ result = Err(Unavailable))
    post result = Ok ⇒ after = before with { history ≔ before.history ++ [Accepted(t)] }
    post result = Ok ⇒ after.a = before.a with { balance[t.source] ≔ before.a.balance[t.source] − 1 }
```

- `tx effect` の操作は、実行中の取引に参加する。取引の外で直接呼ぶことはできない。
- `final effect` の操作は取引の外でだけ呼べる。ここでは受付番号を振込の前に発行する。後の振込の取り消しは番号の発行に及ばない。番号を再利用しないことは発行側が保証する。
- エフェクト型には[第16章の分類](16-effects.md#取引に参加するかを型に明記する)を必ず一つ書く。操作を許す `!{…}` だけでは参加の保証を補えない。
- `fresh` は第16章の個体生成で、外部操作の組には含めない。失敗の理由に含めて渡された新しい個体も、将来作る個体と区別できる。

## 3　参加する関数の実装

[payment.wh](examples/transfer/payment.wh)

```wheel
on bank

impl fn transfer(a: ledger.Accounts, j: ledger.Journal; t: ledger.Request): ledger.Reply
    !{a!debit, a!credit, j!accept}
{
    let ledger.Yen(n) ≔ t.amount
    let ledger.Ok ≔ a!debit(t.source, n)?
    let ledger.Ok ≔ a!credit(t.target, n)?
    match j!accept(t) {
        ledger.Ok ↦ ret ledger.Ok
        ledger.Err(e) ↦ fail ledger.Err(e)
    }
}
```

出金時の残高不足なら `Insufficient`、入金時の口座閉鎖なら `Closed` が返る。どちらも操作の契約によって `fail Err(…)` になる。取引がそこで終わるので、`?` がその失敗を受け取って次の処理を選ぶことはない。

成立履歴を記録できなかった場合、`accept` は `Err(Unavailable)` で**正常に**戻る。そこで `transfer` が `match` で値を調べ、`fail` を選ぶ。これで先の出金と入金も消える。ここを `ret ledger.Err(e)` に変えると、型は合っていても `transfer` の公開契約に違反する。

### 振込先と成立履歴を検査する

`Ok` の経路では、`debit` と `credit` の契約により二つの口座の所属が分かる。出金で定義域も閉鎖状態も変わらないので、入金直前に分かった所属を呼び出し前にも使える。出金前の残高が n 円以上であることも `debit` の成功から得られる。

[同時更新](README.md)の対象は `{t.source, t.target}` である。同じ口座を指定すれば要素は一つになる。

| 口座 | 手数料なしの増減 | 手数料 1 円の増減 |
| --- | ---: | ---: |
| 振込元だけに該当 | −n | −n − 1 |
| 振込先だけに該当 | +n | +n |
| 両方に該当 | 0 | −1 |
| どちらにも該当しない | 0 | 0 |

成立を記録する操作の `before` と `after` は履歴の実体を指す。入出金にはこの実体を渡していない。従って `accept` の直前の履歴は `transfer` に入ったときの履歴に等しい。`Ok` なら末尾に依頼全体を一件追加した等式をそのまま使える。`Err(Unavailable)` のときの履歴にこの等式は使えないが、`transfer` が取引全体を取り消す。

### 振込の総額を検査する

[第16章](16-effects.md) の規則で、提供者が公開した出金・入金の契約と、口座の実体を渡さない操作はその状態を変更しないという保証を仮定する。wheel 側で示すのは、これらから `transfer` の事後条件が導けることである。

取引中に `transfer` に入った時点の残高の総和を S、指定額を n 円とする。`Yen` は `Amount` の唯一のケースなので、`let ledger.Yen(n) ≔ t.amount` で正の n を取り出せる。

| 正常に進む経路 | その時点の総和 | 根拠 |
| --- | --- | --- |
| 出金直後 | S − n | `debit` の `with` が出金元の残高だけを変更する |
| 入金直後 | (S − n) + n | `credit` の `before` が出金直後の状態。入金先だけを変更する |
| 成立履歴の記録直後 | S | `j!accept(t)` に `a` を渡していない |

同一口座への振込でもこの計算は成り立つ。途中で `fail` になれば、取り消す基準は `transfer` の呼び出し直前ではなく `tx` の開始時点になる。処理系が総和を計算するために全口座を実際に読み出す必要はない。

入金だけを `a!credit(t.target, n − 1)` に変えると、金額の型は合っていても総和が S − 1 になる。口座 A に 100 円、B に 10 円あり、30 円を送ると 70 円と 39 円になる。この差は外部実装を実行せずに分かる。

旧案の総和だけなら、A から出金した 30 円を誤って A に戻しても、何も更新せず `Ok` を返しても条件を満たす。新しい契約では、A は 70 円、B は 40 円になり、履歴にその依頼が一件増える必要がある。宣言は長くなるが、呼び出し側は入出金や記録の手順を読まずに結果を判断できる。総和の等式も残す。合計だけを使う側が口座ごとの式から証明し直さずに済む。

### 記録時に 1 円の手数料がかかる場合

[第16章](16-effects.md) の `recordWithFee` を使う例を、手数料なしの `payment` と別のモジュールに置く。振込先への入金額は同じ。手数料はこれらの口座の外に支払うものとする。`recordWithFee` の成功時には、手数料の引き落としと `Accepted(t)` 一件の追加を同時に保証する。

[fees.spec.wh](examples/transfer/fees.spec.wh)

```wheel
on bank

fn transfer(a: ledger.Accounts, j: ledger.Journal; t: ledger.Request): ledger.Reply
    !{a!debit, a!credit, j!recordWithFee}
    post failed ⇔ result ≠ ledger.Ok
    post match t.amount {
        ledger.Yen(n) ↦
            if t.source ∉ (dom(before.a.balance) ∖ before.a.closed) then result = ledger.Err(ledger.Closed)
            else if before.a.balance[t.source] < n then result = ledger.Err(ledger.Insufficient)
            else if t.target ∉ (dom(before.a.balance) ∖ before.a.closed) then result = ledger.Err(ledger.Closed)
            else if before.a.balance[t.source] < (if t.source = t.target then 0 else n) + 1
                then result = ledger.Err(ledger.Insufficient)
            else result = ledger.Ok ∨ result = ledger.Err(ledger.Unavailable)
    }
    post result = ledger.Ok ⇒
        {t.source, t.target} ⊆ (dom(before.a.balance) ∖ before.a.closed)
    post result = ledger.Ok ⇒ (match t.amount {
        ledger.Yen(n) ↦
            before.a.balance[t.source] ≥ n ∧
            after.a = before.a with {
                balance[p ∈ {t.source, t.target}] ≔
                    before.a.balance[p] + (if p = t.target then n else 0) −
                        (if p = t.source then n + 1 else 0)
            }
    })
    post result = ledger.Ok ⇒
        after.j = before.j with { history ≔ before.j.history ++ [ledger.Accepted(t)] }
    post result = ledger.Ok ⇒
        ∑(p ∈ dom(after.a.balance)) after.a.balance[p] + 1 =
        ∑(p ∈ dom(before.a.balance)) before.a.balance[p]
```

[DB アプリケーション](database.md)で拒否理由を記録するので、手数料付きの `transfer` には失敗時の理由も明記した。振込元が使えること、元金の残高、振込先が使えること、手数料の残高の順で判定する。したがって振込元の残高が 2 円、依頼が 3 円で振込先が閉鎖中なら `Insufficient`、残高が 3 円なら `Closed`。元金が足りても、同一口座かどうかで手数料を判定する時点の残高は異なる。記録可能かどうかは履歴の提供者が決める。

[fees.wh](examples/transfer/fees.wh)

```wheel
on bank

impl fn transfer(a: ledger.Accounts, j: ledger.Journal; t: ledger.Request): ledger.Reply
    !{a!debit, a!credit, j!recordWithFee}
{
    let ledger.Yen(n) ≔ t.amount
    let ledger.Ok ≔ a!debit(t.source, n)?
    let ledger.Ok ≔ a!credit(t.target, n)?
    j!recordWithFee(a; t)
}
```

`debit` が正常に戻ったので、振込元は存在し、閉鎖されていない。入金で口座の集合や閉鎖状態は変わらない。したがって、二つの `pre` を満たして `recordWithFee` を呼べる。この操作の `before.a` は入金直後の状態であり、振込開始時の残高から手数料の支払い可否を決めてはいけない。

| 初期状態 | 3 円の振込 | 手数料の判定時 | 最終状態 |
| --- | --- | --- | --- |
| A が 10、B が 2 | A から B へ | A は 7。記録成功 | A は 6、B は 5。総額は 1 円減る |
| A が 3、B が 2 | A から B へ | A は 0。手数料不足 | 取引全体を取り消し、A は 3、B は 2 |
| A が 3、B が 2 | A から A へ | A は入金で 3 に戻る。記録成功 | A は 2、B は 2 |
| A が 10、B が 2 | A から B へ | 手数料の引き落とし後に記録不能 | 取引全体を取り消し、A は 10、B は 2 |

`a!debit` は振込と記録の両方で必要になるが、宣言の上限には一度だけ書く。成功したときの総額は S − n + n − 1 になる。手数料なしの総額の契約を残せば検査に失敗する。逆に、記録の契約が振込元の残高だけを規定し、他の口座の保存を約束しなければ、総額が 1 円減ることを導けない。

`bank.platform.wh` の既存の `submit` は手数料なしの振込だけを許す。[手数料付きの受付](examples/database/bank.platform.wh)では、振込に `tx(a!debit, a!credit, j!recordWithFee)`、拒否記録に `tx(j!reject)` を許可する。

## 4　出口と契約

`ret` と `fail` が渡す値は、どちらもその関数が宣言した戻り型で検査する。失敗専用の戻り型や関数種別は設けない。[第5章](05-control.md) の末尾式を使ってもよい。

| 出口 | `defined` | `failed` | 実行中の取引 |
| --- | --- | --- | --- |
| `ret e` | 真 | 偽 | 呼び出し側に戻る。取引の末尾まで正常に終われば確定を求める |
| `fail e` | 真 | 真 | 取引全体の取り消しを確認してから値を渡す |
| `ret none` | 偽 | 偽 | 呼び出し側に戻る。取引の末尾まで正常に終われば確定を求める |
| `fail none` | 偽 | 真 | 取引全体の取り消しを確認してから値を渡さずに終わる |

[第6章](06-errors.md) の `or none` を宣言した関数だけが下の二つを使える。`none` を格納したり比較したりはできない。正常な不在を許す探索は次のように書ける。

```wheel
fn get[K, V](m: K ⇀ V, k: K): V or none
    defined ⇔ k ∈ dom(m)
    failed ⇔ false
    post result = m[k]
```

- [第2章の順序](02-functions.md#条件を検査する場所)で、`defined ⇔ P` と `failed ⇔ Q` は四つの出口すべてで検査する。Q には入力と `defined` を使える。値を渡さない場合もあるので `result` は使えない。`failed ⇔ ¬defined` と書くと、不在のときに限り異常終了する。
- `post` は値を渡す両方の出口で検査する。`fail e` で渡す値も対象になる。値がない出口に対して `post ¬failed` だけで正常終了は保証できない。
- `Ok` と `Err` は利用者が定義するケース名で、値だけでは確定を決めない。契約が許せば `ret Err(e)` も `fail Ok` も書ける。
- 契約違反は四つの出口に含めない。未確定の変更を破棄し、違反を報告して停止する。契約を満たす `fail` は [第17章の `trap`](17-tests.md) が期待する違反には当たらない。

### どこで結果を使えるか

取引中に `fail` が起きたら、同じ取引の中にある `match`、`?`、`or` の続きは評価しない。途中の wheel 関数の出口でも契約を検査し、取り消しが完了してから `tx` 式の外へ結果を渡す。`ret none` など正常に戻る経路なら、取引中も通常の分岐を使える。

取引の外で第5節の詰め替えを付けずに呼んだときと、終了した `tx` 式の結果を受け取ったときは次を適用する。第7節のように `tx` の結果をまだ受け取っていなければ、どの行も適用しない。

| 結果を受け取る形 | 振る舞い |
| --- | --- |
| 末尾の呼び出し、末尾の `tx { … }` | 受け取った出口をそのまま渡す |
| `let Ok(x) ≔ f()?` | `Ok` があれば続行する。別のケースと不在は終了の仕方を保って返す |
| `let x: T ≔ f()?` | 値があれば続行する。不在なら `ret none` と `fail none` を区別して伝播する |
| `match`、通常の値の束縛 | 渡された値を使い、呼び出し側が自分の出口を決める |
| [`f() or g()`](06-errors.md#取引の境界をまたぐ場合) | 不在なら g を呼ぶ。選んだ側の出口を使う。`fail false` は値を伴うので g を呼ばない |

[第6章の `?`](06-errors.md#左辺に合わなければそこで返す) は、`let` を囲む最も内側の関数、匿名関数、`tx` 本体から返す。`tx { let Ok(x) ≔ f()? … }` の中で `ret Err(e)` が届くと、その `tx` 本体が `ret Err(e)` で終わり、先行する更新も含めて確定を求める。`fail Err(e)` なら `?` を通る前に取り消しが決まる。第3節では `transfer` の契約が `ret Err(e)` を禁止している。そこで `accept` の正常な `Err` を `match` で受け取り、明示的に `fail` を選んでいる。`?` だけでそのまま返せば `transfer` の契約に違反する。

この表の通常の束縛は [`let` で受けてから引数に渡す場合](02-functions.md#戻り値をいったん変数で受ける場合)にも適用する。取引の外で `let x: T ≔ g()` が受け取った値に `failed` は付かない。取引中に `g` が異常終了すれば x を束縛する前に伝播する。

例えば [得点を保存する例](examples/turns/main.entry.wh) の `tx { p!save(total) }?` は、保存の確定または取り消しを終えた後に `?` を適用する。それ以降の `fail` や契約違反で、すでに確定した変更は取り消せない。

## 5　異なる戻り型をまたぐ `fail`

**伝播中の `fail` は必ず `fail` のままにする。** 同じ型の値はそのまま渡す。型が違うときは呼び出し位置で値を詰め替える。この段階で `ret` を許すと、取り消しが決まった取引から正常終了が届き、呼び出し側が確定したと誤認し得る。

### 振込の結果を決済の結果にする

[振込の公開仕様](examples/transfer/payment.spec.wh) は `ledger.Reply` を返す。決済では `Outcome` を返したい。両者は別の型である。

[checkout.spec.wh](examples/transfer/checkout.spec.wh)

```wheel
on bank

type Outcome ≔ Paid | Declined(ledger.Reason)

fn settle(a: ledger.Accounts, j: ledger.Journal; t: ledger.Request): Outcome
    !{a!debit, a!credit, j!accept}
    post failed ⇔ result ≠ Paid
```

[checkout.wh](examples/transfer/checkout.wh)

```wheel
on bank
use payment

impl fn settle(a: ledger.Accounts, j: ledger.Journal; t: ledger.Request): Outcome
    !{a!debit, a!credit, j!accept}
{
    let _: ledger.Reply ≔ payment.transfer!(a, j; t) fail {
        ledger.Err(e) ↦ Declined(e)
    }
    ret Paid
}
```

呼び出しに付けた `fail { … }` は、その呼び出しが異常終了したときに限り使う。[式の文法案](spec/02-expressions.md)では、詰め替えの `fail` を呼び出しの閉じ括弧と同じ行に置く。改行後の `fail { k ↦ v }` は写像を渡して異常終了する別の出口になる。各枝の右辺は呼び出し側が `fail` で渡すものを指定する。`settle` の実装と `transfer` の公開契約から、振込の実装を開かずに次の経路を読める。

| `transfer` の出口 | `settle` の出口 | 同じ取引の続き |
| --- | --- | --- |
| `ret ledger.Ok` | 束縛を終え、次の行の `ret Paid` を実行 | 続行できる |
| `fail ledger.Err(ledger.Closed)` | `fail Declined(ledger.Closed)` | `ret Paid` に進まない。取引全体を取り消す |

出金、入金、振込の間は同じ `ledger.Reply` なので、詰め替えを書く必要はない。上の `_` が捨てるのは正常に戻った値だけである。例えば `tx { checkout.settle!(a, j; t) }` が取り消しを終えると、外側は `Declined(ledger.Closed)` を受け取れる。

### 呼び出しごとの検査

伝播先は今いる関数の出口とする。`tx` 本体に直接書いた呼び出しなら、その `tx` 式の出口とする。途中の関数を飛ばして最終的な型にだけ合わせることはできない。

1. 呼び出し先の公開する戻り型、`or none`、`defined`、`failed`、`post` と、その場所で分かる条件から、届き得る異常終了を求める。関数値を呼ぶ場合も[第3章](03-higher-order.md)の関数型の保証を使う。除外する根拠がない経路は残す。
2. 各経路について、明示した枝があればその右辺を使う。なければ下表に従う。値の型は型引数を具体化し、宣言を解決した上で比較する。構成子の名前や内部表現が同じでも、別の型へ暗黙に変換しない。
3. 詰め替えの枝は重複させない。右辺はその枝で必ず結果を決められる純粋な式、または値を渡さない指定 `none` に限る。外部操作、個体生成、`ret`、別の `fail`、`?` による途中の脱出は使えない。新しい終了の仕方を選ぶ箇所はない。
4. 呼び出し先の契約は元の出口に適用する。[外部操作の契約](16-effects.md) は提供者が保証する。その後、渡すものを決め、呼び出し側の `fail` として戻り型と契約を検査する。さらに外側でも同じ手順を繰り返す。契約違反を詰め替えることはできない。

| 届き得る出口 | 明示した枝がない場合 |
| --- | --- |
| `fail e` で e の型が伝播先と同じ | `fail e`。値をそのまま渡す |
| `fail e` で型が異なる | 詰め替えが必要。欠けた経路と二つの型を示してコンパイル時に拒否 |
| `fail none` で伝播先が不在を許す | 値の型が異なっても `fail none`。渡す値はない |
| `fail none` で伝播先が値を要求する | 例えば `fail { none ↦ SaveUnavailable }` のように必要な値を指定する。指定がなければ拒否 |
| 異常終了しないことが分かる | 戻り型が違っても、詰め替えは不要 |

`none` の枝に束縛できる値はない。逆に、値のある失敗を `fail none` として渡す場合は、`or none` と契約が許す場合に限り、右辺に `none` を明記する。値を黙って捨てる変換はしない。

`transfer` の `post failed ⇔ result ≠ ledger.Ok` があるので、`ledger.Err(e)` 一つで異常終了を網羅できる。これを外すと、`fail ledger.Ok` も型の上ではあり得る。今の実装が一度もそうしないことを理由に、その経路を無視してはならない。同様に `T or none` の `post ¬failed` だけでは `fail none` が残る。`failed ⇔ false` なら、値の有無にかかわらず異常終了しない。

この規則には負担もある。例えば、取引中に別の型を返す補助関数を呼ぶたび、公開契約から失敗の可能性を除けなければ詰め替えが要る。作用の上限が空でも `fail` は書けるので、純粋性だけを理由に省略できない。失敗しない関数ではその保証を宣言に一度書けばよい。

### 成功に見える値と正常終了

| 詰め替えの枝 | 判定 |
| --- | --- |
| `ledger.Err(e) ↦ Declined(e)` | `fail Declined(e)`。決済の契約を満たす |
| `ledger.Err(e) ↦ ret Paid` | 構文で拒否。詰め替えの右辺から正常終了できない |
| `ledger.Err(e) ↦ Paid` | 出口は `fail Paid`。決済の `post failed ⇔ result ≠ Paid` に反するので拒否 |

`Paid` という名前には特別な意味を持たせない。この契約を外した場合、`fail Paid` も取引を取り消すが、値だけを見た利用側は決済が成立したと誤認し得る。成功を表す値と正常終了を対応させたい関数は、公開仕様でその関係を約束する。

### 伝播が終わる位置

取引中は `fail` が発生した時点で取り消しが決まる。評価できるのは出口の契約と詰め替えであり、取引中の通常の分岐には戻らない。第1節の `submit` は、取り消しの完了後に別の取引で拒否を記録し、受付を `ret ledger.Err(e)` で終える。元の取引が確定に変わることはない。

取引の外でも呼び出しに `fail { … }` を明記すれば、異常終了時には詰め替えて今の関数を `fail` で抜ける。指定のない通常の結果処理は第4節に従う。`ret Err(e)` や `ret none` は正常終了なので、いずれの場合も詰め替えの枝を選ばない。

## 6　合成と確定

[仕様09](spec/09-effects.md)に、上限の包含、接続時の共同確定の保証、実行時の確認を分けて定めた。

1. `tx { … }` が一つの取引を開始する。関数の呼び出し、`entry` への出入り、`on` 宣言で暗黙に取引は始まらない。取引の内側から別の `tx` を始めることは、間接呼び出しも含めて禁止する。
2. 参加するすべての呼び出しが一つの状態を共有する。後続の操作は先行する更新を読める。関数を切り出しても、独立した確定や部分的な取り消しは生じない。
3. 関数を呼ぶたびに、公開宣言の作用を実引数に置き換える。同じ取引内の操作を合併し、外側ではその全体を一つの `tx(…)` として検査する。宣言にある一つの組に収まらなければ拒否する。異なる組の許可を足し合わせてはならない。
4. プラットフォームとの接続時に、組全体について共同確定と取り消しの保証が宣言されているかを検査する。保証は提供者の責任であり、実装による達成を wheel が検証することはない。A と B、B と C がそれぞれ共同確定できても、A、B、C 全体の保証にはならない。接続先の名前だけでは判定しない。
5. wheel 側に必要な契約検査を終え、本体が正常終了したときだけ全体の確定を求める。同じ取引の更新を二度反映してはならない。`fail` なら全体の取り消しを求める。外からは確定した取引を一件ずつ実行した場合と同じ結果に見えることを要求する。ロックの粒度や更新の保持方法は処理系が選ぶ。

例えば、残高 10 の口座から 6 と 5 を順に送る。同じ `tx` なら二件目の残高不足で一件目も取り消され、残高は 10 になる。別々の `tx` なら一件目は確定済みで、残高は 4 のままになる。どちらにも同じ `transfer` を使える。[第16章の走査](16-effects.md#一件ずつ確定する振込)では、各回の `tx` が終わってから結果を受け取る関数を渡し、後者の処理を行う。

### 複数の実体を一緒に確定できる条件

`bank` の接続時には、`submit` の宣言にある `tx(a!debit, a!credit, j!accept)` から、渡す口座と履歴の実体を同じ取引に入れられる保証が要る。`tx(j!reject)` の方は履歴一つで足りる。入口の作用の上限は必要な保証を決める。保証を実際に供給するのは、プラットフォームが選んだ提供者である。

提供者が保証する組は、その任意の部分集合でも一緒に確定または取り消しができる実体の集合とする。`tx effect` の実体は単独で参加できる。同じ実体を二度渡せば一つと数え、異なる可能性が残るなら、許される各組み合わせを満たす必要がある。接続時に根拠がなければ、その接続を拒否する。

例えば口座、成立履歴、監査履歴のどの二つにも保証があっても、三つをまとめる根拠にはならない。三つのうち二つだけを確定できたという通知でも、取引全体を確定済みとして扱えない。

## 7　取引の結果を確認できないとき

振込が成立し、残高が 7 と 5 になった直後に確定の通知が途切れたとする。ここで `Err(Unavailable)` を返すと、`submit` は成立した振込に対して拒否を記録する。振込をやり直すと、残高を 4 と 8 にしてしまうおそれがある。

**`tx` は、正常終了なら取引全体の確定を、異常終了なら取引全体の取り消しを確認してから戻る。** 同じ実行の通知が何度届いても、続きを実行するのは一度に限る。

| 本体の出口 | その実行について提供者が保証した結果 | `tx` の外で起きること |
| --- | --- | --- |
| `ret e` または `ret none` | 確定 | 元の出口で続行する |
| `fail e` または `fail none` | 取り消し | 元の出口で続行する |
| いずれも | 不明 | 結果を渡さない。確認を待つか、呼び出しを打ち切る |
| 正常終了 | 取り消しが判明 | 確定できなかったことを報告し、呼び出しを打ち切る。代わりの `fail` は作らない |
| 異常終了 | 確定が判明 | 提供者の保証に反する。呼び出しを打ち切り、矛盾を報告する |

`ret none` と `fail none` は値を渡さずに**終了した**ことを表す。確認を待つ間は `tx` が終了していないので、`or` の代替処理も `?` による伝播も始まらない。第3節の `Err(Unavailable)` は、取引中に `accept` が実際に返した値である。確定時の応答がないことからこの値を作ってはならない。

### 確認と打ち切りの責任

- 処理系は[第16章](16-effects.md)の提供者の保証を使う。例えば、確定を求めるまでは変更を外に出さず、その場で破棄できるなら、取り消しの確認に通信は要らない。時間切れや一部の参加者だけの応答から、全体の結果を推測しない。
- 再び問い合わせてよいのは**同じ実行の結果**である。結果が不明なまま本体を再実行したり、逆向きの更新を加えたりしてはならない。確認方法、待つ時間、実行の識別方法はプラットフォームが決める。wheel の関数に識別子を渡す必要はない。
- 確認を打ち切る場合、処理系は対象の実行と打ち切りの理由をプラットフォームへ報告する。打ち切っても取引が取り消される保証はない。呼び出し元の wheel コードには戻らない。後で結果が判明しても、打ち切った呼び出しの続きを起動しない。元の出口を失った場合も、確定の有無だけから戻り値を作り直さない。

### 振込と拒否記録のどちらを照会するか

| 通知が届かなかった箇所 | すでに起きているかもしれないこと | 確認できるまで `submit` が実行しないこと |
| --- | --- | --- |
| 振込の確定 | 残高は 7 と 5、成立履歴は 1 件 | `Ok` の返却、拒否の記録 |
| 閉鎖口座への振込の取り消し | 残高は 10 と 2 に戻った | 拒否の記録 |
| 拒否記録の確定 | 振込の取り消しは確認済みで、拒否履歴も 1 件ある | `Err(Closed)` の返却 |

二つの取引は同じ `t.ticket` を使う。受付番号だけで照会すると、振込の取り消しを知らせる遅れた応答を、拒否記録の応答と取り違えるおそれがある。`bank` は各取引の実行を区別し、確認を打ち切った場合は受付番号と対象の取引を報告する。

### 受付で結果を通知する条件

**初版案**　言語の出口は増やさない。`tx` が結果を返せない間に利用者へ状況を示すのはプラットフォームの役割とする。この例の `bank` では次の条件で受付を運用する。

| 利用者に伝える結果 | 必要な確認 |
| --- | --- |
| `Ok` | この依頼の振込が `Ok` で終わり、口座の変更と成立履歴の追加を含む取引全体が確定した |
| `Err(e)` | この依頼の振込が `fail Err(e)` で取り消された。その後で同じ依頼と理由の `Rejected(t, e)` を記録した別の取引が確定した |
| 確認待ち、または確認の打ち切り | 受付番号と対象の実行を示す。`ledger.Reply` を作らない |

例えば振込の取り消しが確認できていても、拒否記録の確定通知が失われた場合と、拒否記録を確定できなかった場合がある。どちらも `submit` は `Err` を返せない。振込が成立する可能性は既に消えているので、照会の対象は拒否記録だけである。

`bank` は最初の受付で、番号と依頼内容を結び付けてから `submit` を一度だけ開始する。同じ番号で振込元、振込先、金額のどれかが異なる依頼は受け付けない。同じ依頼の再送なら保存済みの応答を返す。応答が残っていなければ、確認できる状況だけを伝える。再実行も、履歴から元の出口を推測して返すこともしない。受付の記録を失って初回かどうか分からない場合も実行を始めない。この方針は二重実行を防ぐため、実際には一度も実行されない場合や、応答が得られない場合を許す。

この運用規則は [`bank.platform.wh`](examples/transfer/bank.platform.wh) にある提供者の約束を具体化したものである。`submit` の `post` から二つの取引の順序は証明できない。[`trace`](03-higher-order.md#呼び出しの順序と回数を契約にする) は関数引数の呼び出し列を扱い、外部から届く取引の通知には適用しない。ここでは外部実装を信用し、モックでは依頼、出口、取引ごとの確認と履歴を照合する。

## 8　照合した範囲

このディレクトリで次の各ファイルを `python3 -B` で実行する。

| モデル | 照合内容 |
| --- | --- |
| [check_effect_contracts.py](check_effect_contracts.py) | 成功経路の各口座と総和の増減を、金額の係数と定数項で照合。入金額、入金先、他の口座の保存、成立履歴の欠落・二重追加・依頼の取り違えを検査 |
| [check_transactions.py](check_transactions.py) | 振込の 5 ファイルで宣言と実装の対応、作用の上限、共同確定の可否を照合。生成した出金額 4 件で確定または取り消し後の残高を確認。振込と受付の計 1,760 通りで出口、残高、履歴、確定回数を比較。四つの出口、契約違反、振込成功後の `fail` が取引の内外で残高と履歴に与える影響を検査 |
| [check_shared_effects.py](check_shared_effects.py) | 手数料の有無による総額の差と、口座を渡す操作の許可を照合。手数料付きの振込 840 通りで 165 通りが確定、675 通りが取り消し。別の口座、同一口座、閉鎖、残高不足、記録不能を含む |
| [check_propagation.py](check_propagation.py) | `checkout` の公開宣言と実装、`payment` の公開宣言を照合。決済 120 通り、二段階の詰め替え、同じ型での伝播、値のない出口、正常終了への置き換えの拒否、取引内外での `ret Err` と `fail Paid` を検査 |
| [check_composition.py](check_composition.py) | パターンによる伝播、不在の伝播、不在時の代替について、1〜5 個の操作の各出口と、順序を保つ括り方の組み合わせを各 15,764 通り比較。読み取った状態、出口、確定した更新が一列に評価した結果と一致。三者の共同確定に二者ずつの保証では足りない例と、同じ実体を二度渡す例を検査 |
| [check_boundaries.py](check_boundaries.py) | 振込二件を一つの取引に含める場合と別々にする場合を 275 通りの入力で比較。対戦の入力列 22,621 通り、確定後の契約違反と表示の失敗を照合 |
| [check_confirmation.py](check_confirmation.py) | 四つの出口について、通知の欠落、一部だけの応答、別の実行の通知、重複を含む 340 通りを照合。振込と受付の 11 ケースで、確認の打ち切り、戻り値、実行回数、残高、履歴を比較。さらに再送時の応答を検査 |

再送の照合では受付番号を 42 に固定した。振込が `Ok` になる経路では実際の確定・取り消しと通知の有無の 4 通り、`Closed`、`Insufficient`、`Unavailable` の各経路では取り消しの通知がない 1 通りと、その通知後に拒否記録の確定・取り消しと通知の有無を組み合わせた 4 通りを調べた。全 19 通りのうち 4 通りで保存済みの応答を返し、残り 15 通りでは応答を補わなかった。すべてで `submit` は一回だけ実行し、口座を入れ替えた再送と額を変えた再送を拒否した。

詰め替えのモデルは例に現れる構文と有限の出口だけを扱う。任意の契約から到達可能な出口を判定する機能は含まない。振込の検査では、出金と入金に[契約から作ったモック](17-tests.md)を使い、記録の可否と通知はテスト側で指定した。残高と履歴の式の照合は、例の形の宣言と成功経路を読み取る Python モデルに限る。受付の記録はメモリ上で保持した。一般の wheel 本体の実行、実 DB の分離制御、受付の永続化や障害復旧は検証していない。
