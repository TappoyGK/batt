# wheel の設計草案 05　制御構造と入力の読み取り

[草案 03 の高階関数](03-higher-order.md) と [草案 04 の逐次更新](04-interfaces.md) に、途中で読み終える処理を加える。題材の文法は制御構造を試すためのもので、wheel の演算子や字句規則を決めるものではない。

## 1　利用側が書く式

四則演算のうち、ここでは二項の加減算と乗算を扱う。加減算は左結合、乗算は加減算に優先する。

```wheel
fn expr(c: Tokens): Read[Expr]
    failed ⇔ false
≔ chain(c, term, {Plus, Minus})

fn term(c: Tokens): Read[Expr]
    failed ⇔ false
≔ chain(c, atom, {Star})
```

`chain` は項を一つ読み、指定された演算子が続く間だけ右の項を読む。左から木を組み立てる。どの項を読むかとどの演算子を許すかを引数にする。

| 入力 | 先頭から式を一つ読む | 呼び出し側に残るもの |
| --- | --- | --- |
| `x12+34` | `Add(Name("x12"), Num("34"))` | 入力末尾 |
| `8-3-1` | `Sub(Sub(8, 3), 1)` | 入力末尾 |
| `1+2*3` | `Add(1, Mul(2, 3))` | 入力末尾 |
| `1+2)` | `Add(1, 2)` | 閉じ括弧から先 |
| `1+` | 右辺が必要というエラー | 位置 2 で失敗 |
| `1+*2` | 右辺が必要というエラー | 位置 2 の `*` で失敗 |

表中の数値は一部 `Num` を略記した。位置は 0 始まり。要点は、**「ここまで読めた」という成功には、続きの入力も含まれる**こと。閉じ括弧を処理する責任は、開き括弧を読んだ側にある。

## 2　言語が定める制御と、プログラムが定義する反復

