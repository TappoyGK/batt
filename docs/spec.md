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

ソースファイルの開始記号は `SourceFile`、ヘッダファイルの開始記号は `HeaderFile`、プラットフォームファイルの開始記号は `PlatformFile`、エフェクトファイルの開始記号は `EffectFile` である。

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
arena     as        assert    break     continue  effect    else      embed
ensures   entry     enum      false     fn        fnshape   for       if
impl      in        keep      let       match     mut       new       none
opaque    or        param     platform  requires  result    return    sealed
self      smoke     struct    test      trap      true      type      use
where     while
```

### 演算子と区切り記号

次の文字列は演算子および区切り記号を表す。

```text
+   -   *   /   %   !   ==  !=  <   <=  >   >=  &&  ||  |   ?
.   ..< ..= ->  =>  #   =   :   ;   ,   (   )   {   }   [   ]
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

### 文字列リテラルと文字列テンプレート

文字列リテラルには次の 3 種類があり、いずれも `text` 型の値を表す。補間（`#{...}`）を含まないリテラルは静的領域に配置される定数であり、アリーナの寿命に依存しない。補間を含む式は現在のアクティブアリーナ上に結合結果を確保する。

#### 単一行文字列リテラル（`"..."`）

二重引用符で囲んだ文字列であり、改行は含められない。エスケープシーケンスと `#{Expression}` による式の埋め込み（文字列テンプレート）に対応する。

```ebnf
string_lit    = `"` { text_char | string_escape | string_interp } `"` .
text_char     = /* `"`, `\`, CR, LF を除く unicode_char */ .
string_escape = "\" ( "n" | "r" | "t" | `\` | `"` | "#" | "0" ) .
string_interp = "#{" Expression "}" .
```

#### 複数行テンプレート文字列（`"""..."""`）

3 連二重引用符で囲んだ複数行文字列である。単一行文字列と同じエスケープシーケンスおよび `#{Expression}` 埋め込みに対応するが、本文中の単独の `"` や `""` はエスケープ不要である。

- 開始の `"""` の直後は改行（LF または CR LF）でなければならない（同一行にテキストがあると字句エラー）。
- 終了の `"""` は行頭にスペース・水平タブのみを先行させた行に置かなければならない。終了行の直前の改行は文字列に含めない（開始行の直後が終了行なら空文字列 `""`）。
- 終了行の先行空白（スペース・水平タブの並び）を基準インデントとし、空行および空白のみの行を除くすべての本文行はその基準インデントで始まらなければならない（不足・不一致は字句エラー）。各非空行から基準インデントを除去し、空白のみの行は空行 `""` とする。
- 埋め込まれた `#{Expression}` の評価結果に対してはインデント調整を行わない。

#### 複数行生文字列（`'''...'''`）

3 連単一引用符で囲んだ複数行の生文字列である。エスケープシーケンスおよび `#{...}` 埋め込みは一切解釈されず、単独の `'` や `''` も文字通り扱われる。開始直後の改行必須・終了行基準のインデント除去・終了直前改行の除外規則は `"""..."""` と同一である。

#### 文字列テンプレートの型規則

`#{expr}` 内の式は文字列化されて結合される。

- `text`、`i64`、`u8`、`bool`、`u8[]`、`mut u8[]` は組み込みの `to_text()` によりそのまま埋め込める。
- 構造体型・列挙型は、`fn T.to_text() -> text` メソッドが定義されていれば埋め込める（未定義の場合はコンパイル時エラー）。
- ポインタ型（`T*` / `mut T*`）は直接埋め込めない（必要に応じて `#{*p}` や `#{p->to_text()}` と記述する）。
- 契約（`requires` / `ensures` / `where`）内では文字列補間を使用できない（コンパイル時エラー）。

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

- `bool`: 真偽値（`true` または `false`）の型。次の組み込み操作を持つ。
  - `bool.to_text() -> text`: `"true"` または `"false"` を返す。
- `u8`: 8 ビット符号なし整数型（`0` … `255`）。次の組み込み操作を持つ。
  - `u8.to_i64() -> i64`: `i64` 型へ変換した値を返す。
  - `u8.to_text() -> text`: 10 進数表記の `text` を返す。
- `i64`: 64 ビット符号付き整数型（`-2^63` … `2^63 - 1`）。次の組み込み操作を持つ。
  - `i64.to_u8() -> u8`: `u8` 型へ変換した値を返す（検証時に `0 <= self && self <= 255` を検査する）。
  - `i64.to_text() -> text`: 10 進数表記の `text` を返す。
- `text`: UTF-8 で符号化された不変な文字列の型。次の組み込み操作を持つ。
  - `text.len() -> i64`: 文字列のバイト長を返す。
  - `text.is_empty() -> bool`: 長さが 0 であれば `true` を返す。
  - `text.byte(index: i64) -> u8`: `index` 番目のバイトを返す（`0 <= index < self.len()` でなければならない）。
  - `text.eq(other: text) -> bool`: バイト列が一致すれば `true` を返す。
  - `text.starts_with(prefix: text) -> bool`: `prefix` で始まれば `true` を返す。
  - `text.ends_with(suffix: text) -> bool`: `suffix` で終われば `true` を返す。
  - `text.contains(sub: text) -> bool`: 部分文字列 `sub` を含めば `true` を返す（空文字列は常に `true`）。
  - `text.index_of(sub: text) -> i64 or none`: `sub` が最初に現れるバイト位置を返す（見つからなければ `none`、空文字列は `0`）。
  - `text.last_index_of(sub: text) -> i64 or none`: `sub` が最後に現れるバイト位置を返す（見つからなければ `none`、空文字列は `self.len()`）。
  - `text.index_byte(b: u8) -> i64 or none`: バイト `b` が最初に現れる位置を返す（見つからなければ `none`）。
  - `text.last_index_byte(b: u8) -> i64 or none`: バイト `b` が最後に現れる位置を返す（見つからなければ `none`）。
  - `text.concat(other: text) -> text`: 現在のアクティブアリーナ上に `self` と `other` を連結した新しい `text` を確保して返す。
  - `text.to_text() -> text`: 自身をそのまま返す。

また、エフェクト型および定義モジュール外からの `opaque` / `sealed` 型を除くすべての型（組み込み型、構造体、列挙型、スライス、およびそれらへのポインタ `p->inspect()`）には、デバッグ・表示用の文字列表現を返す予約組み込み操作 `inspect() -> text` が自動提供される。`inspect` は予約メソッド名であり、ユーザー定義メソッドとして上書き・定義することはできない（コンパイル時エラー）。

### エフェクト型

エフェクト定義ファイル（`.effect.bt`）は外界への副作用を表す**エフェクト型**（`effect`）を宣言できる。エフェクト型はエフェクトが宣言した操作を通じてのみ扱う。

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

