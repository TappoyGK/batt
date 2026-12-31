# wheel 言語仕様 03　ファイルと宣言

[設計と実装の計画](../roadmap.md)　[01　ソースと字句](01-lexical.md)　[02　式と末尾式](02-expressions.md)　[ファイルの照合](../check_declarations.py)

第3段階の仕様案。拡張子と一つのファイルのトークン列から、依存先、宣言、シグネチャ、契約、本体を区別する。[名前の解決と実装の照合](04-names.md)や契約の成立は別に検査する。

[第14章の決定](../14-modules.md)に従い、作者が公開ヘッダーを書き、実装にもシグネチャを書く。公開仕様の読解に実装ファイルを必要としない。今回の案で定めるのは、契約がどの関数に属するかを読み分ける括弧と改行、各ファイルに置ける宣言の範囲である。

## 1　契約が属する場所

`table.spec.wh` の公開宣言

```wheel
fn tabulate[A, B](
    s: Set[A],
    f: fn(x: s): B
        failed ⇔ false
): (s → B)
    failed ⇔ false
    post ∀x ∈ s. result[x] = f(x)
```

`table.wh` の実装

```wheel
impl fn tabulate[A, B](
    s: Set[A],
    f: fn(x: s): B
        failed ⇔ false
): (s → B) {
    { x ↦ f(x) | x ∈ s }
}
```

| 読む位置 | 対象 | 実装側の規則 |
| --- | --- | --- |
| 引数リストの内側の `failed ⇔ false` | 受け取る f が負う条件 | f の型に含む。省略しても同じ型。`may fail` に変えるとシグネチャが変わる |
| 引数リストを閉じ、戻り型を書いた後の `failed ⇔ false` | `tabulate` 自身の保証 | ヘッダーだけに置く。同じ内容でも `impl fn` に置けば拒否 |
| `post ∀x …` | 返す写像の各要素についての保証 | ヘッダーだけに置く。提供側で本体が満たすかを検査する |

引数の閉じ括弧までで f の契約が終わる。インデントを変えても所属先は変わらない。公開契約だけを直す場合はヘッダーを変更する。引数の関数型を変える場合は実装側も変更し、片側の直し忘れを照合で検出する。

**関数を直接返す場合は、返す関数型を括弧で囲む。** 例えば次の宣言で、内側の `failed` は返された関数、`defined` と `post` は `make` に属する。`make` が関数を返した場合、その関数を 1 に適用すると 2 を得る。

```wheel
fn make(ready: Bool): (fn(x: ℕ): ℕ failed ⇔ false) or none
    defined ⇔ ready
    post result(1)↓
    post result(1) = 2
```

`fn make(): fn(x: ℕ): ℕ` の形は許さない。括弧一組が増えるが、関数を返す処理と、返された関数を呼ぶ処理のどちらに `or none`、作用、契約を付けたかをその場で判別できる。

## 2　拡張子と先頭の宣言

複合拡張子を先に判定する。各行の「以降」にある宣言は同じファイル内に順に並べられる。表にない組み合わせは拒否する。

| 拡張子 | `on` | `use` の直後に一度だけ置ける指定 | 以降に置ける宣言 |
| --- | --- | --- | --- |
| `.spec.wh` | 任意 | なし | データ宣言、公開 `fn`、公開 `proof`。本体なし |
| `.wh` | 任意 | なし | 非公開のデータ宣言、非公開 `fn`・`proof`、公開宣言に対応する `impl fn`・`impl proof`。関数と証明は本体必須 |
| `.entry.wh` | 必須 | `impl[…]` | 入口の `impl fn`。本体必須 |
| `.platform.wh` | 不可 | `entry[…]` | `entry fn`。本体なし |
| `.effect.wh` | 不可 | なし | データ宣言、`effect`、操作の `fn`。本体なし |
| `.tx.wh` | 不可 | なし | データ宣言、状態とメソッドをまとめた `tx`。本体なし |

```ebnf
file       = [ "on" name NL ] { import NL } [ shared NL ] { declaration NL } EOF .
import     = "use" name [ "as" name ] .
shared     = "entry" generics | "impl" "[" actual { "," actual } "]" .
actual     = annotation | concreteLimit .
```

