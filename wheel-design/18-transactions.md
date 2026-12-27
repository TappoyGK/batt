# wheel の設計草案 18　終了の仕方とトランザクション

[草案の目次](README.md) · [記法一覧](notation.md) · [振込の全ファイル](examples/transfer)

**一つの `tx { … }` に含めた操作を、まとめて確定するか、まとめて取り消す。** その中で呼ぶ関数は同じ取引に参加する。途中の関数が正常に戻っても確定しない。どこかで `fail` に到達したら、残りを実行せずに取引全体を取り消す。結果を使って次の取引を始められるのは、その後である。

## 1　振込と拒否記録

口座 A の残高は 10、B は 2。A から B へ 3 を送る。B が閉鎖済みだと入金時に分かったら、先の出金を取り消す。受付ではその結果を使って、振込を拒否した事実を記録する。

[main.entry.wh](examples/transfer/main.entry.wh)

```wheel
on bank
use payment

impl fn submit(a: ledger.Accounts, j: ledger.Journal; t: ledger.Request): ledger.Reply
    !{tx(a!debit, a!credit, j!record), tx(j!reject)}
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

`submit` は拒否を記録した後、最初の取引から受け取った理由を `ret ledger.Err(e)` で返す。二つの取引は独立している。最初の取り消しと次の確定の間に停止すれば、拒否記録は残らない。この例は拒否記録の操作自体が成功する場合を扱う。

## 2　呼び出し側が読む宣言

[payment.spec.wh](examples/transfer/payment.spec.wh)

```wheel
on bank

fn transfer(a: ledger.Accounts, j: ledger.Journal; t: ledger.Request): ledger.Reply
    !{a!debit, a!credit, j!record}
    post failed ⇔ result ≠ ledger.Ok
    post result = ledger.Ok ⇒
        ∑(p ∈ dom(after.a.balance)) after.a.balance[p] =
        ∑(p ∈ dom(before.a.balance)) before.a.balance[p]
```

`transfer` は呼び出し側の取引に参加し、出金、入金、成立履歴の記録を行える。一つ目の `post` により、`Err` で終われば同じ取引の先行する更新も消える。二つ目の `post` により、`Ok` で戻ればこの呼び出しの前後で全口座の残高の総和が等しい。呼び出し側はこの二つを実装を開かずに利用できる。

[bank.platform.wh](examples/transfer/bank.platform.wh)

```wheel
use ledger

entry fn submit(a: ledger.Accounts, j: ledger.Journal; t: ledger.Request): ledger.Reply
    !{tx(a!debit, a!credit, j!record), tx(j!reject)}
    post ¬failed
```

`submit` は自分で取引を開始し、結果を受け取って処理できる。`post ¬failed` により、`Err` を返す場合も正常終了する。二つの関数の戻り型は同じ `ledger.Reply` である。

| [第16章](16-effects.md) の作用の上限 | この宣言で許されること |
| --- | --- |
| `!{a!debit, a!credit}` | 呼び出し側が始めた取引の中で、出金と入金を行う |
| `!{tx(a!debit, a!credit)}` | 出金と入金の両方を含められる取引を始める |
| `!{tx(a!debit), tx(a!credit)}` | 出金だけの取引と入金だけの取引を始める。両方を一つの取引に含める許可はない |

`tx(…)` 一つが、一度の取引に含められる操作の上限を表す。より少ない操作でもよい。回数、順序、実行する義務は表さない。`submit` が拒否を必ず記録するか、残高がいくら動くかまでは、上の宣言からは分からない。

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

// 取引中にこの残高と閉鎖口座の集合を変更できるのは、この Accounts の操作だけ。
tx effect Accounts {
    balance: Account ⇀ ℕ
    closed: Set[Account]
}
tx effect Journal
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

fn Journal!record(t: Request): Reply
    post ¬failed
    post result = Ok ∨ result = Err(Unavailable)

fn Journal!reject(t: Request, reason: Reason): Entry
    post ¬failed

fn Numbers!issue(): Ticket
```

- `tx effect` の操作は、実行中の取引に参加する。取引の外で直接呼ぶことはできない。
- `final effect` の操作は取り消しを保証できない。ここでは受付番号を振込の前に発行しておき、振込が失敗しても番号は使用済みのままにする。
- 分類を付けていない `effect` にも取引への参加の保証はない。`final effect` と同様に取引の外でだけ使える。
- `fresh` は第16章の個体生成で、外部操作の組には含めない。失敗の理由に含めて渡された新しい個体も、将来作る個体と区別できる。

## 3　参加する関数の実装

[payment.wh](examples/transfer/payment.wh)

