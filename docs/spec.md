# batt 言語仕様

## はじめに

batt は静的に型付けされるプログラミング言語である。プログラムは実行に用いるプラットフォームを指定し、プラットフォームはプログラムに提供する型と操作、およびプログラムが実装する入口関数を宣言する。

## 表記

構文は拡張バッカス・ナウア記法（EBNF）で記述する。

```text
Syntax      = { Production } .
Production  = production_name "=" [ Expression ] "." .
Expression  = Term { "|" Term } .
Term        = Factor { Factor } .
Factor      = production_name | token [ "…" token ] | Group | Option | Repetition .
Group       = "(" Expression ")" .
Option      = "[" Expression "]" .
Repetition  = "{" Expression "}" .
```

小文字で始まる生成規則名は字句規則、大文字で始まる生成規則名は構文規則を表す。二重引用符またはバッククォートで囲んだ文字列はリテラルトークン、`a … b` は両端を含む文字の範囲を表す。

ソースファイルの開始記号は `SourceFile`、プラットフォームファイルの開始記号は `PlatformFile` である。

## ソースコードの表現

ソースコードは UTF-8 で符号化された Unicode テキストである。大文字と小文字を区別する。改行は LF（U+000A）または CR LF（U+000D U+000A）である。

### 文字

字句規則で用いる文字の分類を次のように定める。

```ebnf
unicode_char = /* CR、LF を除く任意の Unicode コードポイント */ .
ascii_char   = /* U+0020 … U+007E の印字可能 ASCII 文字 */ .
letter       = "A" … "Z" | "a" … "z" | "_" .
digit        = "0" … "9" .
```

## 字句要素

### トークン

トークンは識別子、キーワード、リテラル、演算子および区切り記号の 4 種類からなる。トークンは入力の先頭から最長一致で切り出す。例えば `->#` は `->` と `#` の 2 トークン、`=>` や `==` は 1 トークンである。

文字列リテラルおよびバイトリテラルの外では空白（U+0020）および水平タブ（U+0009）を無視する。

### コメント

`//` から行末（CR または LF の直前）までは行コメントであり、字句解析時に無視する。コメントのみを含む行は空行として扱う。

### 行終端

空行および空白・水平タブ・コメントのみからなる行は無視する。残る各行の末尾にはトークン `newline` を 1 個置く。入力の最終行に改行文字がない場合も同様とする。

```ebnf
newline = /* 空行を除いた各行の終わり */ .
```

### 識別子

識別子はプログラム内の型、フィールド、変数、関数、仮引数、列挙子、操作およびプラットフォームに名前を付ける。

```ebnf
identifier = letter { letter | digit } .
```

### キーワード

次のキーワードは予約されており、識別子として使用できない。

```text
arena     as        break     continue  effect    else      ensures   entry
enum      false     fn        if        invariant keep      let       match
mut       new       platform  requires  result    return    self      struct
true      type      use       where     while
```

### 演算子と区切り記号

次の文字列は演算子および区切り記号を表す。

```text
+   -   *   /   %   !   ==  !=  <   <=  >   >=  &&  ||
.   ->  =>  #   =   :   ;   ,   (   )   {   }   [   ]
```

### 整数リテラル

整数リテラルは 10 進数の並びである。

```ebnf
decimal_lit = digit { digit } .
```

### バイトリテラル

バイトリテラルは単一引用符で囲んだ 1 バイトの ASCII 文字またはエスケープであり、`u8` 型の値を表す。

