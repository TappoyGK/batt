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
letter       = "A" … "Z" | "a" … "z" | "_" .
digit        = "0" … "9" .
```

## 字句要素

### トークン

トークンは識別子、キーワード、リテラル、演算子および区切り記号の 4 種類からなる。トークンは入力の先頭から最長一致で切り出す。例えば `->#` は `->` と `#` の 2 トークンである。

文字列リテラルの外では空白（U+0020）および水平タブ（U+0009）を無視する。

### 行終端

空行および空白と水平タブのみからなる行は無視する。残る各行の末尾にはトークン `newline` を 1 個置く。入力の最終行に改行文字がない場合も同様とする。

```ebnf
newline = /* 空行を除いた各行の終わり */ .
```

### 識別子

識別子はプログラム内の型、関数、仮引数、列挙値、操作およびプラットフォームに名前を付ける。

```ebnf
identifier = letter { letter | digit } .
```

### キーワード

次のキーワードは予約されており、識別子として使用できない。

```text
effect    entry     enum      fn        mut       platform  return    type
```

### 演算子と区切り記号

次の文字列は演算子および区切り記号を表す。

```text
*   .   ->   #   =   :   ;   ,   (   )   {   }
```

### 整数リテラル

整数リテラルは 10 進数の並びであり、列挙値に対応する整数値を表す。

```ebnf
decimal_lit = digit { digit } .
```

### 文字列リテラル

文字列リテラルは二重引用符で囲んだ文字の並びであり、`text` 型の値を表す。二重引用符、バックスラッシュおよび改行を含めることはできない。