### 関数型（`fnshape`）

関数型はキャプチャを行わない関数（トップレベル関数または匿名関数）のシグネチャを表す値型であり、`fnshape` 宣言によって名前を付けて定義する。

- 関数型どうし、および関数値（トップレベル関数・モジュール公開関数・匿名関数）と関数型の間では、**構造的互換**（`;` の有無、エフェクト仮引数の型列、純粋仮引数の型列、および戻り値型がすべて一致）によって相互に代入・受け渡しできる（仮引数名の違いは問わない）。
- エフェクト仮引数（`;` の左側）を持つ関数型は、プラットフォーム宣言を持つファイル（`.p.bt` / `.ph.bt`）でのみ宣言・使用できる。
- 関数値は静的コードへのポインタでありアリーナ寿命に依存しない（`keep` では値をそのまま保持し、`.inspect()` は `"<fn>"` を返す）。

### ポインタ型

ポインタ型には読み取り専用と更新可能の 2 種類がある。

- `T*`: 型 `T` の対象を参照する読み取り専用ポインタ型。参照先の更新（`*p = ...` や `p->#op(...)`）はできない。
- `mut T*`: 型 `T` の対象を参照し、その対象を更新できるポインタ型。`T*` と `mut T*` は異なる型である。

`T` がエフェクト型であるとき、`T*` および `mut T*` もエフェクト型として扱う。

### スライス型

スライス型は連続する要素列と長さ（`i64`）の組を表す型であり、読み取り専用と更新可能の 2 種類がある。

- `T[]`: 型 `T` の要素列を参照する読み取り専用スライス型。要素の書き換え（`a[i] = ...`）や `#push` / `#pop` はできない。
- `mut T[]`: 型 `T` の要素列を参照し、要素の書き換えおよび固定容量内での追加・末尾削除ができるスライス型。`T[]` と `mut T[]` は異なる型であり、`mut T[]` から `T[]` への暗黙変換が可能である。

スライス（`T[]`・`mut T[]`）はアリーナ上のヘッダ（要素領域の先頭・使用量 `len`・確保量 `cap`）を指すポインタとして振る舞う。そのため変数代入や関数引数渡しで同じスライスを参照し合い、`mut T[]` への追加・削除は同一スライスを参照する読み取り専用ビュー `T[]` からも一貫して観測される。

エフェクト型をスライスの要素型にすることはできない。すべてのスライス型は次の組み込み操作を持つ。

- `len() -> i64`: 現在の使用量（要素数）を返す。
- `cap() -> i64`: 確保量（固定容量）を返す。
- `is_empty() -> bool`: 要素数が 0 であれば `true` を返す。
- `first() -> T or none`: 先頭要素を返す（空スライスでは `none`）。読み取り専用スライス `T[]` に対しては添字アクセスと同様の読み取り専用ビュー規則が適用される。
- `last() -> T or none`: 末尾要素を返す（空スライスでは `none`）。読み取り専用スライス `T[]` に対しては添字アクセスと同様の読み取り専用ビュー規則が適用される。

さらに `mut T[]` は次の更新操作を持つ（契約内では使用できない）。

- `#push(v: T)`: 末尾に要素 `v` を追加して `len` を 1 増やす。`len < cap` を検査し、超過した場合は実行時に異常終了する（再確保は行わない）。
- `#pop() -> T or none`: 末尾要素を取り出して `len` を 1 減らし、その値を返す（空スライスでは `none`）。

また、`u8[]` および `mut u8[]` は、現在のアクティブアリーナへバイト列をコピーして不変な `text` を生成する組み込み操作 `to_text() -> text` を持つ。

### 型の同一性

2 つの型は、次のいずれかを満たすときに限り同一である。

- 同じ型宣言を指す型名である。
- ともにポインタ型であり、更新可否（`mut` の有無）と参照先の型が同一である。
- ともにスライス型であり、更新可否（`mut` の有無）と要素型が同一である。

式・引数・戻り値において暗黙の型変換は行わない。ただし、次の 5 つは許容する。

- 整数リテラルは文脈から `u8` または `i64`（またはそれらを基底型とする精緻型）が期待される位置ではその型として扱い、文脈がない場合は `i64` 型とする（値はその型の表現範囲内でなければならない）。
- 精緻型とその基底型（および同じ根本基底型を持つ精緻型どうし）は式・代入・フィールド初期化・引数・戻り値において相互に受け渡しできる（受け入れ先が精緻型の場合は検証時に `where` 述語を検査する）。
- `mut T*` は読み取り専用の `T*` を期待する位置へ渡すことができる（逆の `T*` → `mut T*` は不可）。
- `mut T[]` は読み取り専用の `T[]` を期待する位置へ渡すことができる（逆の `T[]` → `mut T[]` は不可）。
- 関数型（`fnshape`）および関数値は、シグネチャ（`;` の有無・仮引数型列・戻り値型）が一致する任意の関数型へ相互に渡すことができる。

入口関数のシグネチャ照合では型宣言および `mut` の有無の完全一致を要求する。

## ブロック

ブロックは波括弧で囲んだ文の並びである。

```ebnf
Block         = "{" [ newline ] [ StatementList [ newline ] ] "}" .
StatementList = Statement { newline Statement } .
```

明示的なブロックに加え、次の暗黙のブロックが存在する。

1. **ユニバースブロック**: 組み込み型（`bool`, `u8`, `i64`, `text`）が宣言される。
2. **プラットフォーム・エフェクトブロック**: プラットフォームファイル（`.platform.bt`）およびそれが `use` するエフェクトファイル（`.effect.bt`）内のすべてのトップレベル宣言が属する。
3. **ファイルブロック**: ソースファイル内のすべてのトップレベル宣言が属する。
4. **関数ブロック**: 各関数の仮引数と本体が属する。

`if`・`else`・`while`・`match`・`arena` の各本体はそれぞれ独立したブロックを作る。

## 宣言とスコープ

宣言は識別子を型、フィールド、列挙子、関数、操作、仮引数またはローカル変数に結び付ける。同一ブロック内で同じ識別子を重複して宣言することはできない。

各宣言のスコープは次の通りである。

- ユニバースブロック、プラットフォームブロックおよびファイルブロックの宣言は、宣言の順序にかかわらずソースファイル全体で有効である。
- 仮引数のスコープはその関数の本体である。
- ローカル変数のスコープは `let` 文（および `let ... else` 文）の直後から、その宣言を含むブロックの末尾までである。
- `match` アームおよび `if let` で束縛されたペイロード変数のスコープは、それぞれのアーム本体または `if let` の本体ブロックである。
- 列挙子、構造体フィールドおよび操作の識別子は、それぞれが属する型の名前空間に属する。
- 入口関数の宣言とソースファイル側の関数定義は同一の関数を指す。

### ブランク識別子