```ebnf
byte_lit    = "'" ( byte_char | byte_escape ) "'" .
byte_char   = /* `'`, `\` を除く ascii_char */ .
byte_escape = "\" ( "n" | "r" | "t" | `\` | "'" | "0" ) .
```

### 文字列リテラル

文字列リテラルは二重引用符で囲んだ文字の並びであり、`text` 型の値を表す。二重引用符、バックスラッシュおよび改行を含めることはできない。文字列リテラルは静的領域に配置される定数であり、アリーナの寿命に依存しない。

```ebnf
string_lit = `"` { text_char } `"` .
text_char  = /* `"` と `\` を除く unicode_char */ .
```

## 型

型は値の集合と、その値に適用できる操作を定める。

```ebnf
Type        = TypeRef | PointerType | SliceType .
TypeRef     = [ identifier "." ] TypeName .
TypeName    = identifier .
PointerType = [ "mut" ] TypeRef "*" .
SliceType   = [ "mut" ] TypeRef "[" "]" .
```

### 組み込み型

あらかじめ宣言された組み込み型は次の 4 つである。

- `bool`: 真偽値（`true` または `false`）の型。
- `u8`: 8 ビット符号なし整数型（`0` … `255`）。次の組み込み操作を持つ。
  - `u8.to_i64() -> i64`: `i64` 型へ変換した値を返す。
- `i64`: 64 ビット符号付き整数型（`-2^63` … `2^63 - 1`）。次の組み込み操作を持つ。
  - `i64.to_u8() -> u8`: `u8` 型へ変換した値を返す（検証時に `0 <= self && self <= 255` を検査する）。
- `text`: UTF-8 で符号化された不変な文字列の型。次の組み込み操作を持つ。
  - `text.len() -> i64`: 文字列のバイト長を返す。
  - `text.byte(index: i64) -> u8`: `index` 番目のバイトを返す（`0 <= index < self.len()` でなければならない）。
  - `text.eq(other: text) -> bool`: バイト列が一致すれば `true` を返す。
  - `text.starts_with(prefix: text) -> bool`: `prefix` で始まれば `true` を返す。
  - `text.ends_with(suffix: text) -> bool`: `suffix` で終われば `true` を返す。
  - `text.concat(other: text) -> text`: 現在のアクティブアリーナ上に `self` と `other` を連結した新しい `text` を確保して返す。

### 不透明型とエフェクト型

プラットフォームは内部表現を公開しない型として、純粋な**不透明型**（`type`）と外界への副作用を表す**エフェクト型**（`effect`）を宣言できる。いずれもプラットフォームが宣言した操作を通じてのみ扱う。

### 構造体型

構造体型は名前付きのフィールドの組からなる値型である。フィールドの型にエフェクト型（およびエフェクト型へのポインタ型）は指定できない。構造体およびタグ付き列挙型は、ポインタ型（`T*` / `mut T*`）またはスライス型（`T[]` / `mut T[]`）を介した自己参照・相互参照を行える。ポインタ・スライスを介さない値型の循環定義はコンパイル時エラーである。

### 列挙型

列挙型には次の 2 種類がある。

- **整数列挙型**: すべてのバリアントに 32 ビット符号付き整数（`0` … `2147483647`）が明示的に対応する列挙型。
- **タグ付き列挙型（代数的データ型）**: 各バリアントが任意で 1 個のペイロード値を持てる列挙型。ペイロード型にエフェクト型（およびエフェクト型へのポインタ型）は指定できない。

同一の列挙型内で、整数値指定を持つバリアントと持たないバリアントを混在させることはできない。

### 精緻型

精緻型は、既存の値型（基底型）に `where` 句で純粋な述語条件を課した部分集合型である。

- 精緻型の値は、その基底型と同じ演算や操作にそのまま使用できる。
- 値が精緻型を期待する位置（`let` 宣言、代入、構造体フィールド初期化、実引数、`return`）へ渡されるとき、検証時に `where` 述語が成り立つことを検査する。
- 仮引数やプラットフォーム操作の戻り値として精緻型の値を受け取るとき、検証時に `where` 述語が成り立つことを仮定する。

### ポインタ型

ポインタ型には読み取り専用と更新可能の 2 種類がある。

- `T*`: 型 `T` の対象を参照する読み取り専用ポインタ型。参照先の更新（`*p = ...` や `p->#op(...)`）はできない。
- `mut T*`: 型 `T` の対象を参照し、その対象を更新できるポインタ型。`T*` と `mut T*` は異なる型である。

`T` がエフェクト型であるとき、`T*` および `mut T*` もエフェクト型として扱う。

### スライス型

スライス型は連続する要素列と長さ（`i64`）の組を表す型であり、読み取り専用と更新可能の 2 種類がある。

- `T[]`: 型 `T` の要素列を参照する読み取り専用スライス型。要素の書き換え（`a[i] = ...`）はできない。
- `mut T[]`: 型 `T` の要素列を参照し、要素を書き換えられるスライス型。`T[]` と `mut T[]` は異なる型である。

エフェクト型をスライスの要素型にすることはできない。すべてのスライス型は組み込み操作 `len() -> i64` を持つ。また、`u8[]` および `mut u8[]` は、現在のアクティブアリーナへバイト列をコピーして不変な `text` を生成する組み込み操作 `to_text() -> text` を持つ。

### 型の同一性

2 つの型は、次のいずれかを満たすときに限り同一である。

- 同じ型宣言を指す型名である。
- ともにポインタ型であり、更新可否（`mut` の有無）と参照先の型が同一である。
- ともにスライス型であり、更新可否（`mut` の有無）と要素型が同一である。

