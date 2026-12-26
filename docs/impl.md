# batt 処理系設計

batt の処理系は、batt のソースを C23 に変換する薄いトランスパイラである。
生成したコードのコンパイルには Clang を使う。

型・網羅性・エフェクト分離・ダブルバッファアリーナの寿命をコンパイル時に検査し、契約（`requires` / `ensures`）・精緻型（`where`）・境界検査を薄い C23 の実行時検査（`--unchecked` で無効化可）として実現することを基本方針とする。

## 解析と型検査

1. ソースファイル（`.bt` / `.p.bt`）、ヘッダファイル（`.h.bt` / `.ph.bt`）、プラットフォームファイル（`.platform.bt`）、およびエフェクトファイル（`.effect.bt`）を
   [言語仕様](spec.md) に従って字句解析・構文解析する。
   式と文の深さは合計 100 段までとし、上限を超えると `nested too deeply` または `chain too long` のエラーとする。解析・検査・コード生成は構文木を再帰的に走査するため、スタックを使い切る前に停止する。連鎖は反復で走査するため batt 側のスタックを消費しないが、生成する C コードでは入れ子となり、長すぎると Clang がスタックを使い切る。
   - 文・式・括弧・呼び出しの実引数・前置演算子は、内側が 1 段深くなる。
   - `a + b + c` や `x.f.g` などの連鎖は演算子 4 個で 1 段とする。
   - `else if` の連鎖は 10 個で 1 段とする。
