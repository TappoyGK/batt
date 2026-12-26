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
   検査済みの式は、参照先と型を確定した**型付き中間表現（Typed IR）**として `CheckedProgram` に保持する。C 生成は IR から出力し、名前の再解決を行わない（`CheckedProgram` は名前テーブルを持たない）。契約（`requires` / `ensures`）・精緻型の `where`・関数本体の式と文はいずれも IR から出力する。
   - 条件は `Condition` で表し、条件なし（`None`）と検査済み（`Typed`）を区別する。`where` 述語は型 ID で引くテーブル `predicates` に、契約条件は関数（`FuncInfo`）・入口関数（`EntryInfo`）・エフェクト操作（`OpInfo`）の `conds` に記述順で格納する。
   - `IrCond` は 1 つの条件式テーブル（`IrExprs`）とルート式 ID を持つ。各式は自身より前の式のみを ID で参照し、関数・型・フィールド・列挙子なども ID で参照する。ID は同一の `CheckedProgram` 内でのみ有効である。
   - `IrBody` は 1 つの関数本体を表し、式・文・ブロック・変数のテーブルと最外ブロック ID を持ち、関数 ID で引くテーブル `bodies` に格納する。
     - 文は `StmtId`、ブロックは `BlockId`、本体内のローカル変数は `LocalId` で参照する。ブロックは文 ID を順に保持し、文は自身より前に記録された文のみからなるブロックを参照する。
     - 変数参照は仮引数（`Param`）とローカル変数（`Local`）を区別する。`LocalId` は宣言ごとに一意であるため、内側ブロックに同名の変数があっても参照先は ID で一意に定まる。
     - 匿名関数はシグネチャと本体を直接の包含本体の `anon_fns` に格納し、式 `AnonFn` はそのインデックスを持つ。
     - 代入（`Assign`）は書き込み先と値をともに式 ID で保持する。書き込み先は変数（`Local`）・参照外し（`Deref`）・添字（`Index`）・フィールド（`Field`）を連結した式である。`p->f` は `p` のフィールド、`(*p).f` は `p` を参照外しした値のフィールドであり、いずれも `p` の参照先を書き換える。C 生成は出力前に、書き込み先までの経路が更新可能ポインタ／スライスを経由するか `mut` 変数から始まることを検証する。
     - `if let`・`let ... else`・`match` のパターンは列挙子 ID とペイロード受け取り変数 ID で保持し、`else { ... }` は `_` アームとして表す。
     - `?` はアームで捕捉しない値の伝播先を保持する。戻り値が別の列挙型であれば、残りの列挙子ごとに変換先列挙子 ID の対を記録する。検査器が名前で対応を確定するため、C 生成は宣言順に依存しない。
   - 精緻型検査は代入・受け渡し先が `IrCheck`（検査なし `None` または `where` を検査する型 ID の `Refined`）として保持し、受け入れ側の型から検査器が 1 回で決定する。`let`・代入・`new`・`#push`・`let ... else`・`?` で変換されるペイロードは IR の文や式が、フィールド・ペイロード・仮引数・戻り値は宣言（`FieldInfo`・`VariantInfo`・`ResolvedSig`）が保持する。違反は値を含む文の位置で報告し、引数違反は呼び出し側（入口関数と匿名関数は自前で引数を検査するため宣言位置）で報告する。C 生成は出力前に検査が対象の型と整合することを検証する。
   - 精緻型検査は値のみを参照する。代入先が単純な変数または変数のポインタ先（`v.x`・`p->x`・`*p`）でない場合は、値を一時変数で検査してから書き込む（代入先式に呼び出しや添字があると二重評価になり、フィールド経由のポインタは右辺の呼び出しで参照先が変わり得るため）。`--no-contracts` で検査を外しても評価回数は変わらない。
   - 本体の前後に実行する処理は、関数・匿名関数・エフェクト操作ごとに `IrPaths` が 5 つの経路として持ち、各経路に `IrStep` を実行順で並べる。C 生成はこの順序通りに出力する。

     | 経路 | タイミング | 処理順 |
     | --- | --- | --- |
     | `call` | 引数評価後（呼び出し側） | 引数の `where`、`requires` |
     | `enter` | 本体の前 | `arena fn` の子アリーナ開始 |
     | `value` | `return x`・`?` で値を返すとき | 呼び出し側アリーナへの退避、戻り値の `where`、`ensures`、子アリーナ終了 |
     | `no_value` | `return none`・`?` で `none` を返すとき | 子アリーナ終了 |
     | `end` | 戻り値のない関数の `return` および本体末尾 | `ensures`、子アリーナ終了 |

     入口関数と匿名関数は batt 外や関数値から呼ばれるため、`call` の処理を `enter` で自身が行う。エフェクト操作は batt 本体を持たないため `value` と `end` も呼び出し側で行う。`break` と `continue` は本体内の制御移動であり、いずれの経路も通らない。C 生成は出力前に、必要な検査が適切な側に所定の順序で 1 回ずつ並んでいることと、`arena fn` で子アリーナの開始・終了が対応していることを検証する。
   - `new` は種別ごとに表現を分ける（`new x` は `New`、`new [a, b]` は `SliceOf`、`new [x; n]` は `SliceFill`、`new [; n]` は `SliceCap`）。要素型と更新可否は式の型が保持する。構造体初期化（`Struct`）は記述順にフィールド ID と値を、文字列補間（`Interp`）は値ごとに `text` 変換操作の ID を保持する。
   - 呼び出しは種別ごとに表現を分ける。直接呼び出し（`DirectCall`）とメソッド（`Method`）は関数 ID、関数値呼び出し（`ValueCall`）は関数値の式、組み込み操作（`Builtin`）とエフェクト操作（`EffectOp`）は型内の操作 ID を持つ。スライス操作は `SliceOp` と `Push`、列挙型値は `EnumValue` と `Variant` で表し、実引数はエフェクト引数・通常引数の順に単一列へ並べる。
   - ID は種別ごとに独立した構造体（型 `TypeId`・関数 `FuncId`・モジュール `ModuleId`・式 `ExprId`・宣言上の仮引数位置 `ParamId`・スコープ内変数 `VarId`）で表し、各テーブルを `types.at(id)`・`funcs.at(id)`・`modules.at(id)`・`exprs.at(id)` で引く。異なる種別の ID を渡すと `batt check` でエラーとなり、範囲外 ID は `at` の `requires` で停止する。未設定は `no_type()` 等で表し、0 番は有効な ID である。
   - 値の格納場所は列挙型 `Place`（アリーナ上 `Arena`・複製せず読む仮引数 `Viewed`・その他の変数 `Variable`・一時値 `Temporary`）で表し、式の検査結果（`ExprRes`）と IR の式が保持する。フィールドは元の値と同じ `Place` を引き継ぐ。検査器は `#look` で場所を保ったまま検査し、値を取り出すときのみ `#taken` で複製規則を適用する。ポインタ取得の可否や読み取り専用化もこの種別で判定する。
   - 変数内部を指すポインタはメソッドのレシーバからのみ生じる。`checker.bt/escape.bt` は全本体の検査後、アリーナ上にない値で呼ばれるメソッドについて、`self` 由来のポインタが戻り値または書き換え可能なメモリへ残り得るかを IR 上で追跡する。呼び出し先には仮引数ごとに同じ問いを立て、変化した式・変数・結果から利用箇所へのみ伝播させるため、計算量は利用箇所数に比例する。
   - 仮引数とメソッドの `#` の使用状況は、`checker.bt/flow.bt` が本体検査後に IR を実行順に走査して解析する。変数は `ParamId` / `LocalId`、フィールドと列挙子は ID、`new` は `ExprId` で識別し、名前は診断メッセージにのみ用いる。分岐の巻き戻しや合流では変化した変数と領域のみを扱うため、変数数 × 分岐数のコストはかからない。ループは由来が増えなくなるまで反復する（回数上限なし）。`arena fn` のループで値の寿命が次反復へ持ち越されるかは別問題であり、文検査（`stmt.bt` の `#check_loop`）が判定する。
   - 値の型は列挙型 `Type`（戻り値なし `Void`・値型 `Value`・ポインタ `Ptr`・スライス `Slice`）で表し、参照先の更新可否は `Ptr` と `Slice` のみが持つ（変数の再代入可否は変数側の属性）。式の文脈が要求する型は `Expected` で表し、型未指定の `Any` と値なしの `Void` を区別する。
   - 値参照は `where` の `self`（`SelfValue`）・メソッドの `self`（`Receiver`）・仮引数（`Param`）・`result`（`Result`）・関数値化する関数（`FuncValue`）を区別する。仮引数は契約を記述した宣言上の位置（エフェクト仮引数・通常仮引数の順に 0 始まり、`_` も含む）で表すため、定義側の仮引数名に依存しない。
   - 契約内の名前は、契約を記述したファイルの `use` で検査時に解決する。C 生成はヘッダと実装本体の `use` の差異を扱わない。
   - 検査器が記録できなかった式 ID は `no_expr()` となる。C 生成は出力前にテーブル全体を検証し（条件は `#check_ir`、本体は `#start_body`）、欠損式や範囲外 ID があれば位置付き内部エラー（`internal error: typed IR: ...`）を返してファイル出力もキャッシュ登録も行わない。
   - 宣言側の ID は C 生成開始前に `codegen.with_c_names` が 1 回全体を検証する（`compiler/codegen.bt/verify.bt`）。対象はフィールド・ペイロード・仮引数・戻り値型・精緻型の基底型・メソッド対象・モジュールの出力先と `use` 参照先・テスト関数などであり、範囲外 ID や別モジュールの宣言・別メソッド関数を指す ID は同様の内部エラーとする。また、すべての型と関数がちょうど 1 つの出力一覧に属することも確認する。
   - 型と関数は宣言元モジュールを `module_id` で持ち、モジュール（`ModuleInfo`）は出力先ファイルを `home`、`use` 参照先を `uses`（ヘッダ・型引数）と `file_uses`（実装ファイル）で保持する。`#include` と `.o` キャッシュのハッシュはこの ID を辿って決定し、エフェクトとプラットフォームの C ヘッダも検査済みの型情報から出力する。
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
- **C 構文木（`compiler/cir.h.bt`）**: 関数の C コードは IR から文字列を直接組み立てず、C の文と式を表す構文木（`cir.Stmt`・`cir.Expr`）を経て出力する。
  - **構築**（`compiler/codegen.bt/{value,expr,stmt,func,build}.bt`）: IR を走査して C 構文木を構築し、C 文字列は直接生成しない。
  - **検証**（`cir.check`）: 各変数 ID が宣言後の可視範囲内でのみ参照されること、および `break`・`continue` が対象のループへ到達することを検証する（`switch` 内の `break` のように届かない場合は位置付き内部エラーとし、そのファイルは出力しない）。本体が `arena`・`self`・`_` 仮引数を使用するかどうかもここで集計し、契約無効化時についても別途集計する。
  - **出力**（`cir.write`）: インデント・括弧・`#line`・`#ifndef BATT_NO_CONTRACTS`・変数の C 名を付与して C コードを書き出す。
  - いずれの段階も文や式の入れ子を C コールスタックではなくリストで反復走査するため、長い `a.f().g()` や `else if` 連鎖でもスタックを使い切らない。