単独の下線 `_` は**ブランク識別子**である。仮引数名、`let _ = expr`（または `let _: T = expr`）による値の明示的破棄、`for` の不要なループ変数、および `match` / `if let` / `let ... else` のペイロード束縛名として指定できるが、名前を束縛せず、式の中で参照することはできない。同一ブロック内で `_` を複数回使用しても重複宣言にはならない。`let mut _ = ...` および戻り値のない式に対する `let _ = ...` はコンパイル時エラーである。

### エフェクト型・精緻型の宣言

```ebnf
EffectDecl      = "effect" TypeName .
RefinedTypeDecl = "type" TypeName "=" TypeName "where" Expression .
```

- `effect E` はエフェクト型 `E` を宣言する（エフェクトファイル `.effect.bt` のみ）。
- `type R = Base where Cond` は基底型 `Base` に述語 `Cond` を課した精緻型 `R` を宣言する（エフェクトファイル・ヘッダファイル・ソースファイルで宣言できる）。`Base` は組み込み型、構造体型、列挙型または別の精緻型でなければならない（エフェクト型および `opaque` 型は不可）。`Cond` は `bool` 型の純粋式であり、対象の値自身を専用名 `self`（型 `Base`）で参照できる。

```batt
type LineCount = i64 where self >= 0
```

### 関数型の宣言（`fnshape`）

```ebnf
FnShapeDecl = "fnshape" TypeName Signature .
```

`fnshape` 宣言はエフェクトファイル（`.effect.bt`）、ヘッダファイル（`.h.bt` / `.ph.bt`）およびソースファイル（`.bt` / `.p.bt`）で記述できる。通常の `fn` 宣言と同様に仮引数名は必須であり、パラメータ化モジュールの型パラメータも参照できる。`.effect.bt` で宣言した `fnshape` は生成される C ヘッダへ関数ポインタ `typedef` として出力され、C 実装から直接呼び出せる。

```batt
fnshape Cmp(a: i64, b: i64) -> i64
fnshape Logger(cli: mut cli.Cli*; msg: text)
```

### 構造体型の宣言

```ebnf
StructDecl       = [ "impl" ] "struct" TypeName "{" [ newline ] FieldList [ "," ] [ newline ] "}" .
HeaderStructDecl = "opaque" "struct" TypeName
                 | [ "sealed" ] "struct" TypeName "{" [ newline ] FieldList [ "," ] [ newline ] "}" .
FieldList        = FieldDecl { "," [ newline ] FieldDecl } .
FieldDecl        = identifier ":" Type .
```

構造体型の宣言はエフェクトファイル・ヘッダファイル・ソースファイルで記述できる。同一構造体内でフィールド名を重複させることはできない。ヘッダファイル（`.h.bt` / `.ph.bt`）では公開レベルとして通常の `struct` に加え、`sealed struct` および `opaque struct` を宣言できる。

- **`sealed struct T { ... }`**: レイアウトはヘッダに記述され、外部モジュールから値型・スライス要素・構造体フィールドとして扱えるが、外部からのフィールド読み書き・構造体リテラル構築・`inspect()` はコンパイル時エラーとなる。
- **`opaque struct T`**: ヘッダには型名のみ宣言し、実装側（`.bt` / `.p.bt`）で必ず `impl struct T { ... }` として本体を定義する（欠落・重複・`impl` 欠落、および非公開 `struct` への `impl` 付与はコンパイル時エラー）。定義モジュール外および公開ヘッダのシグネチャではポインタ（`T*` / `mut T*`）越しにのみ扱え、値渡し・スライス化・参照外し `*p`・フィールドアクセス・構造体リテラル構築・`inspect()` はコンパイル時エラーとなる。`keep` は定義モジュールがエクスポートする関数経由で安全に動作する。

### 列挙型の宣言

列挙型も構造体型と同様に、ヘッダファイルで `sealed enum E { ... }` および `opaque enum E`（実装側で `impl enum E { ... }`）を宣言できる。定義モジュール外からのバリアント構築・`match` / `if let` / `let ... else` 分解・`inspect()` はコンパイル時エラーとなる（`opaque enum` はさらにポインタ専用）。

```ebnf
EnumDecl        = [ "impl" ] "enum" TypeName "{" [ newline ] EnumVariantList [ "," ] [ newline ] "}" .
HeaderEnumDecl  = "opaque" "enum" TypeName
                | [ "sealed" ] "enum" TypeName "{" [ newline ] EnumVariantList [ "," ] [ newline ] "}" .
EnumVariantList = EnumVariant { "," [ newline ] EnumVariant } .
EnumVariant     = identifier [ "(" Type ")" | "=" decimal_lit ] .
```

列挙型の宣言はエフェクトファイル・ヘッダファイル・ソースファイルで記述できる。

- 整数列挙型では、各バリアントに 0 以上 2147483647 以下の整数値を割り当て、同一列挙型内で値を重複させることはできない。
- タグ付き列挙型では、各バリアントに 0 個または 1 個のペイロード型を指定する。

### 関数の宣言

```ebnf
FunctionDecl   = [ "impl" ] "fn" identifier Signature [ newline ContractList ] [ newline ] Block .
Signature      = Parameters [ "->" Type [ "or" "none" ] ] .
Parameters     = "(" [ EffectParams ";" [ ParameterList ] | ParameterList ] ")" .
EffectParams   = ParameterList .
ParameterList  = Parameter { "," Parameter } .
Parameter      = identifier ":" Type .
ContractList   = ContractClause { newline ContractClause } .
ContractClause = ( "requires" | "ensures" ) Expression .
```

シグネチャは仮引数の型の並び（`;` による区切りの有無を含む）と、戻り値の有無およびその型（`-> Type` または `-> Type or none`）からなる。`-> Type` を省略した関数は値を返さない。

**欠損あり戻り値（`-> Type or none`）**:
関数・メソッド・エフェクト操作・`fnshape`・匿名関数のシグネチャでは、`-> Type or none` によって「型 `Type` の値、または値なし（`none`）」を返す戻り値形式を宣言できる。`Type or none` は**型ではない**ため、変数型・構造体フィールド型・仮引数型・ポインタ／スライスの要素型としては記述できない。呼び出し側は戻り値をそのまま式として使うことはできず、必ず呼び出し箇所で次のいずれかの構文によって即時解決しなければならない（未処理のまま使用・破棄・無視するとコンパイル時エラー）。

- `let [mut] x [: T] = expr else { ... }`: 値がなければ発散する `else` ブロックを実行する。
- `let [mut] x [: T] = expr?`: 値がなければ外側関数（`-> U or none` でなければならない）から `return none` で早期返却する。
- `if let x = expr { ... } [else ...]`: 値があるときのみ `x` を束縛して本体を実行する。
- `expr or default_expr`: 値があればその値（型 `T`）を返し、なければ `default_expr` を短絡評価する。
- `return expr`: 外側関数も `-> T or none` の場合、末尾委譲としてそのまま返却できる。