2. 名前を解決し、各 `entry fn` 宣言およびヘッダ宣言と実装側の `impl fn` 定義の対応・シグネチャを照合する（公開・エントリ実装への `impl` 必須、非公開・非エントリへの `impl` 禁止）。
3. 式の型を検査し、操作および `mut T*` 実引数での更新明示（`#`）が一致することを確認する。
   検査は段階（型名 → 型定義 → シグネチャ → 契約 → 関数本体）に分け、各段階を全モジュールおよびメインに対して完了してから次へ進む。実体化したモジュールと、型引数の型を定義したモジュールが互いの型を参照できるためである。
   検査した式は、名前の参照先と型を確定した**型付きの中間表現（Typed IR）** として `CheckedProgram` に残す。C 生成は IR から出力し、名前を引き直さない。`CheckedProgram` は名前の表を持たない。契約（`requires` / `ensures`）、精緻型の `where`、関数本体の式と文は、すべて IR から出力する。
   - 条件は `Condition` で表し、条件なし（`None`）と検査済み（`Typed`）を区別する。`where` の条件は、型の番号で引く表 `predicates` に置く。契約の条件は、関数（`FuncInfo`）、入口関数（`EntryInfo`）、エフェクトの操作（`OpInfo`）の `conds` に、契約を書いた順で置く。
   - `IrCond` は 1 つの条件の式の表（`IrExprs`）と、根の番号を持つ。式は、自身より前の式だけを番号で参照する。関数、型、フィールド、列挙子なども番号で参照する。番号は 1 つの `CheckedProgram` の中でだけ有効である。
   - `IrBody` は 1 つの関数本体であり、式、文、ブロック、変数の表と、一番外側のブロックの番号を持つ。関数の番号で引く表 `bodies` に置く。
     - 文は `StmtId`、ブロックは `BlockId`、本体で宣言した変数は `LocalId` で参照する。ブロックは文の番号を順に持ち、文は、自身より前に記録した文だけからなるブロックを参照する。
     - 変数の参照は、仮引数（`Param`）と、本体の変数（`Local`）を区別する。`LocalId` は宣言ごとに 1 つなので、内側のブロックに同じ名前の変数があっても、どちらを指すかは番号で決まる。
     - 無名関数は、シグネチャと本体を、それを直接含む本体の `anon_fns` に置く。式 `AnonFn` は、その中での番号を持つ。
     - 代入（`Assign`）は、書き込む場所と値を、どちらも式の番号で持つ。場所は、変数（`Local`）、参照外し（`Deref`）、要素（`Index`）、フィールド（`Field`）をつないだ式である。`p->f` は `p` のフィールド、`(*p).f` は `p` を参照外しした値のフィールドであり、どちらも `p` の指す先を書き換える。C 生成は、出力の前に、場所までの経路が更新可能なポインタかスライスを通るか、`mut` の変数から始まることを確かめる。
     - `if let`、`let ... else`、`match` のパターンは、列挙子の番号と、ペイロードを受け取る変数の番号で持つ。`else { ... }` は `_` のアームとして持つ。
     - `?` は、アームが受け取らない値の行き先を持つ。戻り値が別の列挙型なら、残りの列挙子ごとに、返す列挙子の番号を対にして残す。検査器が名前で対応を決めるので、C 生成は宣言の順番に左右されない。
   - 精緻型の検査は、値を置く場所が `IrCheck` として持つ。`None` は検査なし、`Refined` は `where` を確かめる型の番号である。受け取り側の型から、検査器が 1 回だけ決める。`let`、代入、`new`、`#push`、`let ... else`、`?` で変わるペイロードは IR の文や式が、フィールド、ペイロード、仮引数、戻り値は宣言（`FieldInfo`、`VariantInfo`、`ResolvedSig`）が持つ。違反は、値を含む文の位置で報告する。引数の違反は、呼び出し側の位置で報告する。入口関数と匿名関数は自分で引数を検査するので、その宣言の位置で報告する。C 生成は、出力の前に、検査が場所の型と合うことを確かめる。
   - 検査は、値だけを読む。代入先が、変数か、変数の持つポインタの先（`v.x`、`p->x`、`*p`）でないときは、値を一時変数に入れて確かめてから書き込む。代入先の式は、呼び出しや添字があると 2 回動き、フィールドから読んだポインタを通ると、右辺の呼び出しで別の場所を指すことがあるためである。`--no-contracts` で検査を外しても、評価の回数は変わらない。
   - 本体の前後に動く処理は、関数、匿名関数、エフェクト操作ごとに `IrPaths` が持つ。経路は 5 つで、それぞれに `IrStep` を動く順に並べる。C 生成は、この並びを順に出力する。

     | 経路 | いつ | 並び |
     | --- | --- | --- |
     | `call` | 引数を評価したあと、呼び出し側で | 引数の `where`、`requires` |
     | `enter` | 本体の前 | `arena fn` の子アリーナに入る |
     | `value` | `return x` と `?` で値を返すとき | 値を呼び出し側のアリーナへ写す、戻り値の `where`、`ensures`、子アリーナを出る |
     | `no_value` | `return none` と `?` で `none` を返すとき | 子アリーナを出る |
     | `end` | 戻り値のない関数の `return` と本体の末尾 | `ensures`、子アリーナを出る |

     入口関数と匿名関数は、batt の外や関数値から呼ばれるので、`call` の分を `enter` で自分で行う。エフェクト操作は batt の本体を持たないので、`value` と `end` も呼び出し側で行う。`break` と `continue` は本体の中の移動なので、どの経路も通らない。C 生成は、出力の前に、必要な検査が正しい側に決まった順で 1 回ずつ並んでいることと、`arena fn` が子アリーナに入って出ることを確かめる。
   - `new` は、作るものごとに形を分ける。`new x` は `New`、`new [a, b]` は `SliceOf`、`new [x; n]` は `SliceFill`、`new [; n]` は `SliceCap` である。要素の型と更新できるかは、式の型が持つ。構造体の初期化（`Struct`）は、書いた順に、フィールドの番号と値を持つ。文字列補間（`Interp`）は、値ごとに、`text` へ変える操作の番号を持つ。
   - 呼び出しは、呼ぶものの種類ごとに形を分ける。直接呼び出し（`DirectCall`）とメソッド（`Method`）は関数の番号、関数値の呼び出し（`ValueCall`）は関数値を得る式、組み込みの操作（`Builtin`）とエフェクトの操作（`EffectOp`）は型の中での操作の番号を持つ。スライスの操作は `SliceOp` と `Push`、列挙型の値は `EnumValue` と `Variant` で表す。実引数は、エフェクト引数、残りの引数の順に 1 つに並べる。
   - 番号は、種類ごとに別の構造体で表す。型は `TypeId`、関数は `FuncId`、モジュールは `ModuleId`、式は `ExprId`、宣言での仮引数の位置は `ParamId`、スコープ内の変数は `VarId` である。表は `types.at(id)`、`funcs.at(id)`、`modules.at(id)`、`exprs.at(id)` で引く。違う種類の番号を渡すと `batt check` が拒否し、範囲外の番号は `at` の `requires` で止まる。値がないことは `no_type()` などで表す。0 番は有効な番号である。
   - 値がどこにあるかは、列挙型 `Place` で表す。アリーナ上（`Arena`）、複製せずに読む仮引数（`Viewed`）、そのほかの変数（`Variable`）、一時的な値（`Temporary`）のどれか 1 つで、式の検査結果（`ExprRes`）と IR の式が持つ。フィールドは、元の値と同じ場所にある。検査器は `#look` で場所のまま調べ、値を取り出すときだけ `#taken` で複製の規則を適用する。ポインタを作れるか、読み取り専用にするかは、この種類で決める。
   - 変数の中を指すポインタは、メソッドのレシーバからだけ生じる。`checker.bt/escape.bt` は、すべての本体を検査した後に、アリーナ上にない値で呼ばれるメソッドについて、`self` のポインタが戻り値か書き換えられるメモリに残り得るかを IR の上でたどる。呼び出し先には同じ問いを仮引数ごとに立てる。分かったことは増えるだけで、変わった式・変数・答えから、それを使う所にだけ伝える。そのため、手間は使う所の数に比例する。
   - 仮引数とメソッドの `#` が使われているかは、`checker.bt/flow.bt` が、本体の検査が終わった後に、その本体の IR を実行の順にたどって調べる。変数は `ParamId` と `LocalId`、フィールドと列挙子は番号、`new` は `ExprId` で区別し、名前は報告の文にだけ使う。分岐の前に戻すときも合流するときも、その間に変わった変数と領域だけを扱うので、変数の数に分岐の数を掛けた手間はかからない。ループは由来が増えなくなるまで繰り返す。繰り返しの回数に上限はない。`arena fn` のループで、値の寿命が次の反復に伝わるかは、別の問いなので、文の検査（`stmt.bt` の `#check_loop`）が調べる。
   - 値の型は、列挙型 `Type` で表す。値を返さない `Void`、値の `Value`、ポインタの `Ptr`、スライスの `Slice` のどれか 1 つである。参照先を更新できるかは `Ptr` と `Slice` だけが持つ。変数へ再代入できるかは、変数の側の情報である。式の置かれた場所が求める型は `Expected` で表し、型の指定がない `Any` を、値がない `Void` と区別する。
   - 値の参照は、`where` の `self`（`SelfValue`）、メソッドの `self`（`Receiver`）、仮引数（`Param`）、`result`（`Result`）、関数値にする関数（`FuncValue`）を区別する。仮引数は、契約を書いた宣言での位置で表す。エフェクト仮引数、残りの仮引数の順に 0 から数え、`_` も数えるので、定義側の仮引数名によらない。
   - 契約の中の名前は、契約を書いたファイルの `use` で検査したときに決まる。C 生成は、ヘッダと本体の `use` の違いを扱わない。
   - 検査器が記録できなかった式の番号は `no_expr()` になる。C 生成は、出力の前に表全体を調べ（条件は `#check_ir`、本体は `#start_body`）、欠けた式や範囲外の番号があれば、位置付きの内部エラー（`internal error: typed IR: ...`）を返す。そのファイルは出力せず、キャッシュにも入れない。
   - 宣言の側の番号は、C を書き始める前に `codegen.with_c_names` が 1 回だけ全体を確かめる（`compiler/codegen.bt/verify.bt`）。フィールド、ペイロード、仮引数、戻り値の型、精緻型の元の型、メソッドの対象、モジュールの置き場所と `use` の宛先、テストの関数などが対象である。範囲外の番号や、別のモジュールの宣言、別のメソッドの関数を指す番号は、同じ形の内部エラーになる。型と関数は一覧にあるものだけを出力するので、どれもちょうど 1 つの一覧にあることも確かめる。
   - 型と関数は、宣言したモジュールを `module_id` で持つ。モジュール（`ModuleInfo`）は、どのファイルへ出力するかを `home`、`use` の宛先を `uses`（ヘッダと型引数）と `file_uses`（実装ファイル）で持つ。`#include` と `.o` キャッシュのハッシュは、この番号をたどって決める。エフェクトとプラットフォームの C ヘッダも、検査済みの型から出力する。
