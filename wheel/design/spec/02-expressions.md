# wheel 言語仕様 02　式と末尾式

[設計と実装の計画](../roadmap.md)　[01　ソースと字句](01-lexical.md)　[構文木の照合](../check_expressions.py)

第3段階の仕様案。[字句規則](01-lexical.md)で得たトークン列から、宣言や型を検索せずに式の木と本体の出口を一意に決める。以下の `NL` は空行とコメントだけの行を取り除いた後の改行を表す。

`∧`、`∨`、`or` の順と結合の向き、[末尾式](../05-control.md#終了できる反復)、[`?` の位置](../06-errors.md#左辺に合わなければそこで返す)は設計草案を引き継ぐ。今回の案では、ほかの演算との位置関係、添字付き演算が取る範囲、改行と出口の境界を定める。型、作用、停止や値の有無に基づく受理条件は、木が決まった後に調べる。

## 1　どこまでが一つの式か

```wheel
let x: ℤ ≔ a
−b
```

`x` に `a` を束縛し、末尾式 `−b` の結果を渡す。引き算を続ける場合は次のように書く。

```wheel
let x: ℤ ≔ a −
    b
x
```

どちらでも、字下げの増減で読み方は変わらない。次の規則だけで `NL` を越える。

1. 開き括弧 `( [ {`、区切り `, ; |`、`≔`、`↦`、量化の区切りの点、前置・二項演算子、`then`、`else`、`by` の直後は続く。添字付き演算では添字宣言を閉じる `)` の直後も続く。
2. 閉じ括弧 `) ] }`、`, ; |`、`then`、`else`、`by` および**二項にしか使わない演算子**の直前も続く。例えば、条件を一行ずつ書くとき、行頭の `∧` は前の行とつながる。
3. ほかの `NL` は残す。`(`、`[`、`−` は次の式を始められるので、前の行の呼び出し、添字、減算にはしない。丸括弧内でも規則は同じ。`ret`、`fail` と渡すもの、呼び出しと後述の `fail {`、右辺と `?` は同じ行でつなぐ。

`let x: T ≔ f` の次の行が `(a, b)` なら組が末尾式になる。`f(` の直後で改行すれば複数行の引数を書ける。式を一つ要求する位置に `f` と `(a, b)` が改行で並べば、後者の置き場所がなく拒否する。

## 2　演算子

上ほど強い。同じ行は同じ強さである。左・右は同じ強さが並んだときに先にまとめる側、単独は同じ強さを二度続けるには括弧が必要なことを表す。番号は照合用で、利用者は変更できない。

| 強さ | 演算 | 結合 |
| ---: | --- | --- |
| 120 | 選択、添字、呼び出し、`with`、`↓` | 左 |
| 110 | 前置の `−`、`∑` `∏` `⋃` `⋂` | 右 |
| 100 | `× ÷` | 左 |
| 90 | `+ − ++` | 左 |
| 80 | `∩` | 左 |
| 70 | `∪ ∖ △` | 左 |
| 60 | `= ≠ < ≤ > ≥ ∈ ∉ ⊆` | 単独 |
| 55 | 前置の `¬` | 右 |
| 50 | `∧` | 左 |
| 40 | `∨` | 左 |
| 30 | `⇒` | 右 |
| 20 | `⇔` | 単独 |
| 10 | `or` | 右 |

- `−a × b` は `(−a) × b`。`¬x ∈ s ∧ p` は `(¬(x ∈ s)) ∧ p`。否定した値を比較に使うなら `(¬p) = q` と書く。`0 ≤ i < n` は拒否し、`0 ≤ i ∧ i < n` と書く。
- `a ∪ b ∩ c` は `a ∪ (b ∩ c)`。`a ∖ b ∪ c` は `(a ∖ b) ∪ c`。`x ∈ a ∪ b` は `x ∈ (a ∪ b)`。
- `a or b or c` は `a or (b or c)`。実行は a から始まり、[不在のときだけ右辺へ進む](../06-errors.md#不在のときだけ外部操作を行う)。木の結合の向きから、評価順や、処理系が並べ替えてよいかどうかを決めない。
- `=` は比較。定義の `≔`、対応の `↦`、写像の型の `→` と `⇀` は二項演算子に含めない。演算を[オーバーロード](../11-operators.md)しても木は変わらない。

### 添字付き演算と量化

```ebnf
aggregate = ("∑" | "∏" | "⋃" | "⋂") "(" name "∈" expr [ "|" expr ] ")" unary .
quantified = ("∀" | "∃") name { "," name } ("∈" | "⊆") expr separator expr .
```

`unary` は強さ 110 以上の一式。`∑(i ∈ s) x[i] + 1` は合計に一度だけ 1 を足す。項ごとに足す場合は `∑(i ∈ s) (x[i] + 1)` と書く。積を項にする場合も `∑(i ∈ s) (x[i] × y[i])` と括る。これで [振込の手数料](../examples/transfer/fees.spec.wh)を口座数だけ足す読み方を排除できる。

量化の `separator` は選択と区別された点。点の右には一つの完全な式を取る。`∀x ∈ s. p(x) ⇒ q(x)` では含意全体が量化の内側に入る。量化した命題を含意の左辺にするには `(∀x ∈ s. p(x)) ⇒ q` と書く。`∀x, y ∈ s.` は x と y を共通の範囲からそれぞれ取る。

## 3　式の形

文法表の `[ … ]` は省略可、`{ … }` は 0 回以上の繰り返し。引用符で囲んだ括弧はソースの文字。`name` は識別子である。`type` は型を書く位置を示す。`select` は選択の点である。`integer`、`decimal`、`step`、`text` はそれぞれ整数、小数、刻み定数、文字列を表す。

```ebnf
expr       = conditional | lambda | quantified | operation .
conditional = "if" (expr | "let" binding "≔" expr) "then" body "else" body .
lambda     = parameters "↦" body .
parameters = name | "(" name "," name { "," name } ")" .
operation  = postfix | prefix operation | operation binary operation .
postfix    = atom { select name | "[" expr "]" | call | "with" fields | "↓" } .
call       = ("(" [ args ] ")" | "!" [ name ] "(" [ args [ ";" [ args ] ] ] ")")
             [ failure ] [ "by" expr ] .
args       = expr { "," expr } .
atom       = name | integer | decimal | step | text | "true" | "false" | "∅"
           | "ℕ" | "ℤ" | "ℚ" | "result" | "before" | "after" | "failed" | "defined"
           | "created" "(" expr ")" | "fresh" path
           | "(" expr { "," expr } ")" | collection | path fields
           | "match" expr "{" arm { NL arm } "}" | "tx" name "as" name "{" body "}" .
path       = name { select name } .
arm        = pattern "↦" body .
failure    = "fail" "{" conversion { NL conversion } "}" .
conversion = (pattern | "none") "↦" (expr | "none") .
```

- `operation` の分割は第2節の表に従う。`prefix` は単項の `−`、`¬` または添字宣言までを含む添字付き演算の先頭部分。前置の右辺はその演算以上の強さを取る。`binary` は表の二項演算子。`if`、匿名関数、量化で始まる式を二項演算の一方に置くなら括弧で囲む。`else` は対応する最も内側の `if` に属し、省略できない。
- `(x)` は囲んだ式、`(x, y)` は組。`f(a)[i].hp` は呼び出し、添字、選択の順である。`f!(s; t)` は作用を伴う関数、`s!accept(t)` はメソッドの呼び出し。`;` の左がエフェクト実体、右が値である。`;` がなければ実引数はすべて値として読む。`by` は直前の呼び出しに付ける証明で、右は一式を取る。
- `match` の対象に続く `{` は、先頭の項目が `name ≔` なら直前のパスとレコードを作り、`pattern ↦` なら枝を始める。`match x { A ↦ a … }` の判定に x の型を使わない。枝の区切りは `NL`。
- `f() fail { Err(e) ↦ Rejected(e) }` は f の失敗を詰め替え、呼び出し元からも異常終了する。詰め替えの右辺から `ret`、`fail`、`?`、別の詰め替えでこの出口を抜けることはできない。`if` や `match` の中でも同じで、`E ↦ if p then ret Ok else Bad` は拒否する。匿名関数と `tx` の内側にはそれぞれ独自の出口がある。後ろの `or` より先に働く。[失敗時に許される値と作用](../18-transactions.md)を別に検査する。例えば `let _: T ≔ f()` の次の行に `fail { k ↦ v }` と書けば、写像を渡して異常終了する。改行がないときの `fail` は詰め替えで、`let` の後に本体の出口がまだ必要である。

### 列、集合、写像、レコード

```ebnf
collection = "[" [ expr ( { "," expr } | "|" expr ) ] "]"
           | "{" element ( { "," element } | "|" expr ) "}" .
element    = expr [ "↦" expr ] .
fields     = "{" field { ("," | NL) field } "}" .
field      = name [ "[" expr "]" ] "≔" expr .
```

`[]` は空列、`∅` は空集合。`{ … }` の要素の一番外の `↦` は写像の対応を作る。要素がすべて対応なら写像、一つもなければ集合で、混在は拒否する。匿名関数を集合の一要素にするときは `{ (x ↦ x) }` と書く。`|` はその括弧の内側の要素と条件を分ける。`{ x ∈ s | p(x) }` は絞り込み、`{ f(x) | x ∈ s }` は各 x から作った値の集合である。`with` の項目 `hp[p ∈ hits] ≔ e` では p を束縛し、`hp[p] ≔ e` では既存の p を参照する。添字での更新は `with` に限る。

`|` のどちら側が名前を導入するかは次の順に決める。名前の解決に失敗しても別の読み方に切り替えない。

1. 波括弧で左側全体が `名前 ∈ 範囲` なら絞り込み。`{ x ∈ a | x ∈ b }` は `a` と `b` の共通部分になる。
2. それ以外の波括弧と、すべての角括弧では、右側の `名前 ∈ 範囲` が束縛になる。後続の `∧` で結んだ条件は新しい名前を導入しない。`[i ∈ good | i ∈ indices(xs)]` は各位置が `good` に含まれるかを並べた真偽値の列になる。

## 4　本体と出口

```ebnf
body       = { ( "let" binding "≔" expr [ "?" ] | localFn ) NL } exit .
exit       = [ "ret" | "fail" ] (expr | "none") .
binding    = typed | "(" typed "," typed { "," typed } ")" | case .
typed      = (name | "_") ":" type .
case       = [ path select ] caseName [ "(" pattern { "," pattern } ")" ] .
pattern    = "_" | patternVar | case | "(" pattern "," pattern { "," pattern } ")" .
```

- 関数の `≔` の右側または本体の波括弧内、匿名関数、`tx`、`then`、`else`、`match` の各枝には、それぞれ一つの `body` を置く。`let` と[局所関数の宣言 `localFn`](03-declarations.md#局所関数)だけでは出口が足りない。局所関数は関数の実装の中に限り、契約や証明の中では枝の内側でも宣言できない。値を捨てるには `let _: T ≔ e` を使う。
- `assert` を置けるのは[証明の手順](03-declarations.md#6証明の手順)だけである。
- `?` は直前の `let` の右辺全体を対象にする。`let x: T ≔ f() or g()?` なら `f() or g()` の結果と照合する。`f(g()?)`、`let x: T ≔ f()? or g()`、`if let x: T ≔ f()? then …` は拒否する。
- キーワードのない出口が末尾式である。`none` は値を渡さずに終了する指定で、引数や比較の対象にはならない。`ret` と `fail` はそれぞれ正常・異常を明示する。`ret`、`fail`、`?` で枝から抜ける先は、最も内側の関数、匿名関数、`tx` である。
- [評価と出口](07-evaluation.md)の規則により、末尾の `f()` は f の出口をそのまま渡す。`let x: T ≔ f()` の後の末尾式 `x` は、[取引外で値を受け取った](../02-functions.md#戻り値をいったん変数で受ける場合)後に正常にその値を渡す。処理系が両者を無条件に同じ木へ変換してはならない。

### パターンのケース名と変数

**パターンでは大文字で始まる名前でケースを照合し、小文字で始まる単独の名前で新しい変数を束縛する。** 枝の先頭、組の各位置、ケースの中身で同じ規則を再帰的に使う。入れ子の深さ、見える宣言、枝の右辺によって読み方を変えない。

```wheel
type Door ≔ Open | Closed | Locked(ℕ)

fn canEnter(x: (Door, ℕ)): Bool
    failed ⇔ false
{
    match x {
        (Open, _)      ↦ true
        (Closed, _)    ↦ false
        (Locked(k), n) ↦ k = n
    }
}
```

- `caseName` は先頭が `A`〜`Z` の[識別子](01-lexical.md#3名前と予約語)。括弧がなければ引数は 0 個。`building.Open` では末尾の `Open` にこの規則を適用する。[ケースの宣言](03-declarations.md#5データと外界の宣言)が見つからなくても変数にはしない。
- `patternVar` は先頭が `a`〜`z` の無修飾の識別子。その位置のどの値にも一致し、値を束縛する。`_` もどの値にも一致し、名前を導入しない。[使わない変数は拒否する](04-names.md#パターンの名前解決と使用)。
- `match`、失敗の詰め替え、`let` と `if let` のケース分解、証明の中でも同じ規則を使う。失敗の詰め替えの `none` は不在専用の枝である。`binding` の最上位で変数を受けるときは引き続き `let x: T ≔ e` のように型を書く。

上の例では `canEnter((Open, 3))` は真、`canEnter((Closed, 3))` は偽。`Locked(2)` なら二つ目の値が 2 のときだけ真になる。次の表は `match x` の枝をそれぞれ単独で置いた場合の判定である。

| 枝 | 判定と理由 |
| --- | --- |
| `(Open, _) ↦ true` | 拒否。`Closed` と `Locked(_)` を扱っていない |
| `(Opne, _) ↦ true` | 拒否。`Opne` というケースが見つからない |
| `(Locked, _) ↦ true` | 拒否。`Locked` には中身のパターンが一つ必要 |
| `(_, Open) ↦ true` | 拒否。二つ目の型は `ℕ` で、`Open` は `Door` のケース |
| `(open, _) ↦ true` | 拒否。変数 `open` を使っていない |
| `(door, _) ↦ door = Open` | 受理。全ケースを受け取り、束縛した値を比較する |
| `pair ↦ pair = (Open, 3)` | 受理。最上位の変数に組全体を束縛する |
| `(_, _) ↦ true` | 受理。どの組にも一致し、両方の値を捨てる |

`type Event ≔ Changed(Door)` を加えると、`Changed(Open)` は開いた場合だけに一致する。`Changed(door)` はすべての `Changed` に一致し、引数を変数 `door` に束縛する。

## 5　適合例

右列は先頭に演算を置いた構文木である。`call` は呼び出し、`index` は添字、`in` は添字宣言、`body` と `tail` は本体と末尾式を示す。ソースの新しいキーワードは追加しない。

| 入力 | 構文木 |
| --- | --- |
| `a − b − c × d` | `(− (− a b) (× c d))` |
| `a ∪ b ∩ c` | `(∪ a (∩ b c))` |
| `¬x ∈ s ∧ p ∨ q` | `(∨ (∧ (¬ (∈ x s)) p) q)` |
| `a ⇒ b ⇒ c` | `(⇒ a (⇒ b c))` |
| `a or b or c` | `(or a (or b c))` |
| `f(x)[i].hp` | `(. (index (call f x) i) hp)` |
| `∑(i ∈ s) x[i] + 1` | `(+ (∑ (in i s) (index x i)) 1)` |
| `∑(i ∈ s) (x[i] + 1)` | `(∑ (in i s) (+ (index x i) 1))` |
| `∀x ∈ r.items. x.ok ⇒ p(x)` | `(∀ (∈ x (. r items)) (⇒ (. x ok) (call p x)))` |
| `if p then f() else g()` | `(if p (body (tail (call f))) (body (tail (call g))))` |

[照合用モデル](../check_expressions.py)は `python3 -B wheel/design/check_expressions.py` で実行する。`--expr 'a + b × c'` または `--body 'tx db as s { f!(s;) }'` を付けると、その入力の木を表示する。照合するのは式、本体と出口の読み方である。型注釈は [03　ファイルと宣言](03-declarations.md)の文法で読む。ファイル全体からの照合には [宣言の検査](../check_declarations.py)を使う。型の一致、契約の成立や実行結果の検査は含まない。