`-> Type or none` の関数に `ensures` 契約がある場合、`ensures` 内の `result` の型は `Type` であり、`ensures` は値を返す `return expr` 時にのみ検査され、`return none` 時は評価されない。

仮引数リストは `;` によって前半のエフェクト仮引数と後半の純粋な仮引数に分離する。`;` がない場合はエフェクトを持たない純粋関数である。

- `;` の左側（`EffectParams`）にはエフェクト型のみ指定できる。
- `;` の右側および `;` のない仮引数リストにはエフェクト型を指定できない。
- ブランク識別子 `_` 以外のエフェクト仮引数は、関数本体内で 1 回以上使用されなければならない（その仮引数に対する操作の呼び出し、または別の呼び出しにおけるエフェクト実引数としての受け渡し）。未使用のエフェクト仮引数はコンパイル時エラーである。

### 契約（`requires` / `ensures`）

関数、入口関数および操作の宣言には、シグネチャに続けて事前条件（`requires`）および事後条件（`ensures`）を記述できる。

- 各条件式は `bool` 型でなければならず、**純粋式**のみ記述できる（エフェクト型の操作および `;` を持つ関数の呼び出しは不可）。
- `requires` の式ではその宣言の仮引数を参照できる。`result` は参照できない。
- `ensures` の式ではその宣言の仮引数に加え、戻り値のある宣言では専用名 `result`（戻り値の型）を参照できる。戻り値のない宣言で `result` を参照するとコンパイル時エラーである。
- 関数本体や呼び出し側での契約検査は、既定で実行時に評価される（違反時は位置とメッセージを標準エラー出力へ出して `abort()` する）。`--no-contracts`（契約・精緻型のみ無効化）または `--unchecked`（境界・オーバーフロー・ゼロ除算を含む全検査を無効化）で無効化でき、無効化時は単に検査を行わない。

### 入口関数の宣言

```ebnf
EntryDecl = "entry" "fn" identifier Signature [ newline ContractList ] .
```

プラットフォームは `entry` 宣言によって、実行時に呼び出す入口関数を定める。ソースファイルは各 `entry` 宣言に対し、`impl` を前置した同じ名前とシグネチャを持つ関数（`impl fn ...`）をちょうど 1 個定義しなければならない。`impl` の欠落、入口関数ではない関数・メソッドへの `impl` の付与、定義の欠落、重複、またはシグネチャの不一致はコンパイル時エラーである。`entry` 宣言に記述された契約は、対応するソース側の入口関数定義に適用される。

シグネチャの一致に仮引数名は影響しない。

### エフェクト操作の宣言

```ebnf
OperationDecl = "fn" TypeName "." [ "#" ] identifier Signature [ newline ContractList ] .
```

エフェクトファイル（`.effect.bt`）内で宣言される操作は、`effect` 型に対してのみ定義でき、すべてエフェクトパッケージの C23 実装が提供する。対象となる実体は仮引数リストに含めない。同一の型に対して、`#` の有無のみが異なる同名の操作（`T.f` と `T.#f`）を重複して宣言することはできない。

- `fn T.f(...)`: 対象を更新しない操作を宣言する。
- `fn T.#f(...)`: 型 `T` の実体を更新対象とする操作を宣言する。

### 構造体・列挙型のメソッド宣言

```ebnf
MethodDecl    = [ "impl" ] "fn" TypeName "." [ "#" ] identifier Signature [ newline ContractList ] [ newline ] Block .
MethodSigDecl = "fn" TypeName "." [ "#" ] identifier Signature [ newline ContractList ] .
```

ソースファイル（`.bt` / `.p.bt`）およびヘッダファイル（`.h.bt` / `.ph.bt`）では、同一モジュール（または同一ファイル）で宣言された構造体型・列挙型 `T` に対してメソッドを定義・公開できる。同一の型に対して `#` の有無のみが異なる同名のメソッド、およびフィールド名と同名のメソッドは宣言できない。

- メソッド本体および契約（`requires` / `ensures`）内では、レシーバを専用名 `self` で参照する。
- 非更新メソッド（`fn T.f(...)`）では `self` の型は `T*`（読み取り専用）、更新メソッド（`fn T.#f(...)`）では `self` の型は `mut T*`（更新可能）である。
- 呼び出し規則（`.` / `->` および `#` の一致）はプラットフォーム操作と同一である。

## 式

式はオペランドに演算子や関数を適用して値の計算または対象の参照を表す。