4. 仮引数・実引数の `;` によるエフェクト分離、ブランク識別子 `_` を除くエフェクト仮引数の使用、`match` 文の網羅性、および `arena fn` からのエスケープ防止を検査する。

## C23 変換規約（ABI）

C 標準ヘッダや外部 C ライブラリ（SDL 等）との名前衝突を避けるため、
`.platform.bt` の `entry fn` には `batt_` プレフィックスを、エフェクト `<eff>`（`.effect.bt`）に由来するすべての C 識別子には `batt_<eff>_` プレフィックスを付与する。

変数、仮引数、構造体フィールドおよびペイロードを持つ列挙子（`data` のメンバ）には、batt の名前をそのまま使う。
ただし、C がすでに使う名前は置き換える。対象はどの環境でも同じで、C23 の規格から決める。

次の名前には、末尾に `_` を 1 個付ける。

- C23 のキーワード（`case`、`default`、`int` など）
- 生成コードが変数の宣言に使う型名（`int64_t`、`uint8_t`、`size_t`）
- 共通ヘッダが取り込む標準ヘッダ（`<stddef.h>`、`<stdint.h>`、`<stdio.h>`、`<stdlib.h>`、`<string.h>`）のマクロと関数（`NULL`、`EOF`、`stdout`、`INT64_MAX`、`memcpy`、`free` など）。C23 では、これらの関数はマクロでもよいため

次の名前には、先頭に `u_` を付ける。末尾に `_` を付けても頭の文字は変わらず、別の名前（`__LINE_` なら `__LINE__`）と重なりうるためである。

- C が処理系のために取っておく名前（`_` の後に大文字が続く名前、`__` で始まる名前。`_Bool`、`_IOFBF` など）
- 生成コードとランタイムが使う頭の文字で始まる名前（`batt_`、`_batt_`、`BATT_`、`_BATT_`）

たとえば `case` は `case_` に、`batt_T` は `u_batt_T` になる。
末尾の `_` を取ると最初の種類になる名前には `_` をもう 1 個付け（`case_` は `case__`）、先頭の `u_` を取ると後の種類になる名前には `u_` をもう 1 個付ける（`u_batt_T` は `u_u_batt_T`）。そのため、別々の名前が同じ C の名前になることはない。
C 実装から見えるフィールドの名前も、この規則に従う。たとえば `struct S { default: i64 }` のフィールドは、C では `s.default_` と書く。

OS のヘッダが独自に定義するマクロ（macOS の `SIGINT`、`BIG_ENDIAN` など）は対象にしない。同じ名前の C の名前が、環境ごとに変わってしまうためである。

### 型の表現

| batt の型 | C23 での表現 | 備考 |
| --- | --- | --- |
| `bool` | `bool` | C23 組み込み型（`<stdbool.h>` 不要） |
| `u8` | `uint8_t` | `<stdint.h>` |
| `i64` | `int64_t` | `<stdint.h>` |
| `text` | `typedef struct { const uint8_t *ptr; size_t len; } batt_text;` | 不変な UTF-8 バイトスライス。文字列リテラルは静的定数と定数長へ変換する |
| `effect E` | `typedef struct batt_<eff>_E batt_<eff>_E;` | 構造体本体はエフェクト側の `.c` で定義する |
| `struct S { f: T, ... }` | `typedef struct <C名> { <T の C 型> f; ... } <C名>;` | 値型としてそのまま渡す |
| `enum E { V = n, ... }` | `typedef enum <C名> : int32_t { <C名>_V = n, ... } <C名>;` | 整数列挙型。C23 の固定基礎型（`int32_t`）を用いる |
| `enum E { A(T), B, ... }` | `typedef struct <C名> { <C名>_tag tag; union { ... } data; } <C名>;` | タグ付き列挙型（ADT）。タグは `int32_t` 基礎型付き `enum` |
| `type R = Base where ...` | `typedef <Base の C 型> <C名>;` | 基底型と同一レイアウト（実行時コストゼロ） |
| `fnshape F(...) -> R` | `typedef <R の C 型> (*<C名>)(batt_arena *, ...);` | キャプチャなしの関数ポインタ型（`.effect.bt` では `batt_<eff>_<F>`） |
| `T*` | `const <T の C 型> *` | 読み取り専用ポインタ |
| `mut T*` | `<T の C 型> *` | 更新可能ポインタ |
| `T[]` | `typedef const batt_slice_hdr_<T> *batt_slice_<T>;`（`struct batt_slice_hdr_<T> { <T の C 型> *ptr; size_t len; size_t cap; }`） | 読み取り専用スライス（ポインタ表現） |
| `mut T[]` | `typedef batt_slice_hdr_<T> *batt_mut_slice_<T>;` | 更新可能スライス（`T[]` と同一ヘッダへの非 `const` ポインタ） |

### ダブルバッファアリーナ（`batt_arena`）

共通ヘッダには、グローバル状態を持たず複数インスタンス（スレッド別など）を独立に保持できる `batt_arena` インターフェースを出力する。
固定バッファモード（伸長なし、組み込み・オーディオスレッド・テスト用モック向け）と、チャンク連結モード（自動伸長、CLI・コンパイラ向け）の 2 つを初期化関数で選択できる。

- `batt_arena_init_fixed(void *buf, size_t size) -> batt_arena`: 1 本の連続バッファを内部で 2 レーンに分割して初期化する。
- `batt_arena_init_growable(size_t initial_chunk_size) -> batt_arena` / `batt_arena_destroy(batt_arena *arena)`: チャンク連結により自動伸長するアリーナを初期化・破棄する。
- `batt_arena_alloc(batt_arena *arena, size_t size, size_t align) -> void *`: 現在のアクティブレーンからアライン済みメモリを確保する。
- `BATT_ARENA_NEW(arena, T)`: 現在のアクティブレーンに型 `T` の領域を `sizeof(T)`・アライメント付きで確保し `T *` を返すマクロ。
- `batt_arena_copy_text(batt_arena *arena, const void *src, size_t len) -> batt_text`: 現在のアクティブレーンへ文字列をコピーする。
- `batt_arena_keep_alloc(batt_arena *arena, size_t size, size_t align) -> void *` / `BATT_ARENA_KEEP_NEW(arena, T)` / `batt_arena_keep_text(batt_arena *arena, const void *src, size_t len) -> batt_text`: 親レーンへ確保・コピーする（`arena fn` の戻り値退避に用いる）。
- `batt_arena_enter(batt_arena *arena) -> batt_arena_mark` / `batt_arena_leave(batt_arena *arena, batt_arena_mark mark)`: 子レーンへの切り替えと O(1) 巻き戻しを行う。