式・引数・戻り値において暗黙の型変換は行わない。ただし、次の 4 つは許容する。

- 整数リテラルは文脈から `u8` または `i64`（またはそれらを基底型とする精緻型）が期待される位置ではその型として扱い、文脈がない場合は `i64` 型とする（値はその型の表現範囲内でなければならない）。
- 精緻型とその基底型（および同じ根本基底型を持つ精緻型どうし）は式・代入・フィールド初期化・引数・戻り値において相互に受け渡しできる（受け入れ先が精緻型の場合は検証時に `where` 述語を検査する）。
- `mut T*` は読み取り専用の `T*` を期待する位置へ渡すことができる（逆の `T*` → `mut T*` は不可）。
- `mut T[]` は読み取り専用の `T[]` を期待する位置へ渡すことができる（逆の `T[]` → `mut T[]` は不可）。

入口関数のシグネチャ照合では型宣言および `mut` の有無の完全一致を要求する。

## ブロック

ブロックは波括弧で囲んだ文の並びである。

```ebnf
Block         = "{" [ newline ] [ StatementList [ newline ] ] "}" .
StatementList = Statement { newline Statement } .
```

明示的なブロックに加え、次の暗黙のブロックが存在する。

1. **ユニバースブロック**: 組み込み型（`bool`, `u8`, `i64`, `text`）が宣言される。
2. **プラットフォームブロック**: プラットフォームファイル内のすべてのトップレベル宣言が属する。
3. **ファイルブロック**: ソースファイル内のすべてのトップレベル宣言が属する。
4. **関数ブロック**: 各関数の仮引数と本体が属する。

`if`・`else`・`while`・`match`・`arena` の各本体はそれぞれ独立したブロックを作る。

## 宣言とスコープ

宣言は識別子を型、フィールド、列挙子、関数、操作、仮引数またはローカル変数に結び付ける。同一ブロック内で同じ識別子を重複して宣言することはできない。

各宣言のスコープは次の通りである。

- ユニバースブロック、プラットフォームブロックおよびファイルブロックの宣言は、宣言の順序にかかわらずソースファイル全体で有効である。
- 仮引数のスコープはその関数の本体である。
- ローカル変数のスコープは `let` 文の直後から、その宣言を含むブロックの末尾までである。
- `match` アームで束縛されたペイロード変数のスコープはそのアームの本体である。
- 列挙子、構造体フィールドおよび操作の識別子は、それぞれが属する型の名前空間に属する。
- 入口関数の宣言とソースファイル側の関数定義は同一の関数を指す。

### ブランク識別子

単独の下線 `_` は**ブランク識別子**である。仮引数名または `match` アームのペイロード束縛名として指定できるが、名前を束縛せず、式の中で参照することはできない。同一ブロック内で `_` を複数回使用しても重複宣言にはならない。

### 不透明型・エフェクト型・精緻型の宣言

```ebnf
OpaqueTypeDecl  = "type" TypeName .
EffectDecl      = "effect" TypeName .
RefinedTypeDecl = "type" TypeName "=" TypeName "where" Expression .
```

- `type T` は純粋な不透明型 `T` を宣言する（プラットフォームファイルのみ）。
- `effect E` はエフェクト型 `E` を宣言する（プラットフォームファイルのみ）。
- `type R = Base where Cond` は基底型 `Base` に述語 `Cond` を課した精緻型 `R` を宣言する（プラットフォームファイル・ソースファイルの双方で宣言できる）。`Base` は組み込み型、構造体型、列挙型または別の精緻型でなければならない。`Cond` は `bool` 型の純粋式であり、対象の値自身を専用名 `self`（型 `Base`）で参照できる。

```batt
type LineCount = i64 where self >= 0
```

### 構造体型の宣言

```ebnf
StructDecl = "struct" TypeName "{" [ newline ] FieldList [ "," ] [ newline ] "}" .
FieldList  = FieldDecl { "," [ newline ] FieldDecl } .
FieldDecl  = identifier ":" Type .
```

構造体型の宣言はプラットフォームファイル・ソースファイルの双方で記述できる。同一構造体内でフィールド名を重複させることはできない。

### 列挙型の宣言

```ebnf
EnumDecl        = "enum" TypeName "{" [ newline ] EnumVariantList [ "," ] [ newline ] "}" .
EnumVariantList = EnumVariant { "," [ newline ] EnumVariant } .
EnumVariant     = identifier [ "(" Type ")" | "=" decimal_lit ] .
```

列挙型の宣言はプラットフォームファイル・ソースファイルの双方で記述できる。