```ebnf
Expression     = OrElseExpr .
OrElseExpr     = BinaryExpr [ "or" OrElseExpr ] .
BinaryExpr     = UnaryExpr | BinaryExpr binary_op BinaryExpr .
UnaryExpr      = PrimaryExpr | unary_op UnaryExpr | NewExpr | KeepExpr .
NewExpr        = "new" ( "[" [ ExpressionList | [ Expression ] ";" Expression ] "]" | Expression ) .
ExpressionList = Expression { "," Expression } [ "," ] .
KeepExpr       = "keep" Expression .
PrimaryExpr    = Operand
               | PrimaryExpr Selector
               | PrimaryExpr Arguments
               | PrimaryExpr IndexOrSlice .
IndexOrSlice   = "[" ( Expression | [ Expression ] ":" [ Expression ] ) "]" .
Operand        = Literal | AnonFnExpr | EmbedExpr | StructLit | identifier | "result" | "self" | "(" Expression ")" .
EmbedExpr      = "embed" string_lit "as" ( "text" | "u8" "[" "]" ) .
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
| 0 | `or`（右結合） | 左辺は `T or none`、右辺は `T`（または `T or none`、短絡評価） | `T`（または `T or none`） |

`/` および `%` の右辺は 0 であってはならない。

### アリーナ確保（`new` 式）

`new` 式は現在のアクティブアリーナ上に値を確保する。

- **単一値の確保**: `new expr` は `expr`（型 `T`、エフェクト型・ポインタ型・スライス型は不可）をアリーナ上に確保し、文脈が `mut T*` を期待する場合は `mut T*` 型、それ以外の場合は `T*` 型の非 NULL ポインタを返す。
- **要素列によるスライス確保**: `new [e1, e2, ...]` は各要素をアリーナ上に連続確保し（`len == cap`）、文脈が `mut T[]` を期待する場合は `mut T[]` 型、それ以外の場合は `T[]` 型を返す。
- **長さ指定によるスライス確保**: `new [init; len]` は長さ `len`（`i64`、検証時に `len >= 0` を検査）の領域をアリーナ上に確保し、全要素を `init` で初期化したスライス（`len == cap`）を返す。
- **固定容量の空スライス確保**: `new [; cap]` は確保量 `cap`（`i64`、検証時に `cap >= 0` を検査）・使用量 `len == 0` の `mut T[]` スライスをアリーナ上に確保する。要素領域はゼロ初期化され、使用済み範囲 `0..<len` 以外からの読み出しは境界検査で禁止される。`mut T[]` 型が定まる文脈でのみ使用できる。
- **空スライス**: `new []` は `len == 0, cap == 0` のスライスを返す。要素型が定まる文脈（型注釈・引数・戻り値等）でのみ使用できる。

アリーナ容量を超過した場合は実行時に異常終了し、検証時には容量超過しないことを検査する。

### 親アリーナへの退避（`keep` 式）

`keep expr` は `arena` ブロックの内部でのみ使用できる式である。`expr` の値（ポインタ型、スライス型、`text`、およびそれらを含む構造体・タグ付き列挙型）のうち、現在の子アリーナ上に確保された対象のみを親アリーナへコピーし、親アリーナ上の値（`expr` と同じ型）として返す。親アリーナや静的領域上のポインタ・スライス・`text` はコピーせずそのまま保持し、子アリーナ内のポインタグラフの共有関係（DAG）および循環参照も同一性を保ったままコピーする。スライスを `keep` するときは元の確保量 `cap` を維持して親アリーナへ退避し、使用済み要素 `0..<len` のみをコピーする（論理的な `cap` を `len` へ切り詰めたい場合は `keep xs[:]` と明示する）。

```batt
fn make_val() -> i64* {
    arena {
        let a: i64* = new 1
        return keep a
    }
}
```

### ファイル埋め込み（`embed` 式）

`embed "path" as text` または `embed "path" as u8[]` は、コンパイル時にパッケージ内の静的ファイルを読み込み、実行バイナリへ埋め込む式である。

- パスは補間を含まない定数文字列リテラルでなければならず、その式を記述したソースファイルが属するパッケージのルート（`batt.toml` があるディレクトリ）からの相対パスとして解決する。
- 先頭の `/`・`\`（絶対パス）および `..` によるパッケージ外参照はコンパイル時エラーである。
- `as text` ではコンパイル時に UTF-8 の妥当性を検証する（不正バイト列はコンパイル時エラー）。`as u8[]` は任意のバイナリ列を読み取り専用スライスとして埋め込む。
- 埋め込まれたデータは静的領域に配置される定数であり、アリーナの寿命に依存しない（`arena` ブロックから `keep` なしで返却できる）。

### 構造体リテラル

`TypeName { field: expr, ... }` は構造体型 `TypeName` の値を構築する。その構造体に属するすべてのフィールドをちょうど 1 回ずつ指定しなければならない。

### 選択

選択は列挙型のバリアント、構造体のフィールド、または型に属する操作を選ぶ。

- **列挙バリアントの選択**: 列挙型 `T` に対して、ペイロードを持たないバリアント `m` は `T.m` で型 `T` の値を表す。ペイロード型 `P` を持つバリアント `m` は `T.m(expr)` で型 `T` の値を構築する。
- **フィールド選択**: 構造体型 `S` の式 `x` に対して、`x.field` はフィールド `field` の値を表す。`S*` または `mut S*` に対しては `p->field` で `(*p).field` と等価にフィールドを選択できる。読み取り専用のポインタやスライス（`T*` / `T[]`）の先から読んだ値（`p->field`・`*p`・`a[i]`・`match *h` 等）では、`mut T*` / `mut T[]` は読み取り専用（`T*` / `T[]`）になり、内部に `mut` 参照を含む構造体・列挙型を値として取り出すことはできない（コンパイル時エラー）。
- **直接選択（操作）**: 型 `T` の式 `x` に対して、`x.f` は操作 `T.f` を、`x.#f` は操作 `T.#f` を選択する。`x.#f` では `x` が更新可能でなければならない。組み込み型 `text` に対しては `len`・`is_empty`・`byte`・`eq`・`starts_with`・`ends_with`・`contains`・`index_of`・`last_index_of`・`index_byte`・`last_index_byte`・`concat`・`to_text` を選択できる。
- **参照を介する選択**: ポインタ型 `T*` または `mut T*` の式 `p` に対して、`p->f` は `(*p).f` と、`p->#f` は `(*p).#f` と等価である。`p->#f` は `mut T*` にのみ適用でき、`T*` に適用するとコンパイル時エラーである。

宣言と呼び出しで `#` の有無は一致しなければならない。`p->#f()` において更新対象は `*p` であり、`p` 自身の参照先は変わらない。

### 呼び出し

呼び出しは関数、関数値（`fnshape` 型の変数・フィールド・スライス要素・匿名関数等）、選択した操作、またはペイロード付き列挙バリアントに実引数を渡す。実引数リストにおける `;` の有無、および左右それぞれの実引数の個数と型は、対応する仮引数と一致しなければならない。戻り値のない呼び出しは値が必要な位置に記述できない。

### 匿名関数

```ebnf
AnonFnExpr = "fn" Signature Block .
```

匿名関数式は、その場でキャプチャなしの関数値を生成する。匿名関数本体は外側のローカル変数や `self` を参照できない（参照するとコンパイル時エラー）。戻り値型を持つ匿名関数は、通常の関数と同様にすべての実行経路が `return` で終端しなければならない。

```batt
let add = fn(a: i64, b: i64) -> i64 { return a + b }
```

**更新引数の `#` 明示**: 対応する仮引数の型が `mut T*`、`mut T[]`、または内部に `mut` 参照を含む構造体・列挙型である実引数には、呼び出し側で `#` を付けなければならない（例: `inc(#a)`、`fill(#buf, 0)`、`mutate_wrap(#b)`、`helper(#cli; "hi")`）。それ以外の仮引数（読み取り専用の `T*`・`T[]` や `mut` 参照を含まない値型）に対応する実引数に `#` を付けるとコンパイル時エラーである。

### 添字アクセスと部分スライス

- **添字アクセス**: `a[i]` はスライス型（`T[]` または `mut T[]`）の式 `a` と `i64` 型の式 `i` に対し、`i` 番目の要素（型 `T`）を返す。検証時に `0 <= i && i < a.len()` を検査する。
- **部分スライス**: `a[s:e]`・`a[:e]`・`a[s:]`・`a[:]` はスライス型（`T[]`・`mut T[]`）または `text` 型の式 `a` に対し、半開区間 `[s, e)` のビュー（`a` と同じ型）を返す。`s` を省略した場合は `0`、`e` を省略した場合は `a.len()` とみなす。`s`・`e` は `i64` 型でなければならず、検証時に `0 <= s && s <= e && e <= a.len()` を検査する。スライスに対する部分スライスは現在のアクティブアリーナ上にヘッダを確保し、要素領域は元スライスと共有しつつ確保量を `cap == e - s` に固定する（部分スライスへの `#push` で切り出し範囲外を上書きすることはできない）。なお、スライスに対する部分スライスは契約（`requires` / `ensures` / `where`）内では使用できない（`text` に対する部分スライスは使用可能）。