- `on` は置くなら先頭の一つだけ。`use` はその後にまとめる。別名と `on` はファイル単位で有効で、ヘッダーや隣の実装から引き継がない。`use combat.damage` のような分割先の指定はできない。
- 通常の `use combat` が参照するのは `combat.spec.wh`。`combat.wh` が単一ファイルでも同名ディレクトリでも変わらない。分割時は[直下の通常の `.wh`](../14-modules.md#モジュールの実装を分割する)をそれぞれ独立に読む。`.platform.wh` の `use` は[外界の操作を宣言する `.effect.wh`](../16-effects.md) と [取引を宣言する `.tx.wh`](09-effects.md) も選べる。
- 通常の実装を検査する単位は同名の `.spec.wh` と、それに対応する一つのファイルまたはディレクトリである。非公開宣言しかない場合もヘッダーが要る。入力に `m.wh` と `m.wh/a.wh` の両方を含めることはできない。利用側から `use m` を解決するときは、実装の有無や配置を調べない。
- `.entry.wh` の `impl fn` の照合先は `on` で選んだプラットフォームの `entry fn`。`main.entry.wh` から `main.spec.wh` を要求したり、`main.wh` を入口と推定したりしない。今回の案では入口ファイルを入口の実装に限る。入口の一覧をそのまま追える一方、補助関数を切り出すときには通常のモジュールが必要になる。
- 複数の入口に共通する型と作用は[プラットフォームの `entry[…]`](../examples/game/arcade.platform.wh)で束縛し、[アプリの `impl[…]`](../examples/game/main.entry.wh)で具体化する。各入口の関数には個別の型パラメータを書けない。ファイル内の指定の順序と重複は構文で、入口を分割したアプリ全体での指定の過不足と対応は[入口の照合](../16-effects.md#複数の入口で同じ型を使う)で検査する。

## 3　宣言と本体の境界

以下で `name` は識別子。`path`、`expr`、`body`、`binding`、`pattern` は[式の文法](02-expressions.md)による。`NL` には同じ改行の規則を適用する。ファイル末尾に改行がなくても、最終行に字句があれば `NL` はある。

```ebnf
generics   = "[" generic { "," generic } "]" .
generic    = name [ ":" "Eq" ] .
function   = "fn" (name | "(" ("+" | "−") ")") [ generics ] parameters returns .
proof      = "proof" name [ generics ] "(" [ named { "," named } ] ")" .
entry      = "entry" "fn" name parameters returns .
entryImpl  = "impl" "fn" name parameters returns .
operation  = "fn" name "!" name parameters returns .
parameters = "(" [ names | resources ";" [ names ] ] ")" .
resources  = resource { "," resource } .
resource   = name ":" (path | active) .
names      = named { "," named } .
named      = name ":" annotation .
returns    = ":" resultType [ "or" "none" ] [ [ NL ] limit ] .
fnBody     = "≔" body | "{" body "}" .
```

`(+)` と `(−)` はそれぞれ三つのトークンからなる。`fn (+)(a: T, b: T): T` と書く。演算子は[モジュールの関数](../11-operators.md)に限り、入口、操作、証明には使えない。操作名の `!` の左はエフェクト型、右は操作名である。`;` があれば左は通常のエフェクト、取引実体、開始中の取引の仮引数、右は値の仮引数。なければすべて値の仮引数である。

| 宣言 | 先頭 | 外側の契約 | 終わり |
| --- | --- | --- | --- |
| 公開関数、入口、操作 | `function`、`entry`、`operation` | 任意 | 最終節またはシグネチャの末尾 |
| 公開証明 | `proof` | `pre` と `post` だけ。`post` 必須 | 最終節の末尾 |
| 公開関数の実装、入口の実装 | `impl` と `function`、または `entryImpl` | 不可 | `fnBody` |
| 公開証明の実装 | `impl` と `proof` | 不可 | `steps` |
| 非公開関数 | `function` | 任意 | `fnBody` |
| 非公開証明 | `proof` | 公開証明と同じ | `steps` |

1. 外側の契約節は一節ずつ改行して始める。`!{…}` や `!E` はシグネチャの一部で、戻り型の行にも次の行にも置ける。
2. 外側の契約がなければ本体はシグネチャと同じ行か次の行で始める。契約があれば最後の節の次の行で始める。`post result = Point { x ≔ 0 }` の波括弧はレコードを作る式に属し、本体の開始にならない。
3. `≔` の後は `body` の最後の式が終わるところまで、波括弧なら対応する `}` までが本体。どちらも出口の規則は同じ。`impl fn` に外側の契約を置けないことは、照合先のヘッダーを開く前に分かる。

### 局所関数

```ebnf
localFn = "fn" name parameters returns ( [ NL ] fnBody | NL clause { NL clause } NL fnBody ) .
```

関数の実装中で、[本体](02-expressions.md#4本体と出口)の `let` と同じ位置に置ける。入口、局所関数自身、枝、匿名関数、取引の本体も含む。契約節と証明の手順の中では、枝や匿名関数を挟んでも宣言できない。関数型の `fn` と匿名関数の式にはこの制限を適用しない。

```wheel
fn positionAfter(xs: Seq[ℕ]): ℕ {
    fn walk(i: ℕ): ℕ
        post i ≤ result
    {
        if i ∈ indices(xs) then walk(i + 1) else i
    }
    walk(0)
}
```

`walk` は外側の xs を使い、進む位置 i を引数で受け取る。局所関数は自分の戻り型、作用上限と契約を持つ。`pre`、`post` などの節には非公開関数と同じ規則を使う。`result` は局所関数の結果を指す。独自の型パラメータ、演算子名、`impl`、局所の `proof` は許さない。

宣言だけでは本体を評価しない。[名前の範囲](04-names.md#3式の中の名前)に従って直接呼び出す。呼び出しごとに[独立した出口](07-evaluation.md#何が出口を決めるか)を持つ。外側のエフェクト実体、開始前の取引実体、借りた取引は捕捉できない。必要な実体を引数で受け取り、[作用の許可](09-effects.md)を検査する。

## 4　型注釈、作用、契約節

```ebnf
annotation   = resultType | functionType .
resultType   = atomType [ ("→" | "⇀") atomType ] .
atomType     = "ℕ" | "ℤ" | "ℚ" | subset | grid
             | path [ "[" annotation { "," annotation } "]" | "(" expr { "," expr } ")" ]
             | "(" annotation { "," annotation } ")" .
functionType = "fn" "(" [ inputs [ ";" [ inputs ] ] ] ")" returns
               [ [ NL ] clause { NL clause } ] .
inputs       = input { "," input } .
input        = [ name ":" ] (annotation | active) .
subset       = "{" name "∈" annotation "|" expr "}" .
grid         = (step | [ "−" ] (integer | decimal) | "(" signed "÷" signed ")") "×" "ℤ" .
signed       = [ "−" ] integer .
```

- `fn(T): U` のように関数型の仮引数名を省ける。関数の宣言では名前が要る。関数型の最初の契約節は `fn(T): U failed ⇔ false` のように同じ行にも書ける。続く節は一節ずつ改行する。外側の `,`、`;`、閉じ括弧、項目の境界、局所束縛の `≔` で関数型が終わる。
- `hits → Damage`、`Set[dom(m)]`、`indices(xs)` のように型の位置から値を参照できる。ある名前が型か、所属先の集合か、どの宣言の引数かは名前解決と型検査で決める。`A → B ⇀ C` は拒否する。`A → (B ⇀ C)` のように括る。
- `step`、`integer`、`decimal` は[数の字句](01-lexical.md)。`2⁻⁷ × ℤ`、`0.0078125 × ℤ`、`(1 ÷ 128) × ℤ` の刻みの値は等しい。分母が 0 でないことや刻みが正であることは[数の規則](../11-operators.md)で検査する。

```ebnf
limit         = "!" name | concreteLimit .
concreteLimit = "!" "{" [ permission { "," permission } ] "}" .
permission    = "fresh" path | access | "tx" "(" access { "," access } ")" .
access        = name "!" name .
clause        = "may" "fail" | ("pre" | "post") expr | ("defined" | "failed") "⇔" expr
              | "trace" "result" "=" traceExpr .
```

- `may fail` は同じ行に書く二語で一節とする。各契約で一度だけ書ける。同じ契約に `failed ⇔ P` と併記すれば順序を問わず拒否する。`post failed ⇔ P` は `post` 節なので併記できる。[異常終了の契約](08-contracts.md#異常終了の契約)に従う。
- `!E` は作用変数。`!{}` と上限の省略は空の上限を表す。`!{s!debit, s!accept}` は借りた取引の操作、`!{tx(db!debit, db!accept)}` はその組で取引を始める許可である。一組に同じ実体の操作を一つ以上書く。[作用と取引の制限](09-effects.md)に従う。
- `traceExpr` は `[]`、一件の呼び出し `[f!(x)]`、添字を取る `[f!(xs[i]) | i ∈ indices(xs)]` とそれらの `++` による連結に限る。純粋な呼び出しには `f(x)` の形を使える。`trace` は関数ごとに高々一つ。f がその関数の仮引数か、順序と応答が実装で保証されるかは[第3章](../03-higher-order.md#呼び出しの順序と回数を契約にする)で扱う。

## 5　データと外界の宣言

```ebnf
data       = "entity" name
           | "record" name [ generics ] [ NL ] "{" member { (NL | ",") member } "}"
           | "type" name [ generics ] "≔" (subset | grid | variant { "|" variant }) .
member     = named | name "≔" expr .
variant    = caseName [ "(" annotation { "," annotation } ")" ] .
effect     = "effect" name [ [ NL ] "{" named { (NL | ",") named } "}" ] .
transaction = "tx" name [ NL ] "{" { named NL } method { NL method } "}" .
method     = "fn" name "(" [ names ] ")" ":" resultType [ "or" "none" ] { NL clause } .
active     = "tx" path .
```

直和型の各 `caseName` は[パターンのケース名](02-expressions.md#パターンのケース名と変数)と同じく大文字で始める。`type Amount ≔ Yen(ℕ)` は一つのケースを持つ直和型。`type Entry ≔ Recorded` の `Recorded` は中身を持たないケース名である。`type Door ≔ open | Closed` は宣言位置の `open` で拒否する。この制約は型名やモジュール名には及ばない。

レコードでは `hp: ℕ` の値は構築時に与え、`over ≔ hp = 0` の値は hp から計算する。エフェクトに置く項目は契約で使う状態の宣言に限る。`tx` の状態項目にも同じ制約を課す。メソッドは一つ以上必要で、状態項目の後に並べる。同名のメソッドと追加の実体引数を拒否する。`active` は関数または関数型の `;` より左で取引を借りる型に限る。`clause` は関数と同じ契約節である。

`type U ≔ K` の `K` は引数のないケースを一つ宣言する。既存の型への別名としては解釈しない。部分型の基底をたどるだけで同じ定義に戻る宣言は拒否する。例えば `type U ≔ { x ∈ U | true }` では基底が決まらない。ケースの引数やレコードの項目に自分自身を含む再帰はこの循環に当たらない。

この検査では基底に書いた型引数、組の各位置、写像や関数の入出力の型もたどる。`type U ≔ { x ∈ Seq[U] | true }` や `type U[T] ≔ { x ∈ U[T] | true }` も拒否する。条件式の参照は基底の展開に含めない。`type Id[T] ≔ { x ∈ T | true }` を `Id[Id[ℕ]]` と使っても、`Id` の定義自身は `Id` を参照しないのでこの循環はない。

## 6　証明の手順

```ebnf
steps      = "{" ( "auto" | instruction { NL instruction } ) "}" .
instruction = "let" binding "≔" expr | takeStep | action .
takeStep   = "take" name ("∈" | "⊆") expr separator expr .
action     = "assert" expr | "show" name "≔" expr | proofCall
           | "if" expr "then" action "else" action
           | "match" expr "{" branch { NL branch } "}" .
branch     = pattern "↦" action .
proofCall  = path "(" [ expr { "," expr } ] ")" .
```

証明の本体には、自動証明を指定する `auto` か、一つ以上の手順を書く。次の公開宣言を `bounds.spec.wh` に置く。

```wheel
proof positive(n: ℕ)
    pre n ≠ 0
    post n ≥ 1
```

提供側の `bounds.wh` では、型と前提から処理系が結論を示せるので `auto` を指定する。

```wheel
impl proof positive(n: ℕ) { auto }
```

公開証明に対応する `impl proof` は[実装全体で一つ必要](04-names.md#提供側が照合するもの)。非公開の `proof` でも `post` の次の行に `{ auto }` を書ける。どちらも[すべての結論を静的に検査する](08-contracts.md#3証明を提供する)。

`auto` は証明の本体全体を指定する。手順との併記、`if` や `match` の枝だけでの使用、通常の関数本体での使用は拒否する。書きかけの本体と区別するため、`{}` やコメントしかない本体は構文エラーとする。

`take` は `let` と同じく後続の手順に名前を導入する。範囲の後の点は[量化式の区切り](02-expressions.md)と同じ。`show` は `assert` と同じ位置に置ける。いずれも証明専用で、関数本体、式、公開宣言には置けない。[存在の証明](08-contracts.md#存在の証明)に例と検査手順を示す。

`assert` はその位置に至る根拠を使って静的に示す。`proofCall` は別の証明を適用する。どちらも実行時に値を渡さない。手順に末尾式はなく、各経路で証明の結論を検査する。[契約から入力を生成する検査](10-tests.md)のために宣言や手順を追加する必要はない。

## 7　照合範囲

`python3 -B wheel/design/check_declarations.py` は各ファイルの先頭から `EOF` までを読み、[ゲーム](../examples/game/arcade.platform.wh)の入口全体の型と作用、[コンパイラ](../examples/compiler/compiler.spec.wh)の計算で決まる項目、[振込](../examples/transfer/fees.spec.wh)の契約などを構文木で照合する。宣言の開始列、字下げ幅、本文の行数を使って切り出さない。

引数に `wheel/design/examples/game/arcade.platform.wh` などを一つ渡すと、そのファイルだけを読み、宣言の行、種類、名前、シグネチャ、契約、本体の有無を表示する。別名の解決、対応する実装の過不足、型や作用の一致、契約の証明はこの構文検査の対象に含まない。