- **式の評価順序**: `cir.Expr` は評価時点の移動による影響度を `cir.Timing`（`Fixed`: 不変、`Reads`: 呼び出しで書き換わり得る値の読み取り、`Runs`: 関数・エフェクト操作の呼び出し、`Changes`: 更新可能な参照を渡す呼び出し）の 4 段階で持つ。
  - `or`・短絡演算・精緻型要素への `#push` は C の単一式にならないため、先行文へ分離する。左側の部分式と順序が入れ替わって結果が変わり得る場合のみ、左側の値を一時変数 `_batt_a_N` へ退避する（判定は `#add_operand` の 1 箇所に集約）。
  - C 側で評価順が変わり得る箇所も同じ判定で一時変数へ退避する。対象は構造体リテラル（C はフィールド宣言順に評価する）、代入 `=`（右辺先行）、および構造体を値渡しする実引数（Clang は他の実引数を評価した後に読み込む）である。その他の実引数および演算子の左右は Clang の左から右への評価順に依存する。
- **変数の C 名**: ローカル変数と仮引数には原則 batt の識別子をそのまま用い、可視範囲の変数を遮蔽する宣言にのみ `_batt_l_<番号>_<名前>` を付与する。C では宣言した変数が自身の初期値内から可視になるため、`let n: i64 = n * 2` を同名で出力できないためである。契約が参照する仮引数も、本体のローカル変数によって遮蔽されない。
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
  - 呼び出し側ラッパー（`_batt_call_fn_*`・`_batt_call_*`）および入口関数（`entry fn`）の入口では、`requires` および精緻型仮引数の `where` 述語を検査する（ラッパーは呼び出し元の位置を、入口関数は宣言位置を出力）。入口関数にはラッパーを生成せず、プログラム内から呼び出しても入口関数内で 1 回のみ検査する。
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