```wheel
on bank

impl fn transfer(a: ledger.Accounts, j: ledger.Journal; t: ledger.Request): ledger.Reply
    !{a!debit, a!credit, j!record}
{
    let ledger.Yen(n) ≔ t.amount
    let ledger.Ok ≔ a!debit(t.source, n)?
    let ledger.Ok ≔ a!credit(t.target, n)?
    match j!record(t) {
        ledger.Ok ↦ ret ledger.Ok
        ledger.Err(e) ↦ fail ledger.Err(e)
    }
}
```

出金時の残高不足なら `Insufficient`、入金時の口座閉鎖なら `Closed` が返る。どちらも操作の契約によって `fail Err(…)` になる。取引がそこで終わるので、`?` がその失敗を受け取って次の処理を選ぶことはない。

成立履歴を記録できなかった場合、`record` は `Err(Unavailable)` で**正常に**戻る。そこで `transfer` が `match` で値を調べ、`fail` を選ぶ。これで先の出金と入金も消える。ここを `ret ledger.Err(e)` に変えると、型は合っていても `transfer` の公開契約に違反する。

### 振込の総額を検査する

[第16章](16-effects.md) の規則で、提供者が公開した出金・入金の契約と、取引中に別の実体が口座の状態を変更しないという保証を仮定する。wheel 側で示すのは、これらから `transfer` の事後条件が導けることである。

取引中に `transfer` に入った時点の残高の総和を S、指定額を n 円とする。`Yen` は `Amount` の唯一のケースなので、`let ledger.Yen(n) ≔ t.amount` で正の n を取り出せる。

| 正常に進む経路 | その時点の総和 | 根拠 |
| --- | --- | --- |
| 出金直後 | S − n | `debit` の `with` が出金元の残高だけを変更する |
| 入金直後 | (S − n) + n | `credit` の `before` が出金直後の状態。入金先だけを変更する |
| 成立履歴の記録直後 | S | `Journal` の操作は `Accounts` の状態を変更しない |

同一口座への振込でもこの計算は成り立つ。途中で `fail` になれば、取り消す基準は `transfer` の呼び出し直前ではなく `tx` の開始時点になる。処理系が総和を計算するために全口座を実際に読み出す必要はない。

入金だけを `a!credit(t.target, n − 1)` に変えると、金額の型は合っていても総和が S − 1 になる。口座 A に 100 円、B に 10 円あり、30 円を送ると 70 円と 39 円になる。この差は外部実装を実行せずに分かる。

総和だけでは、誤って出金元に入金した実装も、何も送金せず成功を返す実装も排除できない。どの口座の残高がいくらになるかは、別の契約や[独立したテスト](17-tests.md)で確認する。

## 4　出口と契約

`ret` と `fail` が渡す値は、どちらもその関数が宣言した戻り型で検査する。失敗専用の戻り型や関数種別は設けない。[第5章](05-control.md) の末尾式を使ってもよい。

| 出口 | `defined` | `failed` | 実行中の取引 |
| --- | --- | --- | --- |
| `ret e` | 真 | 偽 | 呼び出し側に戻る。取引の末尾まで正常に終われば確定 |
| `fail e` | 真 | 真 | 取引全体を取り消し、値を渡す |
| `ret none` | 偽 | 偽 | 呼び出し側に戻る。取引の末尾まで正常に終われば確定 |
| `fail none` | 偽 | 真 | 取引全体を取り消し、値を渡さない |

[第6章](06-errors.md) の `or none` を宣言した関数だけが下の二つを使える。`none` を格納したり比較したりはできない。正常な不在を許す探索は次のように書ける。

```wheel
fn get[K, V](m: K ⇀ V, k: K): V or none
    defined ⇔ k ∈ dom(m)
    failed ⇔ false
    post result = m[k]
```

- `defined ⇔ P` と `failed ⇔ Q` は四つの出口すべてで検査する。Q には入力と `defined` を使える。値を渡さない場合もあるので `result` は使えない。`failed ⇔ ¬defined` と書くと、不在のときに限り異常終了する。
- `post` は値を渡す両方の出口で検査する。`fail e` で渡す値も対象になる。値がない出口に対して `post ¬failed` だけで正常終了は保証できない。
- `Ok` と `Err` は利用者が定義するケース名で、値だけでは確定を決めない。契約が許せば `ret Err(e)` も `fail Ok` も書ける。
- 契約違反は四つの出口に含めない。未確定の変更を破棄し、違反を報告して停止する。契約を満たす `fail` は [第17章の `trap`](17-tests.md) が期待する違反には当たらない。

### どこで結果を使えるか