```ebnf
string_lit = `"` { text_char } `"` .
text_char  = /* `"` と `\` を除く unicode_char */ .
```

## 型

型は値の集合と、その値に適用できる操作を定める。

```ebnf
Type          = TypeName | ReferenceType .
TypeName      = identifier .
ReferenceType = "mut" TypeName .
```

### 組み込み型

`text` はあらかじめ宣言された、UTF-8 で符号化された不変な文字列の型である。

### 不透明型とエフェクト型

プラットフォームは内部表現を公開しない型として、純粋な**不透明型**（`type`）と外界への副作用を表す**エフェクト型**（`effect`）を宣言できる。いずれもプラットフォームが宣言した操作を通じてのみ扱う。

### 列挙型

列挙型は名前付きの離散値の集合からなる型である。各列挙値には整数値が対応する。

### 参照型

`mut T` は、型 `T` の対象を参照し、その対象を更新できる参照型である。`T` と `mut T` は異なる型である。`T` がエフェクト型であるとき、`mut T` もエフェクト型として扱う。

### 型の同一性

2 つの型は、次のいずれかを満たすときに限り同一である。

- 同じ型宣言を指す型名である。
- ともに参照型であり、参照先の型が同一である。

引数および戻り値において暗黙の型変換は行わない。

## ブロック

ブロックは波括弧で囲んだ文の並びである。

```ebnf
Block         = "{" [ newline ] [ StatementList [ newline ] ] "}" .
StatementList = Statement { newline Statement } .
```

明示的なブロックに加え、次の暗黙のブロックが存在する。

1. **ユニバースブロック**: 組み込みの識別子（`text`）が宣言される。
2. **プラットフォームブロック**: プラットフォームファイル内のすべてのトップレベル宣言が属する。
3. **ファイルブロック**: ソースファイル内のすべての関数宣言が属する。
4. **関数ブロック**: 各関数の仮引数と本体が属する。

## 宣言とスコープ

宣言は識別子を型、列挙値、関数、操作または仮引数に結び付ける。同一ブロック内で同じ識別子を重複して宣言することはできない。

各宣言のスコープは次の通りである。

- ユニバースブロック、プラットフォームブロックおよびファイルブロックの宣言は、宣言の順序にかかわらずソースファイル全体で有効である。
- 仮引数のスコープはその関数の本体である。
- 列挙値および操作の識別子は、それぞれが属する型の名前空間に属する。
- 入口関数の宣言とソースファイル側の関数定義は同一の関数を指す。

### ブランク識別子

単独の下線 `_` は**ブランク識別子**である。仮引数名として指定できるが、名前を束縛せず、式の中で参照することはできない。同一ブロック内で `_` を複数回使用しても重複宣言にはならない。

### 不透明型とエフェクト型の宣言

```ebnf
OpaqueTypeDecl = "type" TypeName .
EffectDecl     = "effect" TypeName .
```

`type T` は純粋な不透明型 `T` を、`effect E` はエフェクト型 `E` を宣言する。

### 列挙型の宣言

```ebnf
EnumDecl       = "enum" TypeName "{" [ newline ] EnumeratorList [ "," ] [ newline ] "}" .
EnumeratorList = Enumerator { "," [ newline ] Enumerator } .
Enumerator     = identifier "=" decimal_lit .
```

列挙型の宣言は型とそれに属する列挙値を定義する。各列挙値には 32 ビット符号付き整数の範囲（0 以上 2147483647 以下）の整数値が対応し、同一の列挙型内で同じ整数値を重複して割り当てることはできない。

```batt
enum Status {
    Ok = 0,
    Err = 1,
}
```

### 関数の宣言

```ebnf
FunctionDecl  = "fn" identifier Signature Block .
Signature     = Parameters [ "->" Type ] .
Parameters    = "(" [ EffectParams ";" [ ParameterList ] | ParameterList ] ")" .
EffectParams  = ParameterList .
ParameterList = Parameter { "," Parameter } .
Parameter     = identifier ":" Type .
```

シグネチャは仮引数の型の並び（`;` による区切りの有無を含む）と、戻り値の有無およびその型からなる。`-> Type` を省略した関数は値を返さない。

仮引数リストは `;` によって前半のエフェクト仮引数と後半の純粋な仮引数に分離する。`;` がない場合はエフェクトを持たない純粋関数である。

- `;` の左側（`EffectParams`）にはエフェクト型のみ指定できる。
- `;` の右側および `;` のない仮引数リストにはエフェクト型を指定できない。
- ブランク識別子 `_` 以外のエフェクト仮引数は、関数本体内で 1 回以上使用されなければならない（その仮引数に対する操作の呼び出し、または別の呼び出しにおけるエフェクト実引数としての受け渡し）。未使用のエフェクト仮引数はコンパイル時エラーである。

### 入口関数の宣言

```ebnf
EntryDecl = "entry" "fn" identifier Signature .
```

プラットフォームは `entry` 宣言によって、実行時に呼び出す入口関数を定める。ソースファイルは各 `entry` 宣言に対し、同じ名前とシグネチャを持つ関数をちょうど 1 個定義しなければならない。定義の欠落、重複、またはシグネチャの不一致はコンパイル時エラーである。

シグネチャの一致に仮引数名は影響しない。例えば、次の宣言に対して仮引数を `q: mut E` や `_: mut E` とする定義は適合し、`q: E` や `;` を欠く定義は適合しない。

```batt
entry fn run(e: mut E;) -> Status
```

### 操作の宣言

```ebnf
OperationDecl = "fn" TypeName "." [ "#" ] identifier Signature .
```

操作は不透明型またはエフェクト型に属する関数である。対象となる実体は仮引数リストに含めない。同一の型に対して、`#` の有無のみが異なる同名の操作（`T.f` と `T.#f`）を重複して宣言することはできない。

- `fn T.f(...)`: 対象を更新しない操作を宣言する。
- `fn T.#f(...)`: 型 `T` の実体を更新対象とする操作を宣言する。

```batt
fn E.name() -> text
fn E.#write(s: text)
```

## 式

式はオペランドに演算子や関数を適用して値の計算または対象の参照を表す。

```ebnf
Expression     = UnaryExpr .
UnaryExpr      = PrimaryExpr | "*" UnaryExpr .
PrimaryExpr    = Operand
               | PrimaryExpr Selector
               | PrimaryExpr Arguments .
Operand        = identifier | string_lit | "(" Expression ")" .
Selector       = ( "." | "->" ) [ "#" ] identifier .
Arguments      = "(" [ EffectArgs ";" [ ExpressionList ] | ExpressionList ] ")" .
EffectArgs     = ExpressionList .
ExpressionList = Expression { "," Expression } .
```