### 単項演算子

- `*p`: 参照外し。`p` の型が `T*` または `mut T*` のとき、`p` が参照する型 `T` の対象を表す（複製は行われない）。`p` が `mut T*` のとき `*p` は更新可能、`T*` のとき読み取り専用である。ポインタ型以外の式に `*` は適用できない。
- `-x`: 符号反転。`x` の型は `i64` でなければならない。
- `!x`: 論理否定。`x` の型は `bool` でなければならない。

選択（`.`、`->`）および呼び出しは単項演算子より強く結合する。したがって `*p->f()` は `*(p->f())` を意味する。

## 文

文は実行の制御を表す。ブロック内の文は記述順に実行される。

```ebnf
Statement = LetStmt | LetElseStmt | AssignStmt | IfStmt | WhileStmt | ForStmt | MatchStmt | ArenaStmt | BreakStmt | ContinueStmt | CallStmt | ReturnStmt | AssertStmt .
```

### 変数宣言（`let` 文）

```ebnf
LetStmt = "let" [ "mut" ] identifier [ ":" Type ] "=" Expression .
```

ローカル変数を宣言し、右辺の式の値で初期化する。型注釈を省略した場合は初期化式の型から推論する。型注釈がある場合は初期化式の型と互換でなければならない。`mut` を付けた変数は代入文で値を更新できる。エフェクト型はローカル変数に束縛できない。

### パターン分解宣言（`let ... else` / `?` 伝播文）

```ebnf
LetElseStmt = "let" MatchPattern "=" Expression
              ( "else" ( Block | "{" [ newline ] MatchArm { newline MatchArm } [ newline ] "}" )
              | "?" [ "else" "{" [ newline ] MatchArm { newline MatchArm } [ newline ] "}" ] )
            | "let" [ "mut" ] identifier [ ":" Type ] "=" Expression ( "else" Block | "?" ) .
```

列挙型の式を単一パターン `MatchPattern` で照合し、一致した場合はペイロード変数を後続の同一ブロックへ束縛する。一致しなかった場合は `else` 側または `?` による早期 `return` を実行する。

- **ブロック形式（`else { ... }`）**: 不一致時にブロックを実行する。ブロックは必ず発散（`return`・`break`・`continue` 等で後続の文へ進まないこと）しなければならない。
- **分岐腕形式（`else { Arm ... }`）**: マッチ対象以外の残りすべてのバリアントを網羅的に記述する（対象バリアントの再掲や重複、網羅漏れはコンパイル時エラー）。すべての腕が発散しなければならない。
- **エラー伝播形式（`?` および `? else { Arm ... }`）**:
  - `MatchPattern` および任意の `else` 分岐腕（指定する場合はアーム形式のみ・`_` 不可）で処理されなかった残りの全バリアントを、外側関数（または匿名関数）の戻り値列挙型 `Ret` としてそのまま `return` する。
  - 式の型と `Ret` が同じ列挙型であれば値をそのまま返し、異なる列挙型であれば残り各バリアントが `Ret` に同名かつ互換なペイロード型（または共にペイロードなし）で存在しなければならない。1 つでも欠けている場合や、残りバリアントが 0 個で `?` が到達不能な場合、あるいは `Ret` が列挙型でない・外部モジュールの `opaque` / `sealed` 列挙型である場合はコンパイル時エラーとなる。
  - `arena` 内でアリーナ寿命を持つペイロードを `keep` せずに外へ伝播しようとした場合はコンパイル時エラーとなる。早期 `return` 時は通常の `return` 文と同様に `ensures` 事後条件およびアリーナ解放が適用される。

- **欠損あり戻り値形式（`let [mut] x [: T] = expr else { ... }` / `let [mut] x [: T] = expr?`）**: `-> T or none` を返す式を受け取り、値があれば変数 `x`（`_` 指定時は破棄）へ束縛する。`none` の場合、`else { ... }` 形式では発散するブロックを実行し、`?` 形式では外側関数（`-> U or none` でなければならない）から `return none` で早期返却する。

### 代入文

```ebnf
AssignStmt   = AssignTarget "=" Expression .
AssignTarget = "*" UnaryExpr
             | PrimaryExpr .
```

`AssignTarget` は更新可能な左辺値（`let mut` 変数、更新可能構造体フィールド `x.f`、更新可能ポインタ先の参照外し `*p` やフィールド `p->f`、更新可能スライス要素 `a[i]`、およびそれらの連鎖 `dag.a->v`・`a[i].f`・`p->a->b` 等）でなければならない。不変変数・仮引数・読み取り専用ポインタ／スライス、および定義モジュール外の `opaque` / `sealed` 型フィールドへの代入はコンパイル時エラーである。

### `if` 文・`if let` 文

```ebnf
IfStmt = "if" ( Expression | "let" ( MatchPattern | identifier ) "=" Expression ) Block [ "else" ( IfStmt | Block ) ] .
```

- 通常の `if` 文では条件式は `bool` 型でなければならない。条件式が `true` なら直後のブロックを、`false` なら `else` 節があればそれを実行する。
- `if let Pattern = expr { ... }`（および `else if let ...`）では列挙型の式 `expr` が `Pattern` に一致したときにペイロード変数を束縛して直後のブロックを実行し、一致しなければ `else` 節があればそれを実行する。
- `if let x = expr { ... }`（および `else if let ...`）では `-> T or none` の式 `expr` が値を持つときに `x`（`_` 指定時は破棄）を束縛して直後のブロックを実行し、`none` であれば `else` 節があればそれを実行する。

### `while` 文

```ebnf
WhileStmt = "while" Expression [ newline ] Block .
```

条件式は `bool` 型でなければならない。条件式が `true` であるあいだブロックを繰り返し実行する。

### `for` 文

```ebnf
ForStmt = "for" identifier [ "," identifier ] "in" ForIter [ newline ] Block .
ForIter = Expression [ ( "..<" | "..=" ) Expression ] .
```

スライス（`T[]` / `mut T[]`）、`text`（`u8` バイト列）、または `i64` 整数レンジを反復走査する。

- **レンジ走査**: `for i in start..<end`（半開区間 `[start, end)`）および `for i in start..=end`（閉区間 `[start, end]`）。両端は `i64` 型でなければならず、ループ開始前に 1 回だけ評価される。`start >= end`（`..<`）または `start > end`（`..=`）の場合は 0 回実行する。レンジ走査ではループ変数は 1 個のみ指定できる。
- **スライス／`text` 走査**: `for x in xs` またはインデックス付きの `for i, x in xs`（`i` は `i64` 型、不要な側はブランク識別子 `_` を指定可）。スライス要素は値として取り出され、読み取り専用スライス `T[]` には既存の深い不変性規則が適用される。`text` の要素型は `u8` である。
- **ループ変数**: ループ変数は不変であり、本体内で再代入できない。`break`・`continue` の対象となる。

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