- 整数列挙型では、各バリアントに 0 以上 2147483647 以下の整数値を割り当て、同一列挙型内で値を重複させることはできない。
- タグ付き列挙型では、各バリアントに 0 個または 1 個のペイロード型を指定する。

### 関数の宣言

```ebnf
FunctionDecl   = "fn" identifier Signature [ newline ContractList ] [ newline ] Block .
Signature      = Parameters [ "->" Type ] .
Parameters     = "(" [ EffectParams ";" [ ParameterList ] | ParameterList ] ")" .
EffectParams   = ParameterList .
ParameterList  = Parameter { "," Parameter } .
Parameter      = identifier ":" Type .
ContractList   = ContractClause { newline ContractClause } .
ContractClause = ( "requires" | "ensures" ) Expression .
```

シグネチャは仮引数の型の並び（`;` による区切りの有無を含む）と、戻り値の有無およびその型からなる。`-> Type` を省略した関数は値を返さない。

仮引数リストは `;` によって前半のエフェクト仮引数と後半の純粋な仮引数に分離する。`;` がない場合はエフェクトを持たない純粋関数である。

- `;` の左側（`EffectParams`）にはエフェクト型のみ指定できる。
- `;` の右側および `;` のない仮引数リストにはエフェクト型を指定できない。
- ブランク識別子 `_` 以外のエフェクト仮引数は、関数本体内で 1 回以上使用されなければならない（その仮引数に対する操作の呼び出し、または別の呼び出しにおけるエフェクト実引数としての受け渡し）。未使用のエフェクト仮引数はコンパイル時エラーである。

### 契約（`requires` / `ensures`）

関数、入口関数および操作の宣言には、シグネチャに続けて事前条件（`requires`）および事後条件（`ensures`）を記述できる。

- 各条件式は `bool` 型でなければならず、**純粋式**のみ記述できる（エフェクト型の操作および `;` を持つ関数の呼び出しは不可）。
- `requires` の式ではその宣言の仮引数を参照できる。`result` は参照できない。
- `ensures` の式ではその宣言の仮引数に加え、戻り値のある宣言では専用名 `result`（戻り値の型）を参照できる。戻り値のない宣言で `result` を参照するとコンパイル時エラーである。
- 契約式から、同じ再帰グループ（自己再帰・相互再帰の強連結成分）に属する関数・メソッドを呼び出すことはできない（コンパイル時エラー）。
- 関数本体や呼び出し側での契約検査は検証時に評価される。
- 再帰関数（自己再帰および相互再帰）の契約検証では停止性は検査せず、**戻った場合に限り契約が成り立つことを検査する（部分正当性）**。`mut T*` / `mut T[]` 引数を持つ再帰関数、更新メソッド（`#`）の再帰、およびエフェクト引数（`;`）を持つ再帰関数は、現時点では契約置換による検証の対象外（`UNVERIFIED`）とする。

### 入口関数の宣言

```ebnf
EntryDecl = "entry" "fn" identifier Signature [ newline ContractList ] .
```

プラットフォームは `entry` 宣言によって、実行時に呼び出す入口関数を定める。ソースファイルは各 `entry` 宣言に対し、同じ名前とシグネチャを持つ関数をちょうど 1 個定義しなければならない。定義の欠落、重複、またはシグネチャの不一致はコンパイル時エラーである。`entry` 宣言に記述された契約は、対応するソース側の入口関数定義に適用される。

シグネチャの一致に仮引数名は影響しない。

### プラットフォーム操作の宣言

```ebnf
OperationDecl = "fn" TypeName "." [ "#" ] identifier Signature [ newline ContractList ] .
```

プラットフォームファイル（`.bp`）内で `entry fn` 以外の `fn` として宣言される操作は、すべてプラットフォームの C23 実装が提供する。対象となる実体は仮引数リストに含めない。同一の型に対して、`#` の有無のみが異なる同名の操作（`T.f` と `T.#f`）を重複して宣言することはできない。

- `fn T.f(...)`: 対象を更新しない操作を宣言する。
- `fn T.#f(...)`: 型 `T` の実体を更新対象とする操作を宣言する。

### 構造体・列挙型のメソッド宣言

```ebnf
MethodDecl    = "fn" TypeName "." [ "#" ] identifier Signature [ newline ContractList ] [ newline ] Block .
MethodSigDecl = "fn" TypeName "." [ "#" ] identifier Signature [ newline ContractList ] .
```