開発中および PR では短縮テストのみを実行し、全件検証はリリース前に実行する。

| タイミング | コマンド | 実行内容 |
| --- | --- | --- |
| 開発中・PR | `make test`（`make test-fast` と同等） | `batt check compiler`、4 パッケージの単体テスト（`modules/util`・`modules/batt_lang`・`compiler`・`tests/lang`）、`tests/e2e` の 1〜4 節、`tests/combo` の短縮実行、`tests/rewrite` の 38 件、`bootstrap/` の一致検証 |
| 変更箇所の確認 | 下記の「絞り込み」 | 変更に関連するテストのみ |
| リリース前 | `make test-release` | `bootstrap/` の一致検証、`tests/e2e`・`tests/combo`・`tests/rewrite` の全件、ランダムシードでの `tests/rewrite`、`make test-asan`、`make test-growth` |

- **短縮実行と全件実行の区別**: 各スイートは末尾の `Summary` に実行件数と母数（`2704 of all 4872 cases` など）を出力する。`make test` は `SHORT TESTS OK`、`make test-release` は `ALL TESTS OK` で終了し、1 件でも失敗すればいずれも非 0 の終了コードを返す。
- **`tests/combo` の短縮実行**（`--short`）: エラーケースの全件と、ビルド実行ケースの一部を実行する。ビルド対象は一定間隔で抽出したケースおよび `tables.bt` の `always_built` に登録したケースである。不具合修正時は最小再現例を `tests/lang` 等の単体テストへ追加するか、`always_built` に登録する。
- **絞り込み**:

  ```sh
  tmp/batt test modules/batt_lang                       # 1 パッケージの単体テスト
  tmp/batt run tests/combo -- tmp/batt combo:places:    # 名前の一部が一致するケース
  tmp/batt run tests/e2e -- tmp/batt --short            # e2e の 1〜4 節
  tmp/batt run tests/rewrite -- tmp/batt 280 1 50       # 書き換え件数・シード・意味保存書き換え件数
  ```

