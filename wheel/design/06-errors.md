# wheel の設計草案 06　不在、失敗と契約違反

> 無はないから無である。

**不在を値にしない。** ある入力に対して値が得られたときだけ、その値を束縛できる。結果がないときは引き渡すものがない。batt の `or none` が守っていたこの性質を、[草案 01 の部分写像](README.md) と [草案 02 の契約](02-functions.md) に接続する。

## 1　値が存在する範囲も仕様にする

```wheel
fn first[T](xs: Seq[T]): T or none
    defined ⇔ 0 ∈ indices(xs)
    failed ⇔ false
    post result = xs[0]
```

例えば `first([7])` から得られるのは 7。空列に対する呼び出しも許されるが、値を渡さずに完了する。空列そのものは長さ 0 の列という値である。

| 契約 | 責任 | `first` の例 |
| --- | --- | --- |
| `pre` | 呼び出し側が入力を満たす | 空列を含めて呼べる。非空の前提は置かない |
| `defined ⇔` | 実装側が値を渡す条件を守る | 出口では、非空なら値を渡し、空なら渡さない |
| `failed ⇔` | 実装側が異常終了する条件を守る | 空列でも非空列でも `fail` しない。停止性は別に確認する |
| `post` | 実装側が実際に渡した値を保証する | 先頭要素と等しい |

`defined` は値を渡す場合に真となる。`⇔` は左右の条件が必要十分の関係にあることを表す。すべての入力で `first` が正常に完了すると示せたとき、値の有無と内容は次の二式で表せる。

```text
dom(first) = { xs ∈ Seq[T] | 0 ∈ indices(xs) }
∀xs ∈ dom(first). first(xs) = xs[0]
```

普通の `pre 0 ∈ indices(xs)` に置き換えると、空列での呼び出しが契約違反になり、仕様が変わる。先頭の値が 0、偽、空文字列でも値は存在する。

`defined ⇔` の検査を実行時に残す場合は、値を渡す出口で右辺が真であること、渡さない出口で偽であることを検査する。後者には `result` がなく、`post` の `xs[0]` も実行しない。契約違反を代替処理で隠してはならない。検査のために本体を再実行する必要もない。終了しない計算にはどちらの出口もなく、停止性の保証は別に必要になる。

### 関数を含む要素でも先頭を指定する

**提案**　`post result = xs[0]` を維持し、T に等値判定を要求しない。[ヘッダー](14-modules.md)は上のままで、実装を次のように書ける。

```wheel
impl fn first[T](xs: Seq[T]): T or none {
    if empty(xs) then none
    else
        let a: T ≔ xs[0]
        a
}
```

空列では値を渡さず、添字も使わない。非空なら 0 は有効な添字で、`xs[0]` の値を a に束縛してそのまま返す。したがって `result = xs[0]` は `a = a` に帰着する。[第4章の `Actor[S]`](04-interfaces.md) を入れても `update` や `draw` の比較も呼び出しも発生しない。

| 非空の枝で返すもの | 提供側の検査 |
| --- | --- |
| `xs[0]`、またはそれを束縛した a | 同じ値なので成立 |
| `xs[i]` | `i = 0` が分かれば成立。添字が有効なだけでは足りない |
| 長さが 2 以上なら `xs[1]`、それ以外は `xs[0]` | `[7, 8]` に対して 8 を返す反例がある |

異なる位置に同じ値があってもよい。契約が保証するのは返した値の等しさであり、実装がどの位置を読んだかは問わない。等式を契約から消すと、表の最後の実装も残りの条件を満たしてしまう。

提供側は型パラメータ T のまま本体を検査する。等式を証明できず、公開宣言の範囲では実行時に比較もできない場合は、未確認の事後条件を示してその実装を受理しない。実装の都合で T の制約を増やしたり、利用箇所を探して現に渡される型だけで検査したりしない。正しい実装でも、等しさが自明でなければ[証明](13-proofs.md)を補う必要がある。

### 値の有無と終了の仕方

[第18章の案](18-transactions.md)では `ret none` と `fail none` はどちらも値を渡さない。前者は正常終了、後者は異常終了で、トランザクションに残る更新が異なる。どちらでも `defined` は偽になる。値を渡す場合には `fail Err(e)` でも `post` を検査する。

## 2　batt から継承すること