ソースファイル（`.bt`）およびヘッダファイル（`.bh`）では、同一モジュール（または同一ファイル）で宣言された構造体型・列挙型 `T` に対してメソッドを定義・公開できる。同一の型に対して `#` の有無のみが異なる同名のメソッド、およびフィールド名と同名のメソッドは宣言できない。

- メソッド本体および契約（`requires` / `ensures`）内では、レシーバを専用名 `self` で参照する。
- 非更新メソッド（`fn T.f(...)`）では `self` の型は `T*`（読み取り専用）、更新メソッド（`fn T.#f(...)`）では `self` の型は `mut T*`（更新可能）である。
- 呼び出し規則（`.` / `->` および `#` の一致）はプラットフォーム操作と同一である。

## 式

式はオペランドに演算子や関数を適用して値の計算または対象の参照を表す。

```ebnf
Expression     = BinaryExpr .
BinaryExpr     = UnaryExpr | BinaryExpr binary_op BinaryExpr .
UnaryExpr      = PrimaryExpr | unary_op UnaryExpr | NewExpr | KeepExpr .
NewExpr        = "new" ( "[" [ ExpressionList | Expression ";" Expression ] "]" | Expression ) .
ExpressionList = Expression { "," Expression } [ "," ] .
KeepExpr       = "keep" Expression .
PrimaryExpr    = Operand
               | PrimaryExpr Selector
               | PrimaryExpr Arguments
               | PrimaryExpr IndexOrSlice .
IndexOrSlice   = "[" ( Expression | [ Expression ] ":" [ Expression ] ) "]" .
Operand        = Literal | StructLit | identifier | "result" | "self" | "(" Expression ")" .
Literal        = decimal_lit | byte_lit | string_lit | "true" | "false" .
StructLit      = TypeRef "{" [ newline ] FieldInitList [ "," ] [ newline ] "}" .
FieldInitList  = FieldInit { "," [ newline ] FieldInit } .
FieldInit      = identifier ":" Expression .
Selector       = ( "." | "->" ) [ "#" ] identifier .
Arguments      = "(" [ EffectArgs ";" [ CallArgList ] | CallArgList ] ")" .
EffectArgs     = CallArgList .
CallArgList    = CallArg { "," CallArg } .
CallArg        = [ "#" ] Expression .
unary_op       = "*" | "-" | "!" .
binary_op      = "||" | "&&" | rel_op | add_op | mul_op .
rel_op         = "==" | "!=" | "<" | "<=" | ">" | ">=" .
add_op         = "+" | "-" .
mul_op         = "*" | "/" | "%" .
```

### 演算子の優先順位

単項演算子は最も優先順位が高く、二項演算子は次の優先順位（高い順、左結合）に従う。

| 優先順位 | 演算子 | 対象型 | 結果型 |
| --- | --- | --- | --- |
| 5 | `*` `/` `%` | 同一整数型（`u8` または `i64`） | 同一整数型 |
| 4 | `+` `-` | 同一整数型（`u8` または `i64`） | 同一整数型 |
| 3 | `==` `!=` | 同一型（`bool`, `u8`, `i64`, 整数列挙型, ペイロードなしタグ付き列挙型） | `bool` |
| 3 | `<` `<=` `>` `>=` | 同一整数型（`u8` または `i64`） | `bool` |
| 2 | `&&` | `bool`（短絡評価） | `bool` |
| 1 | `\|\|` | `bool`（短絡評価） | `bool` |

`/` および `%` の右辺は 0 であってはならない。

### アリーナ確保（`new` 式）

`new` 式は現在のアクティブアリーナ上に値を確保する。

- **単一値の確保**: `new expr` は `expr`（型 `T`、エフェクト型・ポインタ型・スライス型は不可）をアリーナ上に確保し、文脈が `mut T*` を期待する場合は `mut T*` 型、それ以外の場合は `T*` 型の非 NULL ポインタを返す。
- **要素列によるスライス確保**: `new [e1, e2, ...]` は各要素をアリーナ上に連続確保し、文脈が `mut T[]` を期待する場合は `mut T[]` 型、それ以外の場合は `T[]` 型を返す。
- **長さ指定によるスライス確保**: `new [init; len]` は長さ `len`（`i64`、検証時に `len >= 0` を検査）の領域をアリーナ上に確保し、全要素を `init` で初期化したスライスを返す。
- **空スライス**: `new []` は長さ 0 のスライスを返す。要素型が定まる文脈（型注釈・引数・戻り値等）でのみ使用できる。

アリーナ容量を超過した場合は実行時に異常終了し、検証時には容量超過しないことを検査する。

### 親アリーナへの退避（`keep` 式）