[第2章の引数の規則](02-functions.md#戻り値をいったん変数で受ける場合)を使う。以下で宣言を省いた `pos`、`advance`、`head` など、ほかの関数や構成子に結果を直接渡す補助関数は純粋で、値を返す型と `failed ⇔ false` を宣言しているとする。

言語の核には式、局所束縛、選択した枝だけを評価する `if` と `match`、関数呼び出し、相互再帰を置く。直和型の `match` は全ケースを扱う。集合の内包表記と再帰は言語の機能である。表の `tabulate`、`traverse`、`fold`、`mapAccum`、`span`、`drive` は例のプログラムで定義する通常の関数である。外部の定義を使う場合は[第14章](14-modules.md)の規則に従う。

| 書きたいこと | 表現 | 守ること |
| --- | --- | --- |
| 各対象に式を適用する | 集合の内包表記、`tabulate` | 純粋で順序に依存しない |
| 入力の各位置に一つ結果を返す | `traverse` | 列の順序と重複を保つ |
| 順に状態を渡す | `fold`、`mapAccum` | 直前の結果を次へ渡す |
| 条件を満たす先頭部分を読む | `span` | 最初に条件から外れた要素を残す |
| 次の状態を見て終了を決める | `drive` | 終了が決まった先を評価しない |
| 構造が入れ子になる | 再帰 | 外側に戻るときに必要な情報を保つ |

### 右辺を評価する条件

**初版案**　[batt の評価順序](../../docs/spec.md#L609)と[短絡のテスト](../../tests/lang/or_none.test.bt#L138)を引き継ぐ。左辺を一度だけ評価し、その結果で必要になったときだけ右辺を一度評価する。左辺で契約違反が起きたときや左辺が戻らないときは、右辺に進まない。優先順位は強い順に、比較と所属判定、`∧`、`∨`、`or` とする。`∧` と `∨` は左結合、`or` は右結合とする。ほかの演算と組み合わせたときは[式の優先順位と改行の規則](spec/02-expressions.md)に従う。

| 式 | 右辺を評価する条件 | 右辺を使わずに得る結果 |
| --- | --- | --- |
| `p ∧ q` | p が真 | `false` |
| `p ∨ q` | p が偽 | `true` |
| [`a or b`](06-errors.md#不在のときだけ外部操作を行う) | a から不在を受け取った | a が渡した値と終了の仕方 |

`∧` と `∨` の両辺には[直接引数にできる](02-functions.md#戻り値をいったん変数で受ける場合) `Bool` の式を使う。作用がなく、戻るなら正常に真偽を渡す。`p ∧ q` は `if p then q else false`、`p ∨ q` は `if p then true else q` と同じ順で評価する。

`m: Text ⇀ Bool` に対する次の二式は、k がないときにも安全に判定できる。

```wheel
k ∈ dom(m) ∧ m[k]
k ∉ dom(m) ∨ m[k]
```

どちらの右辺でも `k ∈ dom(m)` が分かる。キーがなければ一行目は偽、二行目は真になり、添字を検査する位置には到達しない。左右を入れ替えると `m[k]` が先に必要になり、この根拠を失う。契約の実行時検査でも同じ規則を使う。

#### 条件によって外部操作を行う場合

`out!send(message)` が `Bool` を正常に返す操作でも、`ready ∧ out!send(message)` は拒否する。`false ∧ out!send(message)` でも両辺の型と作用を調べる。送信を選ぶ箇所は次のように書く。

```wheel
if ready then out!send(message) else false
```

`ready` が偽なら送信しない。先に `let sent: Bool ≔ out!send(message)` と書いてから `ready ∧ sent` を調べると、偽でも送信する。操作を行った結果で条件を判定する場合は、先にその値を受けてよい。

[batt のテスト](../../tests/lang/control_flow.test.bt#L187)では、論理演算の両辺でログに追記して順序を確認している。wheel ではこのような操作を分岐に出す分、記述が増える。`∧` と `∨` を読む人は、どちらの辺にも個体生成や外部操作が含まれないと分かる。ただし純粋であっても、`p ∧ false` を `false` に置き換えると p の違反や無限計算を隠し得る。真理値の等式だけを根拠に評価を省いたり順序を変えたりしない。

### 終了できる反復

```wheel
type Step[S, R] ≔ Next(S) | Done(R)

fn drive[S, R](
    s: S,
    step: fn(S): Step[S, R]
        failed ⇔ false
): R
    failed ⇔ false
≔
    match step(s) {
        Next(t) ↦ drive(t, step)
        Done(r) ↦ r
    }
```

`Next` は次の入力状態を渡し、`Done` は今回の反復の結果を確定する。S と R は別の型でよい。例えば途中でトークン列を構築し、最後に正常な列または診断を返せる。内側の `Done` が外側の呼び出しまで飛び越えることはない。

これは純粋な場合の定義。草案 03 の作用変数 E を使えば、作用付きの型は次のようになる。

```wheel
fn drive[S, R, E](
    s: S,
    step: fn(S): Step[S, R] !E
        failed ⇔ false
): R !E
    failed ⇔ false
```

[第3章](03-higher-order.md)の `failed ⇔ false` で途中の失敗の伝播を除く。`step` が毎回 `Next(s)` を返すだけなら、一段は必ず正常に戻っても反復は終わらない。純粋な場合でも、各段の停止だけから `drive(s, step)↓` は導けない。

この型で `step` に渡すのは状態 S だけ。`!E` には個体の生成などを指定できる。[第16章](16-effects.md)の外部操作に必要な実体は S に格納できず、`step` に捕捉させることもできない。

各段で `step` を一度実行し、その結果を見てから次の段に進む。例えば、最初の負数で読み終え、0 は読み飛ばし、それ以前の正数の合計と停止位置を返す。

```wheel
fn prefixSum(xs: Seq[ℤ]): (ℕ, ℕ) ≔
    let initial: (ℕ, ℕ) ≔ (0, 0)
    drive(initial, state ↦
        let (i: ℕ, total: ℕ) ≔ state
        if i = len(xs) then Done((i, total))
        else
            let x: ℤ ≔ xs[i]
            if x < 0 then Done((i, total))
            else if x = 0 then Next((i + 1, total))
            else Next((i + 1, total + x))
    )
```

`[4, 0, 3, −1, 9]` の結果は `(3, 7)`。`−1` は判定のために読むが、返す位置はその要素の手前のまま。9 は読まない。先に列全体を変換してから不要な結果を捨てると、不要な外部操作や診断が発生し得る。

この例で欲しいのは「先頭の非負数列の長さと合計」なので、利用側は次のようにも書ける。

```wheel
fn prefixSum(xs: Seq[ℤ]): (ℕ, ℕ) ≔
    let (ys: Seq[ℤ], _: Seq[ℤ]) ≔ span(xs, x ↦ x ≥ 0)
    (len(ys), ∑(i ∈ indices(ys)) ys[i])
```

ここで `indices(ys)` は列の添字の集合。等しい値が繰り返されても位置ごとに足す。この二段の式から、コンパイラは最初の定義と同じ一度の走査を選べる。判定や集計に外部作用を含む場合、作用の順序や回数を保てるかを別途確かめる必要がある。

**末尾式を採用する。** 通常の関数は評価した枝の最後の式が結果になる。途中で答えが出たら、その枝が答えを返す。先の計算はもう一方の枝に置く。高階関数から外側の関数を抜ける非局所的な `ret` は導入しない。

末尾が呼び出しや `tx db as s { … }` のときは、値の有無と正常・異常の区別を[そのまま渡す](18-transactions.md#どこで結果を使えるか)。[手数料付きの振込](database.md#二つの取引と末尾式)では、記録操作の `fail` を末尾で伝え、取り消しが確認できた後で受付が拒否理由を値として扱う。

### 反復の停止をヘッダーから示す

**提案**　純粋な `drive` と一緒に次の[補題](13-proofs.md)を公開する。反復中に保つ条件を `inv`、残りの量を表す自然数を `rank` とする。どちらも証明の引数で、`drive` の呼び出し方は変わらない。

```wheel
proof driveStops[S, R](
    s: S,
    inv: fn(S): Bool
        failed ⇔ false,
    rank: fn(S): ℕ
        failed ⇔ false,
    step: fn(x: S): Step[S, R]
        failed ⇔ false
        post inv(x) ⇒ (match result {
            Next(y) ↦ inv(y) ∧ rank(y) < rank(x)
            Done(_) ↦ true
        })
)
    pre inv(s)
    pre ∀x ∈ S. inv(x) ⇒ step(x)↓
    post drive(s, step)↓
```

`inv(s)` は開始時に成立する。`inv(x)` が成り立つ状態では一段の計算が止まる。`Next(y)` を受け取れば y でも条件が成り立ち、残りの量は必ず減る。自然数は 0 より小さくならないので、`Next` が無限に続くことはない。これが `drive` の提供側で一度検査する証明である。

- `step` の型に書いた `post` は、実際に渡された `result` についての条件である。証明のために `step` をもう一度呼ばない。`Done` には減少を要求しない。
- `inv` と `rank` の値を使う箇所では、[第13章](13-proofs.md)の規則に従い、正常に値を得られることを静的に示す。前提も内側の契約も、証明のために実行時検査を追加して満たすことはできない。
- `step` の停止を要求する範囲は `inv` を満たす状態だけでよい。開始時に成立し、次の状態でも保たれるので、範囲外の状態には進まない。
- 契約違反で一段の計算が止まれば、反復もそこで止まる。結論の `↓` が保証するのは停止までである。`Done(r)` で正常に値を得られると示すには、各段が契約違反を起こさない根拠も要る。

この補題を使えば、[第9章の `least`](09-fixed-points.md) のように状態の集合が増えていく反復でも、未発見の要素の数を使って停止を示せる。停止を要求しない反復や、外部からの入力を待つ反復にこの補題の前提を課さない。

### 反復が渡す値をヘッダーから示す

`driveStops` だけでは、常に `Done(0)` を返す一段と、契約違反で止まる一段を区別できない。さらに `Done(0)` と `Done(1)` のどちらが要求に合うかも利用者によって違う。

**提案**　純粋な `drive` について、結果 r に求める条件を `accept(r)` として受け取る補題を併せて公開する。

```wheel
proof driveValue[S, R](
    s: S,
    inv: fn(S): Bool
        failed ⇔ false,
    rank: fn(S): ℕ
        failed ⇔ false,
    accept: fn(R): Bool
        failed ⇔ false,
    step: fn(S): Step[S, R]
        failed ⇔ false
)
    pre inv(s)
    pre ∀x ∈ S. inv(x) ⇒ (match step(x) {
        Next(y) ↦ inv(y) ∧ rank(y) < rank(x)
        Done(r) ↦ accept(r)
    })
    post accept(drive(s, step))
```

`match step(x)` を[証明の前提](13-proofs.md)で使うには、`inv(x)` が成立する各 x で一段が正常に値を渡す根拠が要る。`step(x)↓` と、一段が値を渡した場合に限る事後条件を合わせても、契約違反で止まる可能性が残る。ここが `driveStops` との違いである。

提供側は `drive` の定義から次の二つを確認する。

- `Done(r)` なら `drive` はその r を渡す。前提から `accept(r)` が成立する。
- `Next(y)` なら、同じ `step` で `drive(y, step)` に進む。`inv(y)` が成立し、自然数の残りの量が減るので、より小さい場合について示した結論を使える。`accept` も同じなので、そのまま元の呼び出しの結論になる。

この二つで、途中で契約違反を起こさず、最終的に条件を満たす値を渡すと分かる。`inv`、`rank`、`accept` は証明にだけ使う。[第9章](09-fixed-points.md)ではこの補題を使い、`drive` の本体を参照せずに不動点と最小性を示す。

## 3　字句解析での読み飛ばしと停止

batt の `modules/batt_lang/lexer.bt` には、空白を読み飛ばす処理、識別子を構成する文字を読む処理、十進数を読む処理がある。その部分を小さくして試す。

```text
Name  = [A-Za-z_][A-Za-z_0-9]*
Num   = [0-9]+
Space = 空白または水平タブの連続
記号  = + - * ( )
```

この例での `Chars` は同じ入力とその読み取り位置を持つ値。`Tokens` も同様。文字位置とトークンの添字は区別する。診断はトークンが持つ元の文字位置を使う。EOF の位置は末尾の空白も含めた元の入力長。この例の字句は ASCII に限定する。`Chars` に対する `span` は、読み取った文字列を `Text`、続きの入力を `Chars` で返す。

### バイト列から文字列を得る境界

**提案**　[batt のソース](../../docs/spec.md#L28)と同様に `.wh` を UTF-8 で読む。LF と CR LF をそれぞれ一つの改行として扱う。[`Text`](README.md#文字列とバイト列) の値としては CR と LF は別々の要素で、元の並びを保つ。

- 入力全体が妥当なら、各スカラー値を順に一つずつ `Char` にする。空の入力からは `""` を得る。入力を分割して読む場合、断片の末尾で多バイトの文字が途切れても、続きが来る可能性がある間は不正と決められない。
- 不正な UTF-8 は入力エラーとし、字句の誤りより先に報告する。UTF-8 の検査と字句解析は一度の走査にまとめてもよい。診断には先頭から正しく復号できた最長の接頭部分のバイト数を使う。例えば 16 進の `41 E6 97` で入力が終われば、`41` だけが読めるので位置は 1。途中の文字を置換したり、空文字列として処理を続けたりしない。
- [batt の字句解析器](../../modules/batt_lang/lexer.bt#L696)も入力全体を検査し、妥当でなければ行と列を 0 として報告する。wheel では復号前のバイト位置を残す。妥当な入力から[診断の行と列](07-diagnostics.md#診断の位置)を求めるときは、行と列を 1 から数える。

アプリの入力の符号化は[提供者の公開契約](16-effects.md)やプログラムが決める。任意のバイト列を受け取るなら `Seq[Octet]` を使い、復号できない場合も `Result[Text, Diagnostic]` のような通常の直和型で表せる。符号化・復号の関数は言語に追加しない。

### 最長の接頭部分を取る

`span(c, pred)` は残りの列を `(prefix, rest)` に分ける。次をすべて満たす分割は一つに決まる。

- 両者を連結すると元の列に戻る。順序と重複を保つ。
- `prefix` の全要素が `pred` を満たす。
- `rest` が空であるか、その先頭で初めて `pred` が偽になる。
- 判定は先頭から行い、偽になった要素より先では呼ばない。

```wheel
span("x12+34", isNamePart) = ("x12", "+34")
span("+34",    isNamePart) = ("",    "+34")
```

2 番目は正しい分割だが、同じ位置で同じ処理を繰り返すと停止しない。字句解析では先頭の文字を見てから対応する `span` を選ぶ。

```wheel
fn lex(src: Chars): Result[Seq[Token], Diagnostic] ≔
    let initial: (Chars, Seq[Token]) ≔ (src, [])
    drive(initial, state ↦
        let (c: Chars, out: Seq[Token]) ≔ state
        if empty(c) then Done(Ok(out ++ [eof(pos(c))]))
        else
            let ch: Char ≔ head(c)
            if isSpace(ch) then
                let (_: Text, rest: Chars) ≔ span(c, isSpace)
                Next((rest, out))
            else if isNameStart(ch) then
                let (word: Text, rest: Chars) ≔ span(c, isNamePart)
                Next((rest, out ++ [Name(word, pos(c))]))
            else if isDigit(ch) then
                let (digits: Text, rest: Chars) ≔ span(c, isDigit)
                Next((rest, out ++ [Num(digits, pos(c))]))
            else if isSymbol(ch) then
                Next((tail(c), out ++ [symbol(ch, pos(c))]))
            else Done(Err(invalidCharacter(pos(c))))
    )
```

`Result[A, E] ≔ Ok(A) | Err(E)` は通常の直和型。ここではすべての `Next` について残りの文字数が減る。空白の処理は出力を増やさず、入力だけ進める。ソースの誤りは `Err` で返す。

`out ++ [t]` は結果の指定で、毎回それまでの全トークンをコピーする義務はない。過去の出力が後から参照されないことを確かめた実装は、伸長可能なバッファへ追記してよい。

## 4　構文解析での読み終わりと失敗

batt の `modules/batt_lang/parser.bt/expr.bt` の `parse_add` と `parse_mul` はどちらも、左の式を作り、演算子と右の式を読み、より大きな左の式を作る。草案ではこの共通部分を `chain` に集める。

```ebnf
input = expr EOF
expr  = term (("+" | "-") term)*
term  = atom ("*" atom)*
atom  = Name | Num | "(" expr ")"
```

この文法での `*` のうち、引用符で囲ったものは乗算記号、括弧の後ろにあるものは 0 回以上の繰り返し。単項演算子、コメント、改行、関数呼び出しはこの実験に含めない。

```wheel
type Expr ≔ Var(Text) | Literal(Text) | Binary(Token, Expr, Expr)
type Read[A] ≔ Parsed(A, Tokens) | Failed(Diagnostic)
```

**提案**　名前を付けた直和型のケースは、同じ型の値を直接持てる。`Var` と `Literal` を葉とし、既にある二つの式を `Binary` で組み合わせる。こうして有限回で作れる値の全体を `Expr` とする。自分を直接または間接に子として含む値は作れない。左右の式は順序を持ち、等しい値でもよい。`Literal` には数字の綴り、`Binary` には演算子のトークンを残す。

[batt の `BinaryExpr`](../../modules/batt_lang/ast.h.bt#L466) は左右を `Expr*` で持つ。[batt の規則](../../docs/spec.md#L197)では型の循環にポインタかスライスが要る。wheel では子を値として扱い、間接参照や共有は処理系が選ぶ。親へ戻る辺を持つ構造や、同じ値でも別の節点として追跡する構造には、[個体の集合と辺の写像](09-fixed-points.md)を使える。

`Tokens` は最後に EOF を一つ含む列の未読部分。`peek(c)` は現在のトークン、`advance(c)` は EOF 以外を一つ消費した残りを表す。失敗には診断位置を保持する。失敗した式の代わりにダミーの構文木を作る必要はない。

```wheel
fn chain(
    c: Tokens,
    item: fn(Tokens): Read[Expr]
        failed ⇔ false,
    ops: Set[Kind]
): Read[Expr]
    failed ⇔ false
≔
    match item(c) {
        Failed(d) ↦ Failed(d)
        Parsed(first, rest) ↦
            drive((first, rest), state ↦
                let (left: Expr, r: Tokens) ≔ state
                let op: Token ≔ peek(r)
                if op.kind ∉ ops then Done(Parsed(left, r))
                else match item(advance(r)) {
                    Failed(d) ↦ Done(Failed(d))
                    Parsed(right, tail) ↦
                        Next((Binary(op, left, right), tail))
                }
            )
    }
```

[batt のパーサー](../../modules/batt_lang/parser.bt/core.bt#L24)も末尾の EOF を保持する。未読部分を列 `xs` で表すと、`peek` は `xs[0]`、末尾の確認は `xs[len(xs) − 1]`。EOF だけなら読み進めても同じ列が残る。したがって `advance` だけでは停止の根拠にならない。EOF 以外を消費したときは[列の規則](README.md#列の両端と区間)から長さが 1 減る。処理系は未読部分を毎回コピーせず、元の列と開始位置で表せる。以前の位置に戻る枝があるなら、その位置も残す。

`ops` に EOF を含めない。項を読む関数には、成功したとき同じ入力源の 1 トークン以上先へ進んだ残りを返す契約を課す。項の途中で失敗したときは、その失敗を次の反復に持ち越さない。

```wheel
fn atom(c: Tokens): Read[Expr]
    failed ⇔ false
≔
    match peek(c) {
        Name(x, _) ↦ Parsed(Var(x), advance(c))
        Num(x, _)  ↦ Parsed(Literal(x), advance(c))
        LParen(_)  ↦
            match expr(advance(c)) {
                Failed(d) ↦ Failed(d)
                Parsed(tree, r) ↦
                    if peek(r).kind = RParen then Parsed(tree, advance(r))
                    else Failed(expected(RParen, pos(r)))
            }
        _ ↦ Failed(expected(Operand, pos(c)))
    }
```

`expr`、`term`、`atom` は診断を `Failed(d)` として正常に返す。`term` と `atom` は `chain` の `item` が要求する `failed ⇔ false` を満たす。表の `Add`、`Mul`、`Name` などは、ここでの `Binary`、`Var`、`Literal` を読みやすく表示したもの。

### どこで停止するか

`(1+2)*3` では内側の `expr` が `)` を残して成功し、`atom` がその `)` を消費するので、外側の `term` が `*` を読める。最上位で `expr` が成功しても、残りの先頭が EOF 以外なら入力全体の解析は失敗する。例えば `1 2` は位置 2 で余分な入力を報告する。

`1+` で `+` を読んだ後は右の項が必須になる。右の項が読めなければ、その診断をそのまま返す。「演算子がなかった」とみなして `1` まで巻き戻すと、誤って `+` の位置を報告してしまう。

今回は字句解析を先に完了し、成功したときだけ構文解析する。`1+)?` は位置 3 の不正な文字 `?` を報告する。字句と構文を交互に進める実装では、先に位置 2 の `)` で止まる可能性がある。二段を融合しても、利用者に見える診断の優先順位を変えてはならない。

### 有限の構文木をたどる

変数名を出現順に集めたい。`x + x * y` なら結果は `["x", "x", "y"]`。各ケースで何を返すかを引数で渡すと、同じ木から別の型の結果も作れる。

```wheel
record ExprCases[R] {
    variable: fn(Text): R failed ⇔ false
    literal: fn(Text): R failed ⇔ false
    binary: fn(Token, R, R): R failed ⇔ false
}

fn foldExpr[R](e: Expr, f: ExprCases[R]): R
    failed ⇔ false
≔
    match e {
        Var(x) ↦ f.variable(x)
        Literal(s) ↦ f.literal(s)
        Binary(op, left, right) ↦
            let a: R ≔ foldExpr(left, f)
            let b: R ≔ foldExpr(right, f)
            f.binary(op, a, b)
    }
```

```wheel
fn names(e: Expr): Seq[Text] ≔
    foldExpr(e, ExprCases[Seq[Text]] {
        variable ≔ x ↦ [x]
        literal ≔ s ↦ []
        binary ≔ (op, a, b) ↦ a ++ b
    })
```

`R` はどのケースでも同じ結果型を表す。`ExprCases[ℕ]` で変数に 1、数に 0、二項式に左右の和を返せば、列を作らず変数の出現回数を得られる。`foldExpr` は R 同士の比較も加算もしない。必要な演算はそれを使う側の定義から分かる。

同じ `Var("x")` を左右で共有しても、`names` の結果には二度現れる。計算結果を再利用する場合も両方の位置に渡す必要がある。例えば `f.binary(op, b, a)` と左右を取り違えると、上の入力で個数は 3 のままだが、名前の列は `["y", "x", "x"]` に変わる。

[batt の構文木](../../modules/batt_lang/ast.h.bt#L544)では、左に深い演算子列を処理するための走査をコンパイラの作者が用意した。wheel で `names` を実行するときは、処理系が未処理の右の子を保存して左から順にたどり、出力に名前を追記できる。各段で途中の列をコピーせずに済む。この手順を任意の `f.binary` に適用する根拠はない。

`ExprCases` と `foldExpr` はこのプログラムの定義である。言語に木専用の型や走査を加えない。[第13章](13-proofs.md#構文木の子へ進むとき)で、この再帰が停止する条件を扱う。

## 5　何を言語に残すか

| 従来の記法 | この草案で同じ意図を表す場所 |
| --- | --- |
| `for` | 対象が集合か列かを決め、内包表記または列の操作を使う |
| `while` | 続ける条件と次の状態を `drive` の一段または末尾再帰で表す |
| `continue` | 必要な入力だけ進めて `Next` を返す |
| `break` | 停止位置と結果を `Done` に入れる |
| `return` | 末尾式を使える。[第18章](18-transactions.md)では終了の仕方を明示する `ret` と `fail` も扱う |

**採用案**　上の四つのループ制御を独立の構文に加えない。繰り返しの意味は通常の関数として説明できる。よく使う読み方は `span` や `chain` のような名前を付けて再利用する。

- **終了性**　[第13章の規則案](13-proofs.md)では、各段で行う計算が停止し、直接の再帰や相互再帰で一周ごとに残りの長さが減れば、処理系が停止を示せる。一般の再帰やイベント待ちには同じ条件を課さない。任意の `drive` が終了する保証はない。[第9章の `least`](09-fixed-points.md) のように、特定の反復の結果を使って証明するなら、各段の正常終了と反復全体の停止を示す。
- **実行資源**　`drive` の反復回数に比例して呼び出しスタックを増やさずに実行できる形を処理系に求めたい。これは結果の列や構文木の記憶量まで一定になるという意味を含まない。深い括弧の処理には、呼び出し階層の保持、明示的な作業用の列、深さの診断などの検討が引き続き必要になる。
- **失敗の伝播**　`chain` と `atom` の `Failed(d) ↦ Failed(d)` は、失敗をそのまま呼び出し側へ渡す。どの失敗を手元で処理し、どれを伝播するか、読み手がその場で判別できる記法を次に検討する。残りの入力を引き渡す規則と、失敗時に巻き戻してよいかは区別する。

## 6　照合範囲

[照合用モデル](check_control.py) をこのディレクトリで `python3 -B check_control.py` として実行する。

| 対象 | 入力と確認内容 |
| --- | --- |
| 字句と式の解析 | `a`、`1`、`+`、`-`、`*`、`(`、`)`、空白、`@` から長さ 0〜5 の全 66,430 文字列を作る。字句は正規表現、構文は演算子スタックによる別実装と照合する |
| 個別の式 | 13 例で期待する構文木、診断の種類と元の入力位置を直接指定する。識別子の境界も検査する |
| 途中終了 | −1、0、1、2 から長さ 0〜6 の全 5,461 列を作り、合計と停止位置、実際に読み取った添字の列を照合する |
| 長い演算子列 | `a` に `-1` を 20,000 回続けた入力で左結合の木を検査する |

この Python モデルでは `drive` をループで実行し、構文木も長い左の枝を順にたどって確認する。検証範囲は例示した小さな文法の意味に限る。wheel や batt の処理系、任意の深さの括弧、一般の再帰の停止性、性能は検証対象外。

[`python3 -B check_trees.py`](check_trees.py) では上の 66,430 入力のうち構文解析が成功した 741 件について、再帰で集めた名前の列と個数、反復で集めた列を元のトークンの出現順と照合した。`x + x * y` で左右の入れ替えと右の読み落としも検出した。別途、`x` に `-y` を 20,000 回続けた木を反復でたどり、20,001 個の名前を順に確認した。モデルの木はトークンの位置を省略する。wheel の処理系がこの手順を生成できるかは未検証。

[`python3 -B check_text.py`](check_text.py) では `a`、日、が、か、結合用の濁点、🍎、CR、LF から長さ 0〜4 の全 4,681 列を作った。UTF-8 で符号化し、各バイト位置で二分して順に復号すると、全件で元の列に戻った。文字の境界は延べ 22,737 か所。文字の途中の 24,827 か所で入力が終わるときと、不正な入力 18 例では、最初に復号できない並びの先頭を確認した。復号には Python の機能を使った。[第7章の位置の表](07-diagnostics.md#診断の位置)も照合した。

[`driveStops` の照合](check_growth.py)と [`driveValue` の照合](check_minimality.py)では、契約違反で停止する一段と、値を伴って完了する一段を区別した。入力範囲と結果は[第9章の第7節](09-fixed-points.md)にまとめた。

[短絡の照合](check_short_circuit.py)では、左右に真、偽、契約違反、無限計算を割り当てた `∧` と `∨` の 32 通りで、評価した辺と順序、結果を確認した。無限計算は後続へ進まないものとして扱った。部分写像のキーがない場合と値が真または偽の場合も確認した。[第6章の検証](06-errors.md#外部操作の短絡の照合)と同時に実行できる。

続きの [草案 06　不在、失敗と契約違反](06-errors.md) では、batt の `or none` と比較し、`chain` の停止と失敗の伝播を簡潔に表す方法を検討する。