比較対象は batt の [関数シグネチャ](../../docs/spec.md#L385) と [パターン分解宣言](../../docs/spec.md#L705)、[欠損のテスト](../../tests/lang/or_none.test.bt)、[列挙型の伝播テスト](../../tests/lang/let_propagate.test.bt)。

```batt
fn sum_two_positives(a: i64[], b: i64[]) -> i64 or none {
    let x = find_positive(a)?
    let y = find_positive(b)?
    return x + y
}
```

batt の `T or none` は戻り値専用の形式。呼び出した場所で処理を要求する。値のある経路では後続の処理が T をそのまま使える。

| batt の書き方 | 意味 |
| --- | --- |
| `let x = f() else { … }` | 欠損時は後続へ進まない処理を実行する |
| `if let x = f() { … }` | 値があるときだけ束縛する |
| `let x = f()?` | 欠損時は現在の欠損あり関数から `none` を返す |
| `f() or g()` | 左に値があるとき右を評価しない。代替先も欠損を返せる |
| `return f()` | 呼び出し先の値または欠損をそのまま返せる |

batt では `let saved = f()` で欠損ごと保管したり、`T or none` をフィールド、引数、列の要素の型にしたりはできない。`let _ = f()` による未処理の破棄も拒否する。`ensures` の `result` は値を返す場合の T で、`none` の経路では検査しない。

一方、batt の列挙型にも `let Res.Ok(x) = f()?` がある。こちらは残りのケースを返し、条件を満たせば別の列挙型の同名ケースにも渡せる。`? else` で一部を手元で処理する形もある。列挙型の早期返却では通常の事後条件が適用される。[batt のテスト](../../tests/lang/let_propagate.test.bt)は、一度だけ読み取り、一致したときだけ後続の更新を行うことも検査している。

### batt で確かめた境界

```batt
fn first(xs: i64[]) -> i64 or none
    ensures xs.len() > 0 && result == xs[0]
{
    return none
}
```

batt の既存バイナリでは、上の関数に `[7]` を渡しても `first(xs) or -1` は −1 になる。値が返らなければ `ensures` の検査対象がないためで、batt の仕様どおり。第 1 節の契約なら、非空の入力で値を渡さず終了した時点で `defined ⇔` 違反を検出できる。

呼び出す関数も呼び出される関数も `Res or none` を返し、`Res` が `Ok(i64)` と `Err(text)` を持つ例を batt 0.3.3 で試した。

| batt で試した形 | 結果 |
| --- | --- |
| `let Res.Ok(d) = probe(x)?` | 不在を処理していないため拒否 |
| `let r: Res = probe(x)?` の次に `let Res.Ok(d) = r?` | 伝播先が列挙型そのものを返さないため、二行目で拒否 |
| `let r: Res = probe(x)?` の次に `match r` | 不在、一致、診断の 3 入力で期待どおり動作 |

[第5節の `locate`](#宣言が一つなら位置を返す) は、最初の形で不在と別のケースの両方を扱えるようにする wheel の拡張案である。

## 3　呼び出しの規則

wheel でも `T or none` は関数の返し方だけを表す。`none` は値を渡さず完了する経路を指定する記法とする。関数自体は引数に渡したり格納したりでき、そのシグネチャには値を返さない場合があることが残る。

```wheel
let x: T ≔ first(xs) or fallback()
if let x: T ≔ first(xs) then onValue(x) else onEmpty()
```

各例で `xs: Seq[T]` とし、`first(xs)` は一度だけ実行する。[束縛する型](10-inference.md#局所変数に型を書く範囲)への所属違反では `else` に進めない。`or` の右辺と `if let` の `else` 側は、値を受け取らなかったときだけ実行する。右辺にも同じ返し方の関数を置ける。どちらからも値が得られなければ、呼び出した場所でさらに処理するか、同じ返し方を許す関数に委譲する。

| 例 | 受け付けない理由 |
| --- | --- |
| `let saved: T ≔ first(xs)` | 値がない経路の扱いが決まっていない |
| `let _: T ≔ first(xs)`、未処理の呼び出し文 | どちらの経路も処理せずに捨てている |
| `let x: T ≔ none`、`[none]`、`first(xs) = none` | 束縛、格納、比較の対象になる値がない |
| `field: T or none`、`Seq[T or none]` | 値の型が必要な位置に戻り値形式を書いている |

### 不在のときだけ外部操作を行う

**初版案**　[`∧` と `∨`](05-control.md#右辺を評価する条件)は真偽を調べる。`or` は左から受け取った値をそのまま使うか、不在を受け取って代わりの式へ進むかを決める。`false`、0、空列、`Err(e)` はいずれも値なので、代わりの式は評価しない。

- [batt](../../docs/spec.md#L605) と同じく、左辺が `T or none` のとき右辺は `T` または `T or none`。前者なら式全体は `T`、後者なら `T or none` となり、値が得られない場合をさらに扱う必要がある。`a or b or c` は `a or (b or c)` と読み、a、b、c の順で必要なところまで進む。
- `or` は `if let` と同じく、不在をその場で処理する位置なので、左右に作用のある呼び出しを直接書ける。選んだ側の出口を保つ。`or` を含む式を別の関数の引数や集計の項にするなら、[第2章](02-functions.md#戻り値をいったん変数で受ける場合)に従い、両辺を調べて式全体が純粋で、戻るなら正常に値を渡すと確認する。右辺に外部操作があれば、`or` 全体の結果を先に受ける。右辺だけを先に `let` で受けると毎回その操作が起きてしまう。

例えば、手元の設定を優先し、キーがなければ外部の設定を調べる。両方とも不在なら無効とする。操作の宣言は次のとおり。

```wheel
tx Settings {
    fn read(key: Text): Bool or none
        may fail
    fn fallback(key: Text): Bool or none
        may fail
}
```

この操作を使う関数の公開宣言と実装を示す。`get` は[この節の部分写像の探索](#部分写像との関係)を使う。

```wheel
fn enabled(s: Settings; local: Text ⇀ Bool, key: Text): Bool !{tx(s!read)}
    may fail
    post key ∈ dom(local) ⇒ (¬failed ∧ result = local[key])
```

```wheel
impl fn enabled(s: Settings; local: Text ⇀ Bool, key: Text): Bool !{tx(s!read)} {
    get(local, key) or tx s as r { r!read(key) } or false
}
```

| 手元の設定 | 外部の設定を読む取引 | この実装の出口 |
| --- | --- | --- |
| `false` | 開始しない | `ret false` |
| `true` | 開始しない | `ret true` |
| キーなし | 確定し `ret v` を渡す | `ret v` |
| キーなし | 取り消して `fail v` を渡す | `fail v`。v が偽でも値がある |
| キーなし | 確定し `ret none`、または取り消して `fail none` を渡す | 最後の `false` を選んで `ret false` |
| キーなし | 確定または取り消しを未確認 | 戻らない。最後の `false` に進まない |

この例では取り消しを確認した後の不在にも既定値を使う。`or` はエラーの種類を判別しない。失敗を必ず伝えたい場合は、次の例のように取引の中で代替を選ぶ。伝播する `fail none` には、不在を許す出口か[明示的な詰め替え](18-transactions.md#呼び出しごとの検査)が要る。

**公開宣言で読める範囲**　手元に設定があれば、戻るときにはその真偽を正常に渡す。[`!{tx(s!read)}`](16-effects.md#作用の上限) は読み取りを許す上限で、読み取らなかったことまでは保証しない。例えば手元が `false` のときに外部の `true` を読んで捨て、`ret false` で返してもこの契約を満たす。読み取りを省く判断を呼び出し側だけで確認したいなら、そこで `get(local, key) or tx s as r { r!read(key) } or false` と書ける。`get` の公開契約と短絡の規則だけで、手元に値があれば取引を始めないと分かる。

#### 取引の境界をまたぐ場合

同じ `Settings` の実体で、主設定の `read` を a、予備の `fallback` を b とする。次の二式は、どちらも `Bool or none` を返す。どちらの操作も `may fail` を宣言している。

```wheel
tx s as r { r!read(key) or r!fallback(key) }
tx s as r { r!read(key) } or tx s as r { r!fallback(key) }
```

| a の出口 | 一つの取引 | 別々の取引 |
| --- | --- | --- |
| `ret none` | 同じ取引で b を読む | a の確定を確認してから b の取引を始める |
| `fail none` | b を読まず取引を取り消し、`fail none` を渡す | a の取り消しを確認してから b の取引を始める |
| `ret v`、`fail v` | b を読まない | b を読まない |

[実行中の取引で生じた失敗](18-transactions.md#どこで結果を使えるか)や、呼び出しに `fail { … }` を指定した失敗は `or` より先に伝播する。`tx` の外に出た後は、すでに確定した変更や取り消しを後続の選択で変えられない。返す値が等しいことだけを根拠に、処理系が `or` を取引の内外に移してはならない。

### 値があるときだけ先へ進む

```wheel
fn sumTwo(a: Seq[ℤ], b: Seq[ℤ]): Positive or none ≔
    let x: Positive ≔ findPositive(a)?
    let y: Positive ≔ findPositive(b)?
    x + y
```

最初に正数がなければ、x を束縛せず、b も調べずに終わる。伝播先に `defined ⇔` があれば、この出口も検査対象になる。

### 左辺に合わなければそこで返す

**初版案**　batt の二つの `?` を `let` の一つの規則で扱う。`let P ≔ e?` は e を一度だけ評価する。値があり、左辺 P の形に合えば束縛して続ける。不在または別のケースなら、`ret` と `fail` の区別を保ってその場で返す。

| 左辺と右辺 | 続ける場合 | そこで返す場合 |
| --- | --- | --- |
| `let x: T ≔ find()?` | 値を受け取って x を束縛する | 不在 |
| `let Parsed(e, rest) ≔ item(c)?` | `Parsed` の二つの値を束縛する | `Failed(d)` |
| `let Ok(d) ≔ probe(s, x)?` | `Ok` の中の d を束縛する | `Err(e)` または不在 |

- **左辺**　型を書いた名前、`_: T`、型を書いた組は値のある経路を受け取る。ケースを指定した場合はそのケースだけを受け取る。`let ledger.Ok ≔ …?` のように中身のないケースも値である。
- **検査**　[第10章の束縛](10-inference.md#局所変数に型を書く範囲)と同じ型検査を行う。`let n: Positive ≔ first(xs)?` で 0 を受け取れば所属違反になる。0 を不在に変えたり、型の違いを別のケースとして返したりはしない。
- **位置**　`?` は `let` の右辺全体に一つ付ける。`f(g()?)` のように引数の途中には置かない。右辺の戻り型に `or none` も左辺に合わないケースもなければ、`?` を拒否する。例えば `let ledger.Yen(n) ≔ t.amount` は一ケースだけの分解なので普通の `let` で足りる。`fail` する可能性だけでは `?` を付けられない。
- **返す先**　その `let` を囲む最も内側の関数、匿名関数、`tx` 本体の出口へ返す。`if` や `match` の枝を抜けただけで続きを実行することはない。`tx` 内の関数が `ret none` で返っても、その関数を呼んだ側は同じ取引の中で不在を扱える。
- **先に伝播する失敗**　実行中の取引で生じた `fail` と、呼び出しに [`fail { … }`](18-transactions.md#呼び出しごとの検査) を指定して伝播する `fail` は、左辺との照合に到達しない。契約違反も `?` では処理できない。

### 返せるかをどこで検査するか

`?` を付けられるかは右辺の戻り型と左辺の形で決まる。例えば [`debit`](examples/transfer/ledger.tx.wh) の `Reply` には `Ok` と `Err` があるので、`let ledger.Ok ≔ s!debit(p, n)?` は書ける。契約から `Err` は必ず `fail` で、取引中の照合まで届かないと分かっても、この判定は変えない。

次に、右辺の公開契約とその場所の条件から、返す先に届き得る出口を調べる。右辺の実装を読んで経路を消さない。呼び出し先の契約の検査は左辺との照合に先立つ。`?` で返す側でも通常どおり戻り型と `defined`、`failed`、値がある場合の `post` を検査する。

| 返すもの | 必要な条件 |
| --- | --- |
| `ret none`、`fail none` | そのまま伝播するには返す先にも `or none` が要る。渡す値がないので、両側で値の型が異なってもよい |
| `ret` で届いた別のケース | 同じ直和型の宣言に属し、そのケースを返す先の型引数で構築できる。中身にも通常の型と所属の検査を適用する |
| `fail` で伝播する値 | [第18章](18-transactions.md#呼び出しごとの検査)どおり、同じ型ならそのまま渡す。型引数を含めて型が違えば明示的な詰め替えが要る |

例えば `Result[Decl, Diagnostic]` に対して左辺で `Ok` を指定すると、残る `Err(Diagnostic)` は、正常終了なら `Result[Span, Diagnostic]` にも返せる。返す先が `Result[Span, Text]` なら診断をそのまま渡せない。異常終了の詰め替えを指定しても `ret Err(e)` には適用されない。

たとえば `probe` から `ret none` が届き得るのに、伝播先が不在を許さない場合は、`let` の位置で「`ret none` を返せません」と両方の戻り型を示す。通常の不在には `if let` や `or` を使える。`fail none` を値のある失敗に変えるときは `fail { none ↦ SaveUnavailable }` のように明示する。

batt の [`cross_enum` と `handle_io`](../../tests/lang/let_propagate.test.bt) は別の列挙型への同名ケースの伝播や `? else` を使っている。wheel の初版案では、別の宣言への対応付けや一部のケースの処理を `match` に書く。ケースごとの記述は増えるが、別々に定義された二つの `Err` を同じ意味で扱うと決めた箇所が分かる。

### 部分写像との関係

`m: K ⇀ V` と `k ∉ dom(m)` に対して、m には k をキーとする組が一つもない。`m[k]` は所属が必要な読み取り。所属が分からない場所で使う関数を次のように定義できる。

```wheel
fn get[K, V](m: K ⇀ V, k: K): V or none
    defined ⇔ k ∈ dom(m)
    failed ⇔ false
    post result = m[k]
```

対応する実装では、所属を調べた枝の中でだけ読み取る。

```wheel
impl fn get[K, V](m: K ⇀ V, k: K): V or none {
    if k ∈ dom(m) then m[k] else none
}
```

キーがある枝で `m[k]` をそのまま返せば、`first` と同じ根拠で `post` が成立する。[第13章の規則案](13-proofs.md)では、どちらの実装にも証明の追記を要求しない。キーがない枝では `m[k]` を読まない。キー K は所属判定のために等値判定を要する。値 V には比較できない `Actor[S]` も使える。

例えば取引中に自然数を引く `get(m, k) or 0` を考える。k が欠けていれば、`ret none` を受けて 0 を使う。`failed ⇔ false` を `may fail` に変えると、同じ入力で `fail none` を返す実装も残りの契約を満たす。その場合、伝播先がすべて不在を許せば 0 を使う前に取引が取り消される。値を要求する伝播先では[第18章](18-transactions.md)の詰め替えが必要になる。`post ¬failed` を足しても値のない経路は検査されない。そこで `first` と `get` は値の有無にかかわらず `fail` しないと明記した。この保証から停止性は導けない。

同じ入力に対する二つの純粋な探索 f と g がどちらも正常に完了するとする。`f(x) or g(x)` が値を持つ範囲は `dom(f) ∪ dom(g)`。両方に値があれば左が優先される。値を受け取ったときだけ次へ渡す合成では `dom(g ∘ f) = { x ∈ dom(f) | f(x) ∈ dom(g) }`。関数の定義域を必ず列挙できるという仮定は要らない。

作用を伴う呼び出しでは入力だけで値の有無が決まるとは限らない。事前の存在確認と実際の読み取りに分割せず、一度実行した結果に基づいて分岐する。

## 4　キャッシュには検索した事実を残す

```wheel
record Cache {
    searched: Set[Text]
    found: searched ⇀ Decl
}
```

同じスコープの同じ版について、探索が正常に済んだ名前を `searched` に加える。一意に見つかった宣言だけを `found` に登録する。重複診断を返した探索はこのキャッシュに登録しない。

| 観測できる事実 | 分かること |
| --- | --- |
| `x ∉ searched` | 探索結果を再利用できない |
| `x ∈ searched ∖ dom(found)` | 検索済みで該当する宣言がない |
| `x ∈ dom(found)` | 宣言 `found[x]` を使える |

前案の `Option[Option[Decl]]` では `Some(None)` を記録していた。ここで保存したかった追加情報は「調べた」という事実であり、上の二つの集合の差から空振りを導ける。

### Option との比較

数学的には、固定した集合 S 上の部分写像と、各キーに `Some(v)` または `None` を対応させる全域写像は相互変換できる。一方、プログラムで許す操作は異なる。`Option[T]` は欠損そのものを引数に渡せ、列にも入れられる。wheel の不在にはその操作を与えない。利用者が直和型で業務上の状態を定義する自由は残るが、言語が不在を自動的にケースへ包む規則は設けない。

## 5　不在と診断の違い

### 実際のコンパイラでの使い分け

- [find_local_declared_type](../../modules/batt_lang/checker.bt/env.bt#L1141) はメイン側の検索が空振りなら `or` でプラットフォーム側を調べる。ここでの欠損は検索を続けてよいことを表す。
- [lookup_type](../../modules/batt_lang/checker.bt/env.bt#L1148) は型が見つからない場合などに `#fail` で診断を記録してから `none` を返す。失敗理由はチェッカーの状態にある。
- [lookup_var](../../modules/batt_lang/checker.bt/env.bt#L1227) は検索結果を `?` で取り出し、見つかったときだけ `VarId` を構築する。返る ID の範囲を `ensures` で保証する。

### 名前解決

コンパイラで名前 `x` を解決する。内側のスコープを調べた結果によって、次に行うことが違う。

| 内側の宣言 | 外側の宣言 | 期待する動作 |
| --- | --- | --- |
| 0 件 | 1 件 | 外側の宣言を使う |
| 1 件 | 何件でも | 内側の宣言を使い、外側を調べない |
| 2 件以上 | 1 件 | 内側の重複を報告し、外側を調べない |
| 0 件 | 0 件 | 全体を調べた側が未定義を報告する |

```wheel
type Result[T, E] ≔ Ok(T) | Err(E)

fn probe(s: Scope, x: Text): Result[Decl, Diagnostic] or none
    defined ⇔ x ∈ image(s.name)
    failed ⇔ false
    post (match result {
        Ok(d) ↦ d ∈ s.decls ∧ lookup(s, x) = {d}
        Err(_) ↦ count(lookup(s, x)) > 1
    })
≔
    let ds: Set[Decl] ≔ lookup(s, x)
    if empty(ds) then none
    else if count(ds) = 1 then Ok(only(ds))
    else Err(duplicate(x, ds))

fn resolve(inner: Scope, outer: Scope, x: Text): Result[Decl, Diagnostic] ≔
    probe(inner, x) or probe(outer, x) or Err(undefined(x))
```

[第1章の `lookup`](README.md) を使う。`only` は要素が一つの集合からその値を取り出す。ここでは `only`、`duplicate`、`undefined` は純粋で `failed ⇔ false` を約束するとする。

`none` が現れるのは `probe` の結果を決める末尾の枝。どの宣言も見つからなければ、次の探索へ進む。重複が見つかれば、`Err` は診断を持つ値なので `or` はそこで止まる。最終的に未定義と判断できるのは、探索範囲を決めた `resolve` である。

`Result` は通常の直和型。失敗した式の位置や競合した宣言のような、相手に伝える内容がある。契約違反はこの経路に流さず、違反した箇所と条件を報告する。動的に呼び出し元を探す例外機構は初期案に加えない。

### 宣言が一つなら位置を返す

```wheel
fn locate(s: Scope, x: Text): Result[Span, Diagnostic] or none
    defined ⇔ x ∈ image(s.name)
    failed ⇔ false
≔
    let Ok(d) ≔ probe(s, x)?
    Ok(s.span[d])
```

| x という名前の宣言 | `probe` が返すもの | `locate` が返すもの | `s.span` の読み取り |
| --- | --- | --- | --- |
| 0 件 | `ret none` | `ret none` | なし |
| 1 件 | `ret Ok(d)` | `ret Ok(s.span[d])` | d の位置だけ |
| 2 件以上 | `ret Err(e)` | `ret Err(e)` | なし |

`probe` の公開契約から `Ok(d)` のとき `d ∈ s.decls` と分かる。[`Scope`](README.md) の `span: decls → Span` から添字の条件を満たす。`defined` の条件は `probe` と `locate` で同じであり、重複時も値がある。

`Ok(d)` を受け取る一行を読むだけで、次の行で使えるものは分かる。そこで返すのが `Err` だけか、不在もあるかは `probe` の宣言を読む必要がある。`locate` から `or none` を消すと、0 件の経路を返せないため束縛の位置で拒否する。`probe` の `failed ⇔ false` を `may fail` に変えれば、`fail Err(e)` も考慮する必要がある。型引数が `Decl` から `Span` に変わるので、異常終了をそのまま伝播できない。詰め替えだけを足しても `locate` の `failed ⇔ false` には合わない。

### 二段に分けると出口を失う場合

取引の外で `read()` が `Result[ℕ, Text] or none` を返し、呼び出し側も同じ戻り型を持つとする。次の二つの書き方を比べる。

```wheel
let Ok(n) ≔ read()?
Ok(n + 1)
```

```wheel
let r: Result[ℕ, Text] ≔ read()?
let Ok(n) ≔ r?
Ok(n + 1)
```

`read()` が `fail Err("missing")` を返した場合、一つ目は `Ok` に合わず、そのまま `fail Err("missing")` で返る。二つ目の最初の行は値を受け取れるので r を束縛する。r にあるのは `Err("missing")` という値だけで、二行目で返すのは `ret Err("missing")` になる。処理系が一つ目を機械的に二つ目に分けると、終了の仕方を変えてしまう。

取引の外で `fail Ok(3)` を受け取れば、どちらも `Ok` に合って `ret Ok(4)` まで進む。`?` が調べるのは値の有無とケースである。取引の中で起きた `fail Ok(3)` は照合より先に伝播し、どちらも加算に進まない。

## 6　構文解析での二つの分岐

[草案 05](05-control.md) の `Read[A] ≔ Parsed(A, Tokens) | Failed(Diagnostic)` を使う。`nextOp(c, ops)` は演算子があれば演算子と残りの入力を返し、なければ何も渡さず完了する。戻り型は `(Token, Tokens) or none` で `failed ⇔ false` を約束する。

```wheel
fn chain(
    c: Tokens,
    item: fn(Tokens): Read[Expr] failed ⇔ false,
    ops: Set[Kind]
): Read[Expr]
    failed ⇔ false
≔
    let Parsed(left, rest) ≔ item(c)?
    more(left, rest, item, ops)

fn more(
    left: Expr, c: Tokens,
    item: fn(Tokens): Read[Expr] failed ⇔ false,
    ops: Set[Kind]
): Read[Expr]
    failed ⇔ false
≔
    if let (op: Token, rest: Tokens) ≔ nextOp(c, ops) then
        let Parsed(right, tail) ≔ item(rest)?
        more(Binary(op, left, right), tail, item, ops)
    else Parsed(left, c)
```

- `1)` の場合、次の演算子がないので閉じ括弧を消費せず、式 1 と残りの入力を返す。
- `1+` の場合、すでに演算子があったので右の項が必要。位置 2 を持つ `Failed` を伝える。入力を巻き戻して成功扱いにはしない。

`let Parsed(…) ≔ item(c)?` の `Failed(d)` は直和型のケースで、`ret Failed(d)` として `chain` または `more` から返せる。第5章の `drive` の一段は匿名関数で `Step` を返す。この位置で同じ `?` を使って外側の `chain` へ飛ぶことはできない。`match` の枝で `Done(Failed(d))` と明示する。

## 7　検証範囲

不在とケース不一致を組み合わせた第2節の例は、既存の `tmp/batt`（表示バージョン 0.3.3）で `test` した。同じバイナリで `tests/lang` の `or_none.test.bt` と `let_propagate.test.bt` だけを一時パッケージに複製し、12 件がすべて通った。

以前の不在単独の比較には `tmp/batt`（表示バージョン 0.3.2）を使用した。`tests/lang` の `batt.toml` と上記の二つのテストファイルを一時ディレクトリへ複製し、`test` で 12 件の成功を確認した。追加の小さな例では `f() or 1` が通り、未処理の束縛、呼び出しの無視、フィールド型の `or none`、未処理の `let _` が拒否された。現在のソースからの再ビルドやリリース検査は行っていない。

[wheel の照合用モデル](check_errors.py) は `python3 -B check_errors.py` で実行する。値が渡される経路は引数を一つ取る関数、渡されない経路は引数を取らない関数に制御を渡す。これは Python で挙動を確かめる手段であり、wheel のランタイム表現を指定するものではない。型検査器や一般の契約証明器の検証も含めない。

| 例 | 確認した内容 |
| --- | --- |
| キャッシュ | 未検索、検索済みの空振り、検索済みの一致を、検索履歴と部分写像で区別 |
| 正数の検索 | 7,225 組。最初の空振りで二度目を実行しない 1,275 組を含む |
| `first` | 空列 1 件と非空 84 件。値の有無を誤ったとき、代替処理へ進む前に契約違反になる |
| 名前解決 | 162 件。内側に重複、外側に同名 1 件がある 8 件を含む |
| 構文解析 | 草案 05 で字句解析に成功した 37,449 入力。構文木 741 件と診断 36,708 件を二つの既存モデルに照合 |

### 束縛と伝播の照合

[check_early_return.py](check_early_return.py) を `python3 -B check_early_return.py` で実行する。

- 不在、`Ok(3)`、`Err("missing")` のそれぞれに `ret` と `fail` を組み合わせた。取引の外、取引の中、`tx` の終了を確認した後の 3 か所で、値全体を受ける場合と `Ok` を指定する場合の計 36 通りを照合した。右辺の評価回数、後続への到達、出口、確定した更新を確認した。
- 同じ 18 通りで、一つの `?` と二段の束縛を比べた。違いは `fail Err("missing")` を取引の外か `tx` の終了確認後に受け取る 2 通りに現れた。匿名関数、`tx` 本体、同じ取引内の補助関数のどこから返るかも照合した。
- `locate` では宣言位置を三つに限り、各位置に宣言がないか名前が x か y の場合を作った。検索名 2 通りと合わせた 54 入力で、宣言が一件のときだけその位置を読むことを確認した。異常終了で値の型が変わる場合は[詰め替えのモデル](check_propagation.py)も使った。

### 外部操作の短絡の照合

[check_short_circuit.py](check_short_circuit.py) を `python3 -B check_short_circuit.py` で実行する。

- `enabled` の公開宣言と実装のシグネチャを照合した。手元の設定が真、偽、不在の各場合に、外部の真、偽、不在を正常終了と異常終了で返し、確認の有無を変えた 36 通りで、取引の開始、既定値の使用、出口を確認した。別に、外部を読んで結果を捨てても同じ事後条件を満たす例と、wheel 関数の `defined` 違反で右辺に進まない例を確認した。
- a、b の出口をそれぞれ 6 通りとし、同じ取引と別々の取引で、すべての確認が届く場合と実行した取引の一つで届かない場合を作った。156 通りで、操作の順序、取引の区切り、出口を照合した。許可の欠落、取引の入れ子、別々の許可の合併、異なる実体を一組にする宣言も拒否した。
- batt の比較には `tmp/batt` 0.3.3 を使った。[制御構造](../../tests/lang/control_flow.test.bt)と[欠損](../../tests/lang/or_none.test.bt)の二つのファイルを `tests/lang/batt.toml` と一緒に一時ディレクトリに複製し、`test` で 14 件が成功した。wheel の検査は Python の有限モデルであり、実際の外部操作や処理系の検査は含まない。

### 比較できない要素の照合

[check_selection.py](check_selection.py) は `python3 -B check_selection.py` で実行する。列の長さと写像のキー数を 0〜3 とし、既に得られた値を束縛名と添字、または純粋な関数の束縛名と引数で表した。

- `first` では不在か列中のどれかを返す 10 通り、`get` では存在する各キーと欠けたキー 1 個への応答 30 通りを検査した。`tabulate` では各欄に、二つの関数のどちらかをいずれかのキーで呼んだ結果を置く 235 通りを検査した。
- 各項に 0 か 1 を独立に割り当て、すべての割り当てで指定の出力と一致するかを調べた。この範囲では同じ項を返すことによる証明と一致した。これは項の間に追加の制約がない場合の照合である。
- [第4章のモデル](check_interfaces.py)の `Actor` を拡張し、等値比較を試みると検査が失敗するようにしても、三つの操作を実行できた。別のプレイヤーを捕捉した二つの値では、描画結果が同じでも更新結果が違う例を確認した。描画や更新は取り出した後の利用例で、事後条件の検査には使っていない。

このモデルは任意の二つの関数の等しさを判定しない。停止や値を得られる条件は[第3章](03-higher-order.md)で別に扱う。

[草案 07　独立した検査と診断の収集](07-diagnostics.md) では、同じ重複宣言が複数の参照に影響する例を使い、検査を続ける範囲と診断の順序を扱う。