取引中に `fail` が起きたら、同じ取引の中にある `match`、`?`、`or` の続きは評価しない。途中の wheel 関数の出口でも契約を検査し、取り消しが完了してから `tx` 式の外へ結果を渡す。`ret none` など正常に戻る経路なら、取引中も通常の分岐を使える。

取引の外での呼び出しと、終了した `tx` 式の結果には次を適用する。

| 結果を受け取る形 | 振る舞い |
| --- | --- |
| 末尾の呼び出し、末尾の `tx { … }` | 受け取った出口をそのまま渡す |
| `let Ok(x) ≔ f()?` | 一致すれば続行する。不一致のケースを伝播するときは終了の仕方も保つ |
| `let x ≔ f()?` | 値があれば続行する。不在なら `ret none` と `fail none` を区別して伝播する |
| `match`、通常の値の束縛 | 渡された値を使い、呼び出し側が自分の出口を決める |
| `f() or g()` | 不在なら g を呼ぶ。選んだ側の出口を使う |

例えば [得点を保存する例](examples/turns/main.entry.wh) の `tx { p!save(total) }?` は、保存の確定または取り消しを終えた後に `?` を適用する。それ以降の `fail` や契約違反で、すでに確定した変更は取り消せない。

この草案の例では、異常終了で渡す値を途中の各関数と `tx` 式がそのまま受け取れる型にそろえた。不在を伝播する場合は各出口に不在を許す。異なる型を返す関数をまたぐとき、失敗時に届き得る結果を公開契約だけからどこまで判定できるかは未決定。

## 5　合成と確定

1. `tx { … }` が一つの取引を開始する。関数の呼び出し、`entry` への出入り、`on` 宣言で暗黙に取引は始まらない。取引の内側から別の `tx` を始めることは、間接呼び出しも含めて禁止する。
2. 参加するすべての呼び出しが一つの状態を共有する。後続の操作は先行する更新を読める。関数を切り出しても、独立した確定や部分的な取り消しは生じない。
3. 関数を呼ぶたびに、公開宣言の作用を実引数に置き換える。同じ取引内の操作を合併し、外側ではその全体を一つの `tx(…)` として検査する。宣言にある一つの組に収まらなければ拒否する。異なる組の許可を足し合わせてはならない。
4. プラットフォームとの接続時に、組全体について共同確定と取り消しの保証が宣言されているかを検査する。保証は提供者の責任であり、実装による達成を wheel が検証することはない。A と B、B と C がそれぞれ共同確定できても、A、B、C 全体の保証にはならない。接続先の名前だけでは判定しない。
5. wheel 側に必要な契約検査を終え、全体が正常に終わったときだけ一度確定する。外からは確定した取引を一件ずつ実行した場合と同じ結果に見えることを要求する。ロックの粒度や更新の保持方法は処理系が選ぶ。

例えば、残高 10 の口座から 6 と 5 を順に送る。同じ `tx` なら二件目の残高不足で一件目も取り消され、残高は 10 になる。別々の `tx` なら一件目は確定済みで、残高は 4 のままになる。どちらにも同じ `transfer` を使える。

## 6　照合した範囲

このディレクトリで次の各ファイルを `python3 -B` で実行する。

| モデル | 照合内容 |
| --- | --- |
| [check_effect_contracts.py](check_effect_contracts.py) | 成功経路の総和の増減を式で比較。入金が 1 円少ない実装と、他の口座の残高が保たれる根拠を欠く宣言を区別 |
| [check_transactions.py](check_transactions.py) | 振込の 5 ファイルで宣言と実装の対応、作用の上限、共同確定の可否を照合。生成した出金額 4 件で確定または取り消し後の残高を確認。振込と受付の計 1,760 通りで出口、残高、履歴、確定回数を比較。四つの出口と契約違反も検査 |
| [check_composition.py](check_composition.py) | パターンによる伝播、不在の伝播、不在時の代替について、1〜5 個の操作の各出口と、順序を保つ括り方の組み合わせを各 15,764 通り比較。読み取った状態、出口、確定した更新が一列に評価した結果と一致 |
| [check_boundaries.py](check_boundaries.py) | 振込二件を一つの取引に含める場合と別々にする場合を 275 通りの入力で比較。対戦の入力列 22,621 通り、確定後の契約違反と表示の失敗を照合 |

振込の検査では、出金と入金には[契約から作ったモック](17-tests.md)を使い、履歴の動作はテスト側で指定した。総和の照合は、この例の形の宣言と成功経路を読み取る Python モデルに限る。一般の wheel 本体の実行、実 DB の分離制御、障害復旧は検証していない。確定通知が途切れて結果が不明な場合は、取り消しが済んだと仮定できない。呼び出し側への通知方法は未決定。