### 選択

選択は列挙型の値または型に属する操作を選ぶ。

- **列挙値の選択**: 列挙型 `T` に対して `T.m` は列挙値 `m`（型 `T`）を表す。
- **直接選択**: 型 `T` の式 `x` に対して、`x.f` は操作 `T.f` を、`x.#f` は操作 `T.#f` を選択する。`x.#f` では `x` が更新可能でなければならない。
- **参照を介する選択**: 型 `mut T` の式 `p` に対して、`p->f` は `(*p).f` と、`p->#f` は `(*p).#f` と等価である。参照型以外の式に `->` は適用できない。

宣言と呼び出しで `#` の有無は一致しなければならない。`p->#f()` において更新対象は `*p` であり、`p` 自身の参照先は変わらない。

### 呼び出し

呼び出しは関数または選択した操作に実引数を渡して実行する。実引数リストにおける `;` の有無、および左右それぞれの実引数の個数と型は、対応する仮引数と一致しなければならない。戻り値のない呼び出しは値が必要な位置に記述できない。

`e` の型が `mut E` であり、`E.#write(s: text)` および `Status.Ok` が宣言されているとき、`e->#write("hello")` と `(*e).#write("hello")` はいずれも正当な呼び出しであり、次の式は型エラーとなる。

| 不適合な式 | 理由 |
| --- | --- |
| `e.#write("x")` | `mut E` に `#write` の宣言がない |
| `e->write("x")` | `E.#write` が要求する `#` がない |
| `e->#write(Status.Ok)` | 引数の型が `text` と一致しない |
| `*e->#write("x")` | 戻り値のない呼び出しに `*` を適用している |

### 単項演算子

単項演算子 `*` は参照外しを行う。式 `p` の型が `mut T` のとき、`*p` は `p` が参照する型 `T` の対象を表す。参照外しによる対象の複製は行われない。参照型以外の式に `*` は適用できない。

選択（`.`、`->`）および呼び出しは単項演算子 `*` より強く結合する。したがって `*p->f()` は `*(p->f())` を意味する。

## 文

文は実行の制御を表す。ブロック内の文は記述順に実行される。

```ebnf
Statement = CallStmt | ReturnStmt .
```

### 呼び出し文

```ebnf
CallStmt = PrimaryExpr .
```

呼び出し文の式は関数または操作の呼び出しでなければならない。

### return 文

```ebnf
ReturnStmt = "return" [ Expression ] .
```

`return` 文は現在の関数の実行を終了し、呼び出し元に制御を戻す。

- 戻り値のある関数では、戻り値の型と同一の型の式を 1 つ指定しなければならない。
- 戻り値のない関数では、式を省略しなければならない。

### 終了文

戻り値のある関数の本体は `return` 文で終わらなければならない。戻り値のない関数では、本体の末尾に達すると呼び出し元に制御が戻る。

## ファイルとプログラムの実行

プログラムはソースファイル（拡張子 `.bt`）とプラットフォームファイル（拡張子 `.bp`）で構成する。

```ebnf
SourceFile     = PlatformClause newline { FunctionDecl newline } .
PlatformClause = "platform" PlatformName .
PlatformName   = identifier .
PlatformFile   = { PlatformDecl newline } .
PlatformDecl   = OpaqueTypeDecl | EffectDecl | EnumDecl | EntryDecl | OperationDecl .
```

ソースファイルは先頭の `platform` 節で使用するプラットフォームを指定する。

実行の制御権はプラットフォームにある。プラットフォームは入口関数を呼び出すたびに実引数を用意し、関数が戻ると制御を受け取る。入口関数の呼び出し条件、順序、回数、引数と戻り値の意味、およびプログラムの終了条件はすべてプラットフォームが定める。

## 未決事項

- 参照の寿命、同一対象を指す複数参照に対する更新制約、および読み取り専用参照の表記。
- 複数のソースファイルからなるプログラムの構成。