- **リリース前のみ実施する検査**: 3 段階セルフホストおよび生成 C の厳格警告・`clang-tidy`・`cppcheck` は `tests/e2e` の 6 節に含まれる。`make check-bootstrap` で `bootstrap/` の出力一致を検証しているため、`make selfhost` と `make lint` を重ねて実行する必要はなく、単独確認時に用いる。

- **AddressSanitizer 検証**（`make test-asan`）: 検査を通過したプログラムが寿命切れ領域へのポインタを参照していないかを検証する。`tests/lang`、`tests/combo` のビルド実行ケース全件、および `tests/rewrite` の意味保存書き換え 500 件を `batt build --asan` で実行する。不定値が偶然期待値と一致した場合も検出できるが、検出対象はテストが実際に通過した実行経路に限られる。
  - 関数終了後のスタック変数は `-fsanitize-address-use-after-return=always` で検出する（macOS ではこの指定が必須）。
  - アリーナは解放領域を OS へ返却せず再利用するため、AddressSanitizer 単体では検出できない。`--asan` 時のみ `runtime.h` が未使用領域をポイズンし、確保時に解除する。伸長アリーナでは解放領域を再利用しない（再利用してポイズンを解除すると、`arena fn` の連続呼び出しで古いポインタを見逃すため）。固定サイズアリーナは容量制約上再利用せざるを得ないため、再確保された領域を指す古いポインタは見逃す。
  - 検出機能自体の動作は、`tests/e2e` の 5 節が `tests/arena` の C コードに意図的に仕込んだ誤りで検証する。

- **スケーリング検証**（`make test-growth`、`tests/growth`）: 同一構文を n 回と 2n 回繰り返すプログラムを生成し、`check` と `emit` の処理時間およびメモリ使用量を比較する。3 倍を超過した場合を失敗とする（二乗オーダでは 4 倍になるため）。
  - 処理時間はマシン負荷の影響を受けるため、3 倍を超過した場合のみ 3 回計測の最小値で再比較し、2 回続けて超過したら失敗とする（0.1 秒以下の計測値は比較対象外）。メモリ使用量は安定しているため 1 回計測する。
  - パターンは `tests/growth/shapes.bt` のテーブルに定義し、計算量劣化を修正した際は該当パターンを追加する。反復回数は二乗オーダ時に 2n 回側が 0.1 秒を超える大きさとする（小さすぎると時間増加を見逃すため）。出力サイズ自体が二乗になるパターンのみ個別の上限を設定する。
  - 個別パターンの計測値は `tmp/batt run tests/growth -- tmp/batt <名前の一部>` で確認できる。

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
  - 半数は、契約が名前を参照する箇所と、プログラム内で宣言した型の仮引数、`#` 付き仮引数を対象にする。宣言箇所と検査箇所が離れており、名前の取り違えや検査漏れが起きやすいためである。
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
- **3 段階ブートストラップ検証**: Stage 0（`bootstrap/`）→ Stage 1 → Stage 2 → Stage 3 をビルドし、分割出力される C23 ヘッダおよびソース群がディレクトリ全体でバイト単位完全一致すること（不動点）および厳格な Clang 警告ゼロ・C23 hygiene・`clang-tidy`・`cppcheck` チェックを `make test-release` で検証する。不動点のみの確認は `make selfhost` で行える。