容量超過時は実行時に標準エラー出力へ位置とメッセージを出力して `abort()` する（`--unchecked` 時は `abort()` のみ）。

### 組み込み型の操作

共通ヘッダには `text` の組み込み操作および C 側向け構築ヘルパーを `static inline` 関数・マクロとして出力する。

- `BATT_TEXT(lit)`: 文字列リテラルから `batt_text` を構築するマクロ（`sizeof(lit) - 1` のコンパイル時定数長、`strlen` 不要）。
- `batt_text_from_cstr(const char *s) -> batt_text`: NUL 終端 C 文字列をコピーなしで `batt_text` として包む（`nullptr` 時は空スライス）。
- `batt_text_from_bytes(const void *ptr, size_t len) -> batt_text`: 任意のバイト列ポインタと長さから `batt_text` を構築する。
- `batt_text_len(batt_text s) -> int64_t`: `(int64_t)s.len` を返す。
- `batt_text_is_empty(batt_text s) -> bool`: `s.len == 0` を返す。
- `batt_text_byte(batt_text s, int64_t index) -> uint8_t`: 実行時に `index >= 0 && (size_t)index < s.len` を検査したうえで `s.ptr[index]` を返す（`--unchecked` で無効化）。
- `batt_text_eq(batt_text a, batt_text b) -> bool`: 長さと全バイトが一致すれば `true` を返す。
- `batt_text_starts_with(batt_text s, batt_text prefix) -> bool`: 先頭が `prefix` と一致すれば `true` を返す。
- `batt_text_ends_with(batt_text s, batt_text suffix) -> bool`: 末尾が `suffix` と一致すれば `true` を返す。
- `batt_text_contains(batt_text s, batt_text sub) -> bool`: 部分文字列 `sub` を含めば `true` を返す。
- `batt_text_index_of(batt_text s, batt_text sub) -> batt_opt_i64` / `batt_text_last_index_of(batt_text s, batt_text sub) -> batt_opt_i64`: `sub` の先頭／末尾検索結果を `batt_opt_i64` で返す。
- `batt_text_index_byte(batt_text s, uint8_t b) -> batt_opt_i64` / `batt_text_last_index_byte(batt_text s, uint8_t b) -> batt_opt_i64`: バイト `b` の先頭／末尾検索結果を `batt_opt_i64` で返す。
- `batt_text_concat(batt_arena *arena, batt_text a, batt_text b) -> batt_text`: 現在のアクティブアリーナに `a` と `b` を連結した新しい `batt_text` を確保して返す。
- `batt_u8_to_i64(uint8_t b) -> int64_t`: `(int64_t)b` を返す。
- `batt_i64_to_u8(int64_t n) -> uint8_t`: 実行時に `0 <= n && n <= 255` を検査したうえで `(uint8_t)n` を返す（`--unchecked` で無効化）。
- `batt_u8_slice_to_text(batt_arena *arena, batt_slice_u8 s) -> batt_text` / `batt_mut_u8_slice_to_text(batt_arena *arena, batt_mut_slice_u8 s) -> batt_text`: `batt_arena_copy_text` で現在のアクティブアリーナへコピーした `batt_text` を返す。
- `batt_bool_to_text(bool v)` / `batt_u8_to_text(batt_arena *arena, uint8_t v)` / `batt_i64_to_text(batt_arena *arena, int64_t v)` / `batt_text_to_text(batt_text s)`: 各組み込み型の `to_text()` 実装。
- `batt_text_join(batt_arena *arena, const batt_text *parts, size_t count) -> batt_text`: 文字列テンプレート（`#{expr}`）の各部品を現在のアクティブアリーナ上に 1 回で確保・連結する。
- `batt_inspect_text(batt_arena *arena, batt_text s) -> batt_text`: `text.inspect()` 用のクォート・エスケープ表現を返す。複合型（構造体・列挙型・スライス等）には使用された型だけオンデマンドで `static batt_text _batt_inspect_<key>(...)` ヘルパーを生成する。ヘッダの契約および `where` で使用するものは、ヘッダに `static inline batt_text _batt_inspect_in_<module>__<key>(...)` として出力する。インクルード側の `.c` に同一型のヘルパーがあっても衝突せず、`sealed` 型の内容も定義モジュール内部として表示する。

### 関数のマングリングと呼び出し規約

すべての `entry fn`、プラットフォーム操作、モジュール公開関数、および内部関数は、暗黙の第 1 引数として `batt_arena *arena` を受け取る。

- **入口関数**: `entry fn <name>(...)` → `batt_<name>(batt_arena *arena, ...)`（外部リンケージ）
- **エフェクト操作**: `fn <T>~><op>(...)` → `batt_<eff>_<T>_<op>(batt_arena *arena, batt_<eff>_<T> *self, ...)`（操作に更新・非更新の区別はなく、`self` は常に `const` なし）
- **エフェクト仮引数**: `;` の左の `e: <eff>.<T>` は C では `batt_<eff>_<T> *e` として渡す
- **C23 衛生規約**: 関数定義内で未使用の仮引数（`arena` や `_` など）は C23 の無名仮引数（型のみ）で出力し、`(void)x;`・`[[maybe_unused]]`・`NULL`・`_Alignof`・`<stdbool.h>`・`(void)` 引数リストは一切生成しない。
- **C の木（`compiler/cir.h.bt`）**: 関数の C は、IR から文字列を直接作らず、C の文と式を表す木（`cir.Stmt`、`cir.Expr`）を経て出力する。
  - **作る側**（`compiler/codegen.bt/{value,expr,stmt,func,build}.bt`）は、IR をたどって木を作る。C の文字列は書かない。
  - **確かめる側**（`cir.check`）は、変数の番号ごとに、宣言した後の見える所だけで使っていることと、`break`・`continue` が目的のループに届くことを調べる。`switch` の中の `break` のように届かないものは、位置付きの内部エラーになり、そのファイルは出力しない。本体が `arena`、`self`、`_` の仮引数を使うかどうかも、ここで調べる。契約を無効にしたときの分も別に数える。
  - **書く側**（`cir.write`）は、字下げ、かっこ、`#line`、`#ifndef BATT_NO_CONTRACTS`、変数の C 名を付ける。
  - どれも、文や式の入れ子を C のスタックではなくリストでたどるので、長い `a.f().g()` や `else if` でもスタックを使い切らない。