`break` 文は最も内側の `while` または `for` ループを終了し、`continue` 文は次の反復へ移る。ループの外側に記述するとコンパイル時エラーである。

### `match` 文

```ebnf
MatchStmt    = "match" Expression "{" [ newline ] MatchArm { newline MatchArm } [ newline ] "}" .
MatchArm     = ( "_" | MatchPattern { "|" MatchPattern } ) "=>" Block .
MatchPattern = TypeRef "." identifier [ "(" identifier ")" ] .
```

対象式は列挙型 `E` でなければならない。実行時には対象式のバリアントに一致するアームのブロックを実行する。

- ペイロード型 `P` を持つバリアントには `(` `identifier` `)` を指定しなければならない（ブランク識別子 `_` を指定した場合は値を束縛しない）。
- ペイロードを持たないバリアントには `(` `identifier` `)` を指定できない。
- **OR パターン（`|`）**: 複数のバリアントを 1 つのアームへまとめられる。OR パターン内ではペイロード変数を束縛できない（ペイロード付きバリアントには `(_)` のみ指定可）。
- **ワイルドカード（`_`）**: 残りの未出現バリアントをすべて受ける。最後のアームにのみ記述でき、すべてのバリアントが既に網羅済みで到達不能になる場合はコンパイル時エラーである。
- **網羅性規則**: `match` 文は（ワイルドカードを含めて）対象式の列挙型 `E` に属するすべてのバリアントをちょうど 1 回ずつカバーしなければならない。バリアントの欠落または重複はコンパイル時エラーである。

### 呼び出し文

```ebnf
CallStmt = PrimaryExpr .
```

呼び出し文の式は、**戻り値を持たない**関数・メソッド・操作の呼び出しでなければならない。種類を問わず（純粋関数・更新メソッド・エフェクト操作のいずれも）、戻り値のある呼び出しをそのまま文として書いて戻り値を暗黙に無視することはコンパイル時エラーである。戻り値を意図的に捨てる場合は `let _ = expr` を用いる。

### `return` 文

```ebnf
ReturnStmt = "return" [ "none" | Expression ] .
```

`return` 文は現在の関数の実行を終了し、呼び出し元に制御を戻す。

- 戻り値のある関数（`-> T`）では、戻り値の型と互換な型の式を 1 つ指定しなければならない。
- 欠損あり戻り値の関数（`-> T or none`）では、`return none`、型 `T` と互換な式、または `-> T or none` を返す式（末尾委譲）を指定できる。
- 戻り値のない関数では、式を省略しなければならない。

### 終了文

次のいずれかを**終了文**とする。

- `return` 文。
- `else` 節を持ち、本体側と `else` 側の双方が終了文で終わる `if` 文・`if let` 文。
- すべてのアームが終了文で終わる `match` 文。
- 本体が終了文で終わる `arena` 文。

戻り値のある関数の本体は終了文で終わらなければならない。戻り値のない関数では、本体の末尾に達すると呼び出し元に制御が戻る。

## ファイル・モジュールとプログラムの実行

プログラムは、入口関数を定義するメインのプラットフォーム対応ソースファイル（`.p.bt`）、プラットフォーム定義ファイル（`.platform.bt`）、エフェクト定義ファイル（`.effect.bt`）、および任意のモジュール（純粋モジュール: `.h.bt` + `.bt` または `.bt/*.bt`、プラットフォーム対応モジュール: `.ph.bt` + `.p.bt` または `.p.bt/*.{p.bt,bt}`）で構成する。すべての Batt ファイルは `.bt` で終わる。

- **純粋ファイル（`.bt` / `.h.bt`）**: `platform` 節を記述できない（記述するとコンパイルエラー）。プラットフォーム・エフェクトの型を一切参照できない。
- **プラットフォーム対応ファイル（`.p.bt` / `.ph.bt`）**: 先頭に `platform <name>` 節が必須であり、プラットフォームが `use` したエフェクトの型を修飾名（例: `cli.Cli`, `fs.ReadResult`）で参照できる。アプリのエントリポイント（`batt.toml` の `[app].entry`）は `.p.bt` でなければならない。
- **エフェクト定義ファイル（`.effect.bt`）**: `kind = "effect"` パッケージに配置し、`effect`・補助型（精緻型 `type` / `fnshape` / `struct` / `enum`）・`effect` 型に対する C 実装操作（`OperationDecl`）・プラットフォーム C 側のみへ露出する `extern C { ... }` ブロックを宣言する。C 実装操作は `effect` 型にのみ宣言できる。
- **プラットフォーム定義ファイル（`.platform.bt`）**: `kind = "platform"` パッケージに配置し、依存するエフェクトパッケージを `use` して `entry fn` のみを宣言する。

```ebnf
SourceFile     = [ PlatformClause newline ] { UseDecl newline } { SourceDecl newline } .
HeaderFile     = [ PlatformClause newline ] { TypeParamDecl newline } { UseDecl newline } { HeaderDecl newline } .
TypeParamDecl  = "param" TypeName .
SourceDecl     = RefinedTypeDecl | FnShapeDecl | StructDecl | EnumDecl | FunctionDecl | MethodDecl | TestDecl .
TestDecl       = ( "test" | "smoke" ) string_lit Block
               | "trap" string_lit "," string_lit Block .
AssertStmt     = "assert" Expression [ "," Expression ] .
HeaderDecl     = RefinedTypeDecl | FnShapeDecl | HeaderStructDecl | HeaderEnumDecl | FuncSigDecl | MethodSigDecl .
FuncSigDecl    = "fn" identifier Signature [ newline ContractList ] .
PlatformClause = "platform" PlatformName .
PlatformName   = identifier .
UseDecl        = "use" [ identifier "." ] identifier [ "(" UseArgList ")" ] [ "as" identifier ] .
UseArgList     = UseArg { "," UseArg } [ "," ] .
UseArg         = identifier "=" Type .
PlatformFile   = { UseDecl newline } { EntryDecl newline } .
EffectFile     = { EffectItem newline } .
EffectItem     = EffectDecl | RefinedTypeDecl | FnShapeDecl | StructDecl | EnumDecl | OperationDecl | ExternCDecl .
ExternCDecl    = "extern" "C" "{" raw_c_code "}" .
```

### パッケージ（`batt.toml`）とモジュール（`.h.bt` / `.bt` / `.ph.bt` / `.p.bt` / `use`）