`keep expr` は `arena` ブロックの内部でのみ使用できる式である。`expr` の値（ポインタ型、スライス型、`text`、およびそれらを含む構造体・タグ付き列挙型）を親アリーナへ再帰的にディープコピーし、親アリーナ上の値（`expr` と同じ型）として返す。

```batt
fn make_val() -> i64* {
    arena {
        let a: i64* = new 1
        return keep a
    }
}
```

### 構造体リテラル

`TypeName { field: expr, ... }` は構造体型 `TypeName` の値を構築する。その構造体に属するすべてのフィールドをちょうど 1 回ずつ指定しなければならない。

### 選択

選択は列挙型のバリアント、構造体のフィールド、または型に属する操作を選ぶ。

- **列挙バリアントの選択**: 列挙型 `T` に対して、ペイロードを持たないバリアント `m` は `T.m` で型 `T` の値を表す。ペイロード型 `P` を持つバリアント `m` は `T.m(expr)` で型 `T` の値を構築する。
- **フィールド選択**: 構造体型 `S` の式 `x` に対して、`x.field` はフィールド `field` の値を表す。`S*` または `mut S*` に対しては `p->field` で `(*p).field` と等価にフィールドを選択できる。
- **直接選択（操作）**: 型 `T` の式 `x` に対して、`x.f` は操作 `T.f` を、`x.#f` は操作 `T.#f` を選択する。`x.#f` では `x` が更新可能でなければならない。組み込み型 `text` に対しては `len`・`byte`・`eq`・`starts_with`・`ends_with` を選択できる。
- **参照を介する選択**: ポインタ型 `T*` または `mut T*` の式 `p` に対して、`p->f` は `(*p).f` と、`p->#f` は `(*p).#f` と等価である。`p->#f` は `mut T*` にのみ適用でき、`T*` に適用するとコンパイル時エラーである。

宣言と呼び出しで `#` の有無は一致しなければならない。`p->#f()` において更新対象は `*p` であり、`p` 自身の参照先は変わらない。

### 呼び出し

呼び出しは関数、選択した操作、またはペイロード付き列挙バリアントに実引数を渡す。実引数リストにおける `;` の有無、および左右それぞれの実引数の個数と型は、対応する仮引数と一致しなければならない。戻り値のない呼び出しは値が必要な位置に記述できない。

**更新引数の `#` 明示**: 対応する仮引数の型が `mut T*` または `mut T[]` である実引数には、呼び出し側で `#` を付けなければならない（例: `inc(#a)`、`fill(#buf, 0)`、`helper(#cli; "hi")`）。`#` を付けた実引数は `mut T*` または `mut T[]` 型でなければならない。それ以外の仮引数（読み取り専用の `T*`・`T[]` や値型）に対応する実引数に `#` を付けるとコンパイル時エラーである。

### 添字アクセスと部分スライス

- **添字アクセス**: `a[i]` はスライス型（`T[]` または `mut T[]`）の式 `a` と `i64` 型の式 `i` に対し、`i` 番目の要素（型 `T`）を返す。検証時に `0 <= i && i < a.len()` を検査する。
- **部分スライス**: `a[s:e]`・`a[:e]`・`a[s:]`・`a[:]` はスライス型（`T[]`・`mut T[]`）または `text` 型の式 `a` に対し、半開区間 `[s, e)` のコピーなしビュー（`a` と同じ型）を返す。`s` を省略した場合は `0`、`e` を省略した場合は `a.len()` とみなす。`s`・`e` は `i64` 型でなければならず、検証時に `0 <= s && s <= e && e <= a.len()` を検査する。

### 単項演算子

- `*p`: 参照外し。`p` の型が `T*` または `mut T*` のとき、`p` が参照する型 `T` の対象を表す（複製は行われない）。`p` が `mut T*` のとき `*p` は更新可能、`T*` のとき読み取り専用である。ポインタ型以外の式に `*` は適用できない。
- `-x`: 符号反転。`x` の型は `i64` でなければならない。
- `!x`: 論理否定。`x` の型は `bool` でなければならない。

選択（`.`、`->`）および呼び出しは単項演算子より強く結合する。したがって `*p->f()` は `*(p->f())` を意味する。

## 文

文は実行の制御を表す。ブロック内の文は記述順に実行される。

```ebnf
Statement = LetStmt | AssignStmt | IfStmt | WhileStmt | MatchStmt | ArenaStmt | BreakStmt | ContinueStmt | CallStmt | ReturnStmt .
```

### 変数宣言（`let` 文）

```ebnf
LetStmt = "let" [ "mut" ] identifier [ ":" Type ] "=" Expression .
```