- **式の評価の順番**: `cir.Expr` は、別の時点へ動かしたときの違いを `cir.Timing` で持つ。`Fixed`（いつでも同じ）、`Reads`（呼び出しが書き換え得るものを読む）、`Runs`（関数やエフェクトの操作を呼ぶ）、`Changes`（書き換えられる参照を渡して呼ぶ）の 4 つである。
  - `or`、短絡、精緻型の `#push` は C の 1 つの式にならず、文に分けて前に出す。左の部分と順番が入れ替わって結果が変わり得るときだけ、左の部分を先に変数 `_batt_a_N` へ入れる。判断は `#add_operand` の 1 か所で行う。
  - C の側で順番が変わる所も、同じ判断で変数へ入れる。構造体リテラル（C はフィールドの宣言順に評価する）、`=`（右辺が先）、構造体を値で渡す実引数（clang は、ほかの実引数を評価した後に読む）が対象である。そのほかの実引数と演算子の左右は、clang が左から評価することに依存する。
- **変数の C 名**: 変数と仮引数には batt の名前をそのまま使う。見えている変数を隠す宣言にだけ、`_batt_l_<番号>_<名前>` を付ける。C では変数が自分の初期値の中でもう見えるため、`let n: i64 = n * 2` を同じ名前では出力できない。契約が使う仮引数も、本体の変数に隠されない。
- **C 名の衝突回避**: C 識別子は batt の名前を `_` で連結して生成するため、`a.b_c` と `a_b.c` のように異なる宣言が同じ名前になり得る。衝突した場合に限り、後出の名前の末尾に連番を付与する（`batt_m_a_b_c_2`）。型と関数の C 名は型検査後に 1 回（`codegen.with_c_names`）で決定し、実体化したモジュール名は読み込み時に決定する。ランタイム・エフェクト・入口関数の C 名は変更しない。ヘッダ内および利用側ファイル内に出力するモジュールの `inspect` 補助関数は、モジュール名の長さを前置して区別する（`_batt_inspect_1in_m__m_m_X`、`_batt_inspect_<長さ>by_<モジュール>__<型>`）。
- **モジュール宣言と分割 C23 出力**: 自パッケージのモジュール `<mod>` は正規名 `<mod>`、外部依存パッケージ `<pkg>` のモジュール `<mod>` は正規名 `<pkg>__<mod>`、パラメータ付きモジュールの単相化インスタンスは `<base>__<Param>_<MangledType>...` として一意に管理し、型・関数を `batt_m_<canon>_<name>`（公開関数は外部リンケージ、非公開関数は `static batt_m_<canon>_fn_<name>`）へマングリングする。同一型引数での複数回の `use` は 1 つの翻訳単位へ重複排除される。以下の分割ファイル構成で出力する（`emit -o <dir>` と `build` / `run` は完全に同一の生成経路を使う）。
  - `<effect>.h`: ランタイムおよび各エフェクト（`.effect.bt`）の型・操作プロトタイプ・`extern C {}` 宣言。型は、書いた順序にかかわらず、使われる側を先に出力する。操作と `extern C {}` は、すべての型のあとに、書いた順で出力する
  - `<platform>.h`: 依存する `<effect>.h` の `#include` および `.platform.bt` の `entry fn` プロトタイプ
  - `_batt_plat.h`: エフェクトの精緻型述語・構造体コンストラクタ・操作契約ラッパー
  - `mod_<mod>.h`: 当該モジュールの公開型定義（`sealed` を含む）、`opaque` 型の前方宣言と `batt_keep_scan_ro_*` / `batt_keep_scan_mut_*` / `batt_keep_ro_*` / `batt_keep_mut_*` プロトタイプ、`extern` 関数宣言、公開契約ラッパー、および直接 `use` するモジュールの `#include`（`opaque` 型の内部フィールドや内部依存はヘッダへ一切露出しないため、実装変更時に利用側の `.o` キャッシュが維持される）
  - `mod_<mod>.c`: 当該モジュールの非公開型定義・`opaque` 型の本体定義・`opaque` 型の退避用エクスポート関数、非公開関数・全関数本体、およびオンデマンド生成ヘルパー
  - `main.c`: メイン `.p.bt` の型定義・関数本体・入口関数定義
  - 利用側の型を型引数に渡して実体化したモジュールは、独立した `mod_*.h` / `mod_*.c` を持たず、利用側のファイル内へ出力する（互いの型を参照できるようにするため）。ヘッダの型を渡した場合は `mod_<mod>.h` と `mod_<mod>.c`、実装ファイルのみの型を渡した場合は `mod_<mod>.c`、メインの型を渡した場合は `main.c` に出力する