- **パッケージマニフェスト（`batt.toml`）**: すべてのアプリ（`kind = "app"`）、ライブラリ（`kind = "lib"`）、プラットフォーム（`kind = "platform"`）、およびエフェクト（`kind = "effect"`）は、ルートディレクトリに `batt.toml` を持つ。依存パッケージは `[dependencies.<name>]`（`path = "..."`）で宣言し、アプリは `[app].platform` でプラットフォームを、プラットフォームは `.platform.bt` の `use` と `[dependencies.<eff>]` でエフェクトを解決する。
- **公開インターフェース（`.h.bt` / `.ph.bt`）**: モジュール `a` の公開する型（`type` 精緻型・`struct`・`enum`）および公開関数シグネチャ（`fn`、契約 `requires`/`ensures` を記述可）を `a.h.bt`（純粋）または `a.ph.bt`（プラットフォーム対応）に宣言する。同一ディレクトリに `a.h.bt` と `a.ph.bt` の両方を置くことはできない。ヘッダに宣言されたもののみが外部モジュールから参照できる。
- **モジュール実装（`a.bt` / `a.bt/*.bt` / `a.p.bt` / `a.p.bt/*.{p.bt,bt}`）**: ヘッダに宣言されたすべての `fn`（関数およびメソッド）は、純粋モジュールでは同じ場所にある単一ファイル `a.bt` またはディレクトリ `a.bt/` 配下の純粋 `*.bt` ファイル群、プラットフォーム対応モジュールでは `a.p.bt` または `a.p.bt/` 配下の `*.p.bt`・純粋 `*.bt` ファイル群（`.bt` ファイルは純粋に保たれる）において、必ず `impl` を前置して（`impl fn ...`）定義されなければならない。ヘッダに宣言されていない非公開の関数・メソッドには `impl` を付けることはできず、ヘッダファイル（`.h.bt` / `.ph.bt`）内でも `impl` は記述できない。実装ファイル内にのみ定義された型・関数はそのモジュール内部の非公開宣言となる。
- **`use` のスコープと名前空間**: `use` は**ファイル単位**で有効である。自パッケージ内のモジュールは `use mod`（または `use mod as alias`）、`batt.toml` の `[dependencies.<pkg>]` で宣言した外部パッケージのモジュールはパッケージ名修飾の `use pkg.mod`（または `use pkg.mod as alias`）で参照する。未宣言の外部パッケージ参照およびパッケージ・モジュールの循環依存はコンパイル時エラーである。
- **パラメータ付きモジュール（単相化）**: `.h.bt` / `.ph.bt` の先頭（`platform` 節の後、`use` 宣言の前）に `param T` を 1 個以上宣言したモジュールは、利用側で `use mod(T = Type, ...) [as alias]` のようにすべての型パラメータへ具体型を指定して実体化（単相化）する。型引数の順序は問わない。同一モジュールを異なる型引数で複数回実体化する場合は `as` で別名を付ける。型引数の不足・未知のパラメータ名・重複指定はコンパイル時エラーである。
- **修飾参照**: `use` したモジュールの型・列挙バリアント・関数はモジュール名（または `as` 別名）を前置して参照し、プラットフォームが `use` したエフェクトの型・列挙バリアントは `.p.bt` / `.ph.bt` 内からエフェクト名（または `as` 別名）を前置して参照する（例: `cli.Cli`, `fs.ReadResult.Ok(s)`）。
- **`platform` 節**: `.p.bt` / `.ph.bt` では `platform <name>` の記述が必須であり、アプリの `batt.toml` で指定したプラットフォーム名と一致しなければならない。`.bt` / `.h.bt` では `platform` 節を記述できない。

実行の制御権はプラットフォームにある。プラットフォームは入口関数を呼び出すたびに既定のアリーナおよび実引数を用意し、関数が戻ると制御を受け取る。入口関数の呼び出し条件、順序、回数、引数と戻り値の意味、およびプログラムの終了条件はすべてプラットフォームが定める。

### 単体テスト（`.test.bt` / `test` / `smoke` / `trap` / `assert`）

- **テストファイル（`*.test.bt`）**: パッケージディレクトリ直下および `<pkg>/tests/` 配下の `*.test.bt` ファイルは単体テスト専用であり、通常の `batt build` / `run` / `check` / `emit` からは読み込まれない。`batt test` 実行時のみ自動発見・コンパイル・実行される。`.test.bt` は純粋ファイルであり `platform` 節は記述できない。
- **可視性（ホワイトボックス / ブラックボックス）**:
  - パッケージ直下の `<mod>.test.bt` で、同一ディレクトリに純粋モジュール `<mod>.h.bt`（かつ `param` 宣言なし）が存在する場合、そのファイルは `<mod>` モジュール内部扱い（ホワイトボックステスト）となり、非公開関数・非公開型・`sealed` / `opaque` 型の中身にも直接アクセスできる。
  - それ以外の `*.test.bt`（同名モジュールがないファイル、`param` モジュール向けテスト、`tests/*.test.bt`）は通常の `use` 経由のブラックボックステストとなる。
- **`test` / `smoke` / `trap` / `assert` の静的制約**:
  - `test "名前" { ... }`、`smoke "名前" { ... }`、および `trap "名前", "期待メッセージ" { ... }` は `.test.bt` ファイル内でのみ宣言できる。`trap` の期待メッセージは非空の文字列リテラルでなければならない。
  - `assert cond`（または `assert cond, msg`）は `.test.bt` ファイル内（`test` 本体またはヘルパー関数）でのみ記述できる。`cond` は `bool` 型、`msg` は `text` 型でなければならない。定数リテラル `assert true` は無意味な検証としてコンパイル時エラーとなる。
  - `test` は本体または呼び出す `.test.bt` 内ヘルパー関数に **1 つ以上の `assert` を含むこと** が必須である（`assert` がない場合はコンパイル時エラー）。
  - `smoke` および `trap` は本体・呼び出すヘルパー関数（関数値経由を含む）に **`assert` を一切含まないこと** が必須である。`smoke` は契約違反（`requires` / `ensures` / `where`）や境界エラーで落ちずに完走することを検証し、`trap` は意図したランタイムトラップ（`SIGABRT` 終了かつ `stderr` に期待メッセージが部分一致すること）を検証する。
- **実行モデル**: 各 `test` / `smoke` / `trap` は独立したアリーナおよびプロセス分離（`fork` / `waitpid`）で実行されるため、1 件が `assert` 失敗や契約違反で終了しても残りのテストはすべて実行され、最後に全体の集計が報告される。`trap` は正常終了および `SIGABRT` 以外のシグナル（`SIGSEGV` 等）・メッセージ不一致をすべて FAIL として扱う。

## 未決事項

- 同じ対象を指す複数の `mut T*` / `mut T[]` がある場合のエイリアシング制約。
- `.effect.bt` / `.platform.bt` での `param` 宣言。
- 構造体・列挙型への演算子定義およびスライス型へのメソッド定義。