ローカル変数を宣言し、右辺の式の値で初期化する。型注釈を省略した場合は初期化式の型から推論する。型注釈がある場合は初期化式の型と互換でなければならない。`mut` を付けた変数は代入文で値を更新できる。エフェクト型はローカル変数に束縛できない。

### 代入文

```ebnf
AssignStmt   = AssignTarget "=" Expression .
AssignTarget = "*" Expression
             | ( identifier | "self" ) "->" identifier [ "[" Expression "]" ]
             | identifier "[" Expression "]"
             | identifier { "." identifier } .
```

- `x = expr` / `x.field = expr`: `let mut` で宣言されたローカル変数（またはその構造体フィールド）に互換な型の値を代入する。不変変数や仮引数への代入はコンパイル時エラーである。
- `*p = expr`: `mut T*` 型の式 `p` が指す対象に互換な型の値を代入する。読み取り専用の `T*` に対する `*p = expr` はコンパイル時エラーである。
- `p->field = expr` / `p->field[i] = expr`: `mut S*` 型のポインタ `p`（または更新メソッド内の `self`）が指す構造体のフィールド（またはその `mut T[]` フィールドの要素）に互換な型の値を代入する。読み取り専用の `S*` に対してはコンパイル時エラーである。
- `a[i] = expr`: `mut T[]` 型の変数 `a` の `i` 番目（`i64` 型）の要素に互換な型の値を代入する。検証時に `0 <= i && i < a.len()` を検査する。読み取り専用の `T[]` に対する `a[i] = expr` はコンパイル時エラーである。

### `if` 文

```ebnf
IfStmt = "if" Expression Block [ "else" ( IfStmt | Block ) ] .
```

条件式は `bool` 型でなければならない。条件式が `true` なら直後のブロックを、`false` なら `else` 節があればそれを実行する。

### `while` 文

```ebnf
WhileStmt       = "while" Expression [ newline InvariantList ] [ newline ] Block .
InvariantList   = InvariantClause { newline InvariantClause } .
InvariantClause = "invariant" Expression .
```

条件式は `bool` 型でなければならない。条件式が `true` であるあいだブロックを繰り返し実行する。

任意で 1 個以上のループ不変条件（`invariant`）を記述できる。各不変条件は `bool` 型の**純粋式**でなければならず、ループ開始前および各反復の末尾で常に成り立つことを検証時に検査する。

### `arena` 文

```ebnf
ArenaStmt = "arena" Block .
```

ダブルバッファアリーナのもう片方のレーン（子アリーナ）をアクティブに切り替えてブロックを実行し、ブロック終了時（`return`・`break`・`continue` による脱出を含む）に子アリーナを O(1) で解放して親アリーナへ戻す。

**エスケープ防止規則**: `arena` ブロック内で確保・取得されたポインタ、スライスおよび `text`（およびそれらを含む構造体・タグ付き列挙型）は、`keep` 式を通さずに `return` 文で返すことや、より外側のスコープで宣言された変数・参照先・スライス要素へ代入することはできない（コンパイル時エラー）。同様に、`arena` ブロック内から関数・更新メソッドを呼び出すとき、参照（ポインタ・スライス・`text`）を含み得る型への外側の `mut` ポインタ・`mut` スライスを実引数またはレシーバとして渡すこともできない。ただし、文字列リテラル定数およびポインタ・スライス・`text` を含まない値型はこの制限を受けない。

### `break` 文・`continue` 文

```ebnf
BreakStmt    = "break" .
ContinueStmt = "continue" .
```

`break` 文は最も内側の `while` ループを終了し、`continue` 文は次の反復へ移る。`while` ループの外側に記述するとコンパイル時エラーである。

### `match` 文

```ebnf
MatchStmt = "match" Expression "{" [ newline ] MatchArm { newline MatchArm } [ newline ] "}" .
MatchArm  = TypeRef "." identifier [ "(" identifier ")" ] "=>" Block .
```

対象式は列挙型 `E` でなければならない。実行時には対象式のバリアントに一致するアームのブロックを実行する。

- ペイロード型 `P` を持つバリアントには `(` `identifier` `)` を指定しなければならない（ブランク識別子 `_` を指定した場合は値を束縛しない）。
- ペイロードを持たないバリアントには `(` `identifier` `)` を指定できない。
- **網羅性規則**: `match` 文は対象式の列挙型 `E` に属するすべてのバリアントをちょうど 1 回ずつアームとして含まなければならない。バリアントの欠落または重複はコンパイル時エラーである。

### 呼び出し文