- **欠損あり戻り値（`-> T or none`）の C23 ABI**: `typedef struct batt_opt_<key> { bool ok; <C 型> value; } batt_opt_<key>;`（`#ifndef _BATT_OPT_<key>` ガード付き）をオンデマンド生成し、`return none` は `{ .ok = false }`（`ensures` 評価なし）、値返却は `{ .ok = true, .value = ... }`（`ensures`・精緻型検査あり）として出力する。`a or b` 式の短絡評価は GNU statement expression を使わず、文単位の事前出力バッファと一時変数（`_batt_or_*` / `_batt_orv_*`）により厳格な ISO C23（`-Wpedantic`）として展開する。スライスの `first()` / `last()` も同様にオンデマンドの `static inline` ヘルパー（`_batt_slice_first_<key>` 等）として生成する。
- **オンデマンド補助関数と警告ゼロ生成**: ユーザー定義型のスライス操作（`_batt_slice_get_*` 等）、`new`・戻り値退避・`inspect` のヘルパーは、翻訳単位内で実際に使用されたものだけをオンデマンド生成する（ヘッダとの重複を防ぐためスライス操作は `#ifndef _BATT_OP_<op>_<key>` でガードする）。また、`return` / `continue` 直後の到達不能な `break;` や `batt_arena_leave` を出力しないことで、生成 C23 全体が `clang -std=c23 -Wall -Wextra -Wpedantic -Wunreachable-code -Wshadow -Werror`・`clang-tidy`・`cppcheck` を警告ゼロで通過する。
- **複数行文字列リテラルの C 整形**: 途中に `\n` を含む文字列リテラルおよび複数行テンプレートの `batt_text_join` は、現在の文のインデントに合わせて C の隣接文字列リテラルとして複数行整形出力する。
- **ファイル埋め込み（C23 `#embed`）**: `embed "path" as text` / `as u8[]` は出力ディレクトリ（`emit -o <dir>` / `bootstrap/` / ビルド一時ディレクトリ）の `embeds/` 配下へ対象ファイルを同梱し、翻訳単位先頭に `static const uint8_t _batt_embed_N[] = { #embed "embeds/..." };` を出力する（空ファイルは `BATT_TEXT("")` / 空スライスへ直接展開）。`.o` キャッシュハッシュには埋め込みファイルの内容も含める。
- **構造体・列挙型メソッド**: 型 `T` のメソッド `T.f` / `T.#f` は `static <ret> <T の C 名>_<f>(batt_arena *arena, [const] <T の C 名> *self, ...)` として生成する。
- **内部関数**: メイン `.p.bt` 内の非入口関数は `static` とし、`batt_fn_<name>(batt_arena *arena, ...)` として生成する。
- **エフェクト分離子**: 仮引数・実引数の `;` は C23 側では通常の引数区切り `,` として展開する。
- **`arena fn`**: 関数の先頭で `batt_arena_enter` を呼び、各 `return` で戻り値を退避して `_batt_result`（`or none` では `_batt_opt`）へ格納し、`ensures` を検査してから `batt_arena_leave` を呼ぶ。シグネチャは通常の関数と同一である。
- **戻り値の退避**: 戻り式を 1 回評価し、その結果を 2 回走査する（`_batt_keep_root_<型>`）。確保時には何も記録しない。
  1. **範囲の収集**（`_batt_keep_scan_<型>`）: `batt_arena_in_active_lane` で現在の子アリーナフレーム内と判定された対象のアドレス範囲を `batt_keep_plan` に記録する。スライスはヘッダと要素領域（`cap` 個分）を別々に、ポインタは参照先の型 1 個分、`text` は `len` バイトを記録し、親レーンや静的領域の参照は記録しない。
  2. **配置の決定**（`batt_keep_place`）: 範囲をアドレス順に並べて重複する範囲を結合し、結合後の各範囲を親レーンに確保してゼロ初期化する（アライメント剰余は元のアドレスと揃える）。参照を含まないデータ（`text` の内容や `i64` 列など）は、使用済み部分をここで 1 回ずつコピーする。
  3. **コピー**（`_batt_keep_<型>`）: 参照を含む対象について、参照先を新しいアドレス（`batt_keep_addr`）へ書き換えながら親レーンへ書き出す。

  2 回の走査はいずれも、元アドレスと型・対象種別の組を `batt_keep_map` に記録し、同一対象を 1 回のみ走査する。これにより循環参照、共有参照（DAG）、重複する部分スライス、要素・フィールドへのポインタ、および親レーンとの共有を維持する。`batt_keep_plan` と `batt_keep_map` は子レーン上に確保する。
- **C 実装が構築するスライス**: `batt_arena_alloc` で確保した領域からスライスを構築でき、登録は不要である。要素の型とアライメント、`len <= cap`、および領域がアリーナの寿命の間有効であることは C 実装側が保証する。
- **安全性検査（境界・範囲・オーバーフロー・ゼロ除算）**: 添字アクセス（`a[i]`・`a[i] = v`）、部分スライス（`a[s:e]`・`text[s:e]`）、`text.byte`、`i64.to_u8`、長さ・容量指定確保（`new [init; len]`・`new [; cap]` の非負およびバイト長乗算オーバーフロー検査）、`mut T[]` の `#push` 容量検査（`len < cap`）、および `i64` / `u8` の算術演算（`+` `-` `*` `/` `%`、単項 `-` のオーバーフローとゼロ除算）では、既定で実行時検査を行い、違反時は呼び出し元の `.bt` の位置とメッセージを標準エラー出力へ出して `abort()` する。明示的に `--unchecked`（`-DBATT_UNCHECKED`）を指定した場合のみこれらを無効化できる（`--no-contracts` 指定時も残る）。
- **契約（`requires` / `ensures`）および精緻型（`where`）の実行時検査**: すべて `#ifndef BATT_NO_CONTRACTS` 内に生成し、既定ビルドでは実行時に検査して違反時は元の `.bt` / `.p.bt` / `.h.bt` / `.ph.bt` / `.platform.bt` / `.effect.bt` の位置とメッセージを標準エラー出力へ出して `abort()` する。`--no-contracts`（`-DBATT_NO_CONTRACTS`）または `--unchecked`（`-DBATT_UNCHECKED`）指定時は単に検査コードを生成・実行しないだけとし、Clang への最適化仮定（`assume` 等）には使わない。
  - 呼び出し側ラッパー（`_batt_call_fn_*`・`_batt_call_*`）および入口関数（`entry fn`）の入口では、`requires` および精緻型仮引数の `where` 述語を検査する（ラッパーは呼び出し元の位置を、入口関数は宣言の位置を出力）。入口関数にはラッパーを作らず、プログラムの中から呼んでも検査は入口関数の中の 1 回だけである。
  - 精緻型を期待する位置（`let`・代入・構造体構築・列挙型のペイロード・`new`・`return`）では `where` 述語を検査する。
  - `where` 述語は C 関数 `_batt_pred_<型>(arena, self)` として生成する。述語とモジュールの関数は互いに呼び合えるため、述語の宣言を関数宣言より前に、定義を呼び出し側ラッパーの後に出力する。
  - ラッパーは関数の定義順に出力し、契約から後出の関数のラッパーを呼び出す場合に限り、そのラッパーの宣言を先に出力する。
  - `return` の直前では戻り値を一時変数 `_batt_result` に評価し、`ensures` を検査する。エフェクト操作の `ensures` および精緻型戻り値の `where` 述語も呼び出し後に検査する。