```ebnf
CallStmt = PrimaryExpr .
```

呼び出し文の式は関数または操作の呼び出しでなければならない。

### `return` 文

```ebnf
ReturnStmt = "return" [ Expression ] .
```

`return` 文は現在の関数の実行を終了し、呼び出し元に制御を戻す。

- 戻り値のある関数では、戻り値の型と互換な型の式を 1 つ指定しなければならない。
- 戻り値のない関数では、式を省略しなければならない。

### 終了文

次のいずれかを**終了文**とする。

- `return` 文。
- `else` 節を持ち、`if` 側と `else` 側の双方が終了文で終わる `if` 文。
- すべてのアームが終了文で終わる `match` 文。
- 本体が終了文で終わる `arena` 文。

戻り値のある関数の本体は終了文で終わらなければならない。戻り値のない関数では、本体の末尾に達すると呼び出し元に制御が戻る。

## ファイル・モジュールとプログラムの実行

プログラムは、入口関数を定義するメインのソースファイル（`.bt`）、プラットフォームファイル（`.bp`）、および任意のモジュール（ヘッダ `.bh` とその実装 `.bt` または `.bt/*.bt`）で構成する。

```ebnf
SourceFile     = [ PlatformClause newline ] { UseDecl newline } { SourceDecl newline } .
HeaderFile     = [ PlatformClause newline ] { UseDecl newline } { HeaderDecl newline } .
SourceDecl     = RefinedTypeDecl | StructDecl | EnumDecl | FunctionDecl | MethodDecl .
HeaderDecl     = RefinedTypeDecl | StructDecl | EnumDecl | FuncSigDecl | MethodSigDecl .
FuncSigDecl    = "fn" identifier Signature [ newline ContractList ] .
PlatformClause = "platform" PlatformName .
PlatformName   = identifier .
UseDecl        = "use" identifier [ "as" identifier ] .
PlatformFile   = { PlatformDecl newline } .
PlatformDecl   = OpaqueTypeDecl | EffectDecl | RefinedTypeDecl | StructDecl | EnumDecl | EntryDecl | OperationDecl .
```

### モジュール（`.bh` / `.bt` / `use`）

- **公開インターフェース（`.bh`）**: モジュール `a` の公開する型（`type` 精緻型・`struct`・`enum`）および公開関数シグネチャ（`fn`、契約 `requires`/`ensures` を記述可）を `a.bh` に宣言する。`.bh` に宣言されたもののみが外部モジュールから参照できる。
- **モジュール実装（`a.bt` または `a.bt/*.bt`）**: `a.bh` に宣言されたすべての `fn` は、同じ場所にある単一ファイル `a.bt` またはディレクトリ `a.bt/` 配下の `*.bt` ファイル群（モジュール内で連結された 1 つの単位とみなす）で定義されなければならない。`a.bt`（または `a.bt/*.bt`）内にのみ定義された型・関数はそのモジュール内部の非公開宣言となる。
- **`use` のスコープ**: `use mod`（または別名付き `use mod as alias`）は**ファイル単位**で有効である。`a.bt/*.bt` 内の各ファイルはそれぞれ必要な `use` を記述する。
- **修飾参照**: `use` したモジュールの型・列挙バリアント・関数は、モジュール名（または `as` で付けた別名）を前置して参照する（例: `token.Token`, `t.Kind.Ident`, `lexer.tokenize(src)`）。
- **検索順序と循環禁止**: `use name` は ① 現在のファイルと同じディレクトリ、② 使用中プラットフォームの `modules/` ディレクトリ、の順に `name.bh` を探す。モジュールの循環 `use` はコンパイル時エラーである。
- **`platform` 節**: メインのソースファイルには先頭に `platform` 節が必須である。モジュールの `.bh` / `.bt` は、プラットフォームの型を参照したい場合に限り `platform` 節を記述できる（省略した場合はプラットフォーム非依存の純粋モジュール）。

実行の制御権はプラットフォームにある。プラットフォームは入口関数を呼び出すたびに既定のアリーナおよび実引数を用意し、関数が戻ると制御を受け取る。入口関数の呼び出し条件、順序、回数、引数と戻り値の意味、およびプログラムの終了条件はすべてプラットフォームが定める。

## 未決事項

- 同じ対象を指す複数の `mut T*` / `mut T[]` がある場合のエイリアシング制約。
- パラメータ付きモジュール（`param T` / `use m(T = X)` による単相化）および純粋 C モジュール（`.ch`）。
- 構造体・列挙型への演算子定義およびスライス型へのメソッド定義（セルフホスティング後に検討）。