- **ソース位置情報（`#line`）**: `build`・`run` で生成する C23 ソースおよび共通ヘッダには `#line` ディレクティブを出力する（関数の先頭、各文、`requires` / `ensures` / `where` には元の Batt ファイルの位置を、自動生成した補助関数には `<batt generated>`、ランタイムには `<batt runtime>` を出力する）。`emit` の出力には `#line` を入れない。実行時検査は `__LINE__` で位置を示すため、`#line` を出すときは 1 つの式を C でも 1 行に収める。長い構造体リテラルや複数行の文字列を複数行に折り返すのは `emit` の出力だけである。1 つの文が C の複数の文になるとき（`for`・`match`・`else if`・`or` など）は、実行時検査を含む行ごとに `#line` を出し直す。`requires` が成り立たないときは呼び出し側の行を示し、関数値を通した呼び出しでは関数の宣言の行を示す。契約の式の中の検査が失敗したときは、その契約の行を示す。
- **単体テストランナー（`batt test`）**: 対象パッケージの `*.test.bt` から生成されるテストランナー（`test_main.c`）は各 `test` / `smoke` / `trap` ケースを独立した `fork()` / `waitpid()` 子プロセスと新規 `batt_arena` 上で実行する。`trap` では `pipe()` で子プロセスの `stderr` を回収し、`SIGABRT` 終了かつ期待文字列の部分一致を検証する（正常終了・`SIGSEGV` 等別シグナル・メッセージ不一致はすべて FAIL）。`batt test` では `--no-contracts` および `--unchecked` を受け付けない。

## バックエンド

### ビルド（Clang）

生成した共通ヘッダ（`.h`）とアプリケーションの C23 ソースを、
依存パッケージ群の `batt.toml`（`[platform].impl`・`[effect].impl` および `[build]` 設定）と合わせて **Clang**（`-std=c23`）でコンパイル・リンクする。

## テスト（`tests/`）

開発中と PR では短いテストだけを実行し、全件はリリース前に実行する。

| いつ | コマンド | 実行するもの |
| --- | --- | --- |
| 開発中・PR | `make test`（`make test-fast` も同じ） | `batt check compiler`、4 つのパッケージの単体テスト（`modules/util`・`modules/batt_lang`・`compiler`・`tests/lang`）、`tests/e2e` の 1〜4 節、`tests/combo` の短い実行、`tests/rewrite` の 38 件、`bootstrap/` の一致 |
| 変更箇所の確認 | 下の「絞り込み」 | 変更に関係するものだけ |
| リリース前 | `make test-release` | `bootstrap/` の一致、`tests/e2e`・`tests/combo`・`tests/rewrite` の全件、乱数シードを変えた `tests/rewrite`、`make test-asan`、`make test-growth` |

- **短い実行と全件の区別**: 各スイートは最後の `Summary` に、件数と対象（`2704 of all 4872 cases` など）を表示する。`make test` は `SHORT TESTS OK`、`make test-release` は `ALL TESTS OK` で終わる。1 件でも失敗すれば、どちらも 0 以外の終了コードで終わる。
- **`tests/combo` の短い実行**（`--short`）: エラーになるケースの全件と、`build` して動かすケースの一部を実行する。`build` するのは、一定の間隔で選んだものと、`tables.bt` の `always_built` に名前を書いたものである。不具合を直したら、最も小さい再現例を `tests/lang` などの単体テストに置くか、`always_built` に加える。
- **絞り込み**:

  ```sh
  tmp/batt test modules/batt_lang                       # 1 つのパッケージの単体テスト
  tmp/batt run tests/combo -- tmp/batt combo:places:    # 名前の一部が一致するケース
  tmp/batt run tests/e2e -- tmp/batt --short            # e2e の 1〜4 節
  tmp/batt run tests/rewrite -- tmp/batt 280 1 50       # 書き換えの件数、シード、意味を保つ書き換えの件数
  ```

- **リリース前にだけ行う検査**: 3 世代のセルフホスト、生成した C の警告・`clang-tidy`・`cppcheck` は、`tests/e2e` の 6 節にある。`make check-bootstrap` で `bootstrap/` が同じ C であることを確かめるため、`make selfhost` と `make lint` を重ねて実行する必要はない。この 2 つは、単独で調べるときに使う。

- **AddressSanitizer による検査**（`make test-asan`）: 検査を通ったプログラムが、消えた場所を指すポインタを使っていないかを調べる。`tests/lang`、`tests/combo` のうち動かすケースの全件、`tests/rewrite` の意味を保つ書き換え 500 件を、`batt build --asan` で動かす。でたらめな値がたまたま期待値と一致しても見つかる。見つかるのは、テストが実際に動かした所だけである。
  - 関数を抜けた後の変数は、`-fsanitize-address-use-after-return=always` で見つける。macOS では、これがないと調べない。
  - アリーナは、抜けた領域を C に返さずに使い回すので、AddressSanitizer だけでは見つからない。`--asan` のときだけ、`runtime.h` が使っていない領域に印を付け、確保するときに外す。伸びるアリーナは、抜けた領域を二度と使わない。使い回すと印が外れ、`arena fn` を続けて呼ぶだけで、古いポインタを見逃すためである。固定のアリーナは大きさが決まっていて使い回すしかないので、もう一度確保された領域を指す古いポインタは見逃す。
  - 見つけられること自体は、`tests/e2e` の 5 節が、`tests/arena` の C にわざと書いた誤りで確かめる。

- **伸びの検査**（`make test-growth`、`tests/growth`）: 1 つの書き方を n 回と 2n 回繰り返したプログラムを作り、`check` と `emit` の時間とメモリを比べる。3 倍を超えたら失敗とする。数の 2 乗で伸びると 4 倍になるためである。
  - 時間は計算機の混み具合で変わるので、3 倍を超えたときだけ、3 回測った最小値で比べ直す。2 回比べ直しても超えたら失敗とする。0.1 秒以下の時間は比べない。メモリは変わらないので、1 回だけ測る。
  - 形は `tests/growth/shapes.bt` の表に書く。伸びの不具合を直したら、その形を加える。繰り返す数は、2 乗で伸びたときに 2n 回の時間が 0.1 秒を超える大きさにする。小さいと、時間の伸びを見逃す。答えの大きさ自体が 2 乗になる形だけは、上限を別に書く。
  - 1 つの形の数値は、`tmp/batt run tests/growth -- tmp/batt <名前の一部>` で表示する。

テストスイートは次の 3 つである。いずれも batt で実装したアプリであり、テスト対象のコンパイラを引数に取る。

- **`tests/e2e`**（`make test-e2e`）: コンパイラ全体、CLI コマンド、生成した C コード、セルフホストを検証する。`tests/lang` および各モジュールの `*.test.bt` もここから実行する。
- **`tests/combo`**（`make test-combo`）: 仕様の要素を表に整理し、すべての組み合わせを小さなプログラムとして検証する。妥当なケースは `build` して出力を、不正なケースは `check` のエラーを確認する。
  - 未修正の失敗ケースは、対応イシュー番号と現在の症状を添えて `tables.bt` の `known` に登録する。記録した症状と異なる失敗や、修正により通るようになったケースも失敗として検出するため、修正 PR で該当項目を削除する。
  - 実行前に、期待エラー文や `known` の症状が空の項目、[spec-tests.md](spec-tests.md) に記載されているが存在しないテスト名、および `known` と `(#番号)` 印の不一致を検証し、問題があればテストを実行せず失敗とする。
- **`tests/rewrite`**（`make test-rewrite`）: 妥当なプログラム（コンパイラ自身および `tests/combo` のケース）を 1 箇所書き換え、次の 4 点を検証する: `check` が制限時間内に終了すること、終了コードが 0 または 1 であること、エラーに位置情報が含まれること、`check` が通れば `build` も通ること。さらに、`tests/combo` のケースを意味を変えずに書き換え、書き換え前後で実行結果（標準出力・終了コード・違反の種類と名前）が一致することを検証する。元の実行結果を基準とするため期待値は記述しない。
  - 意味を保つ書き換えは次の 6 種類であり、参照箇所も合わせて更新する。意味が変わり得る箇所（改名により他の名前を隠蔽する場合など）は除外するため、`check` エラーになった場合も失敗とする。
    - `name-local`: ローカル変数を関数・モジュール・仮引数と同名に改名する（変数がない関数には未使用変数を追加する）
    - `name-param`: 仮引数名を改名するか、2 つの仮引数名を入れ替える
    - `hide-param`: ローカル変数を、その初期値が参照する仮引数と同名に改名する（以後その仮引数を参照しない場合に限る）
    - `blank-param`: 未使用の仮引数を `_` に変更する
    - `name-use`: `use` の別名を改名するか、2 つの別名を入れ替える
    - `join-names`: モジュール・型・関数を、`_` で連結すると一致する名前に改名する
  - 半数は、契約が名前を参照する箇所と、プログラム内で宣言した型の仮引数、`#` 付きの仮引数を対象にする。宣言箇所と検査箇所が離れており、名前の取り違えや検査漏れが起きやすいためである。
  - 元の実行結果自体が誤っている不具合は検出できないため、期待値を持つ `tests/combo` および `tests/lang` で検証する。
  - `make test` と `make test-rewrite` では固定の乱数シードを用いる。`make test-rewrite-random` は毎回異なるシードで件数を増やして実行する（`SEED=<数値>` で指定可）。失敗時は書き換え内容と再現コマンドを出力する。`tmp/batt run tests/rewrite -- tmp/batt <書き換え件数> <シード> <意味保存書き換え件数>` でも直接指定できる。

仕様の各文とテストの対応は [spec-tests.md](spec-tests.md) にまとめる。

## セルフホスティング（`compiler/`）

`compiler/` は batt 自身で実装されたセルフホスティング処理系であり、`batt` の知識を一切持たない汎用 OS/CLI プラットフォーム `platforms/sys/` 上で動作する。プラットフォーム依存コードは `compiler/` の CLI／ビルド層（`.p.bt` / `.ph.bt`）に閉じ込め、`codegen` および `modules/` 配下はすべて純粋である。

- **パッケージ・モジュール構成（3 層 DAG）**:
  - `modules/util/`（`kind = "lib"`）: `chunk_chain`, `paged_array`, `text_hash_map`, `strbuf`, `diag`, `toml`
  - `modules/batt_lang/`（`kind = "lib"`）: `token`, `ast`, `lexer`, `parser`, `manifest`, `loader`, `checker`
  - `compiler/`（`kind = "app"`）: `codegen`（純粋モジュール）, `project`（プロジェクト読込 I/O）, `builder`（キャッシュ・並列コンパイル・リンク）, `cmd`（`cmd.p.bt/` 配下にサブコマンド別ファイル）, `main.p.bt`（ディスパッチ）
  - エフェクト・プラットフォーム: `effects/{cli,fs,proc,env}/`（`kind = "effect"`）, `platforms/sys/`（`kind = "platform"`）
- **ランタイム生成**: `batt_runtime.h` の内容もプラットフォームへ委ねず、`compiler/assets/runtime.h` を `compiler/codegen.bt/runtime.bt` から `embed "assets/runtime.h" as text` で取り込んで出力する。
- **分割コンパイルと `.o` キャッシュ**: `build` / `run` 時はモジュール別ヘッダ（`<effect>.h`, `<platform>.h`, `_batt_plat.h`, `mod_<name>.h`）とモジュール別 `.c`（`mod_<name>.c`, `main.c`）に分割し、各 `.c` が推移的に依存するヘッダのみをハッシュ対象とした `.o` キャッシュ（`BATT_CACHE_DIR` または `$TMPDIR/batt_cache`）を用いて影響モジュールのみ再コンパイルする。
- **C23 ブートストラップ**: `bootstrap/` 配下に分割生成された `cli.h`, `fs.h`, `proc.h`, `env.h`, `sys.h`, `_batt_plat.h`, `mod_*.h`, `mod_*.c`, `main.c`, `embeds/` をシードとして保持し、Clang のみから `make bootstrap` / `make selfhost` / `make test` を実行できる。
- **3 段階ブートストラップ検証**: Stage 0（`bootstrap/`）→ Stage 1 → Stage 2 → Stage 3 をビルドし、分割出力される C23 ヘッダおよびソース群がディレクトリ全体でバイト単位完全一致すること（不動点）および厳格な Clang 警告ゼロ・C23 hygiene・`clang-tidy`・`cppcheck` チェックを `make test-release` で検証する。不動点だけなら `make selfhost` で検証できる。
