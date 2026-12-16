# batt 処理系設計

batt の処理系は、batt のソースを C23 に変換する薄いトランスパイラである。
生成したコードのコンパイルには Clang を、形式検証には CBMC を使う。

精緻型と網羅性、ダブルバッファアリーナ、および権限明示によるエフェクト分離を、
CBMC が素直に検証できる薄い C23 レイヤーとして実現することを基本方針とする。

## 解析と型検査

1. ソースファイル（`.bt`）とプラットフォームファイル（`.bp`）を
   [言語仕様](spec.md) に従って字句解析・構文解析する。
2. 名前を解決し、各 `entry` 宣言とソース側の関数定義のシグネチャを照合する。
3. 式の型を検査し、操作および `mut T*` 実引数での更新明示（`#`）が一致することを確認する。
4. 仮引数・実引数の `;` によるエフェクト分離、ブランク識別子 `_` を除くエフェクト仮引数の使用、`match` 文の網羅性、および `arena` ブロックからのエスケープ防止を検査する。

## C23 変換規約（ABI）

C 標準ヘッダや外部 C ライブラリ（SDL 等）との名前衝突を避けるため、
`.bp` に由来するすべての C 識別子には `batt_` プレフィックスを付与する。

### 型の表現

| batt の型 | C23 での表現 | 備考 |
| --- | --- | --- |
| `bool` | `bool` | `<stdbool.h>` |
| `u8` | `uint8_t` | `<stdint.h>` |
| `i64` | `int64_t` | `<stdint.h>` |
| `text` | `typedef struct { const uint8_t *ptr; size_t len; } batt_text;` | 不変な UTF-8 バイトスライス。文字列リテラルは静的定数と定数長へ変換する |
| `type T` / `effect E` | `typedef struct batt_T batt_T;` / `typedef struct batt_E batt_E;` | 構造体本体はプラットフォーム側の `.c` で定義する |
| `struct S { f: T, ... }` | `typedef struct batt_S { <T の C 型> f; ... } batt_S;` | 値型としてそのまま渡す |
| `enum E { V = n, ... }` | `typedef enum batt_E : int32_t { batt_E_V = n, ... } batt_E;` | 整数列挙型。C23 の固定基礎型（`int32_t`）を用いる |
| `enum E { A(T), B, ... }` | `typedef struct batt_E { batt_E_tag tag; union { ... } data; } batt_E;` | タグ付き列挙型（ADT）。タグは `int32_t` 基礎型付き `enum` |
| `type R = Base where ...` | `typedef <Base の C 型> batt_R;` | 基底型と同一レイアウト（実行時コストゼロ） |
| `T*` | `const <T の C 型> *` | 読み取り専用ポインタ |
| `mut T*` | `<T の C 型> *` | 更新可能ポインタ |
| `T[]` | `typedef struct { const <T の C 型> *ptr; size_t len; } batt_slice_<T>;` | 読み取り専用スライス |
| `mut T[]` | `typedef struct { <T の C 型> *ptr; size_t len; } batt_mut_slice_<T>;` | 更新可能スライス |

### ダブルバッファアリーナ（`batt_arena`）

共通ヘッダには、グローバル状態を持たず複数インスタンス（スレッド別など）を独立に保持できる `batt_arena` インターフェースを出力する。
固定バッファモード（伸長なし、組み込み・オーディオスレッド・CBMC モック向け）と、チャンク連結モード（自動伸長、CLI・コンパイラ向け）の 2 つを初期化関数で選択できる。

- `batt_arena_init_fixed(void *buf, size_t size) -> batt_arena`: 1 本の連続バッファを内部で 2 レーンに分割して初期化する。
- `batt_arena_init_growable(size_t initial_chunk_size) -> batt_arena` / `batt_arena_destroy(batt_arena *arena)`: チャンク連結により自動伸長するアリーナを初期化・破棄する。
- `batt_arena_alloc(batt_arena *arena, size_t size, size_t align) -> void *`: 現在のアクティブレーンからアライン済みメモリを確保する。
- `BATT_ARENA_NEW(arena, T)`: 現在のアクティブレーンに型 `T` の領域を `sizeof(T)`・アライメント付きで確保し `T *` を返すマクロ。
- `batt_arena_copy_text(batt_arena *arena, const void *src, size_t len) -> batt_text`: 現在のアクティブレーンへ文字列をコピーする。
- `batt_arena_keep_alloc(batt_arena *arena, size_t size, size_t align) -> void *` / `BATT_ARENA_KEEP_NEW(arena, T)` / `batt_arena_keep_text(batt_arena *arena, const void *src, size_t len) -> batt_text`: 親レーンへ確保・コピーする（`keep` 相当）。
- `batt_arena_enter(batt_arena *arena) -> batt_arena_mark` / `batt_arena_leave(batt_arena *arena, batt_arena_mark mark)`: 子レーンへの切り替えと O(1) 巻き戻しを行う。

容量超過時は通常実行で `abort()` し、CBMC 検証時（`#ifdef __CPROVER__`）は `__CPROVER_assert` により容量超過しないことを検査する。

### 組み込み型の操作

共通ヘッダには `text` の組み込み操作および C 側向け構築ヘルパーを `static inline` 関数・マクロとして出力する。

- `BATT_TEXT(lit)`: 文字列リテラルから `batt_text` を構築するマクロ（`sizeof(lit) - 1` のコンパイル時定数長、`strlen` 不要）。
- `batt_text_from_cstr(const char *s) -> batt_text`: NUL 終端 C 文字列をコピーなしで `batt_text` として包む（`NULL` 時は空スライス）。
- `batt_text_from_bytes(const void *ptr, size_t len) -> batt_text`: 任意のバイト列ポインタと長さから `batt_text` を構築する。
- `batt_text_len(batt_text s) -> int64_t`: `(int64_t)s.len` を返す。
- `batt_text_byte(batt_text s, int64_t index) -> uint8_t`: CBMC 検証時（`#ifdef __CPROVER__`）に `index >= 0 && (size_t)index < s.len` を `__CPROVER_assert` で検査したうえで `s.ptr[index]` を返す。
- `batt_text_eq(batt_text a, batt_text b) -> bool`: 長さと全バイトが一致すれば `true` を返す。
- `batt_text_starts_with(batt_text s, batt_text prefix) -> bool`: 先頭が `prefix` と一致すれば `true` を返す。
- `batt_text_ends_with(batt_text s, batt_text suffix) -> bool`: 末尾が `suffix` と一致すれば `true` を返す。
- `batt_text_concat(batt_arena *arena, batt_text a, batt_text b) -> batt_text`: 現在のアクティブアリーナに `a` と `b` を連結した新しい `batt_text` を確保して返す。
- `batt_u8_to_i64(uint8_t b) -> int64_t`: `(int64_t)b` を返す。
- `batt_i64_to_u8(int64_t n) -> uint8_t`: CBMC 検証時に `0 <= n && n <= 255` を `__CPROVER_assert` で検査したうえで `(uint8_t)n` を返す。
- `batt_u8_slice_to_text(batt_arena *arena, batt_slice_u8 s) -> batt_text` / `batt_mut_u8_slice_to_text(batt_arena *arena, batt_mut_slice_u8 s) -> batt_text`: `batt_arena_copy_text` で現在のアクティブアリーナへコピーした `batt_text` を返す。

### 関数のマングリングと呼び出し規約

すべての `entry fn`、プラットフォーム操作、モジュール公開関数、および内部関数は、暗黙の第 1 引数として `batt_arena *arena` を受け取る。

- **入口関数**: `entry fn <name>(...)` → `batt_<name>(batt_arena *arena, ...)`（外部リンケージ）
- **更新操作**: `fn <T>.#<op>(...)` → `batt_<T>_<op>(batt_arena *arena, batt_<T> *self, ...)`
- **非更新操作**: `fn <T>.<op>(...)` → `batt_<T>_<op>(batt_arena *arena, const batt_<T> *self, ...)`
- **モジュール宣言**: モジュール `<mod>` の型・関数は `batt_m_<mod>_<name>`（非公開関数は `static batt_m_<mod>_fn_<name>`）としてマングリングし、依存グラフ（DAG）のトポロジカル順に 1 本の C23 ソースへ統合出力する。
- **構造体・列挙型メソッド**: 型 `T` のメソッド `T.f` / `T.#f` は `static <ret> <T の C 名>_<f>(batt_arena *arena, [const] <T の C 名> *self, ...)` として生成する。
- **内部関数**: メイン `.bt` 内の非入口関数は `static` とし、`batt_fn_<name>(batt_arena *arena, ...)` として生成する。
- **エフェクト分離子**: 仮引数・実引数の `;` は C23 側では通常の引数区切り `,` として展開する。
- **`keep` のディープコピー**: ポインタ、スライスおよび `text`（構造体・タグ付き列挙型内のフィールド・ペイロードを含む）に対して親レーンへ再帰コピーするヘルパーを生成する。
- **スライス境界・範囲検査**: 添字アクセス（`a[i]`・`a[i] = v`）、部分スライス（`a[s:e]`・`text[s:e]`）、`text.byte`、`i64.to_u8`、および長さ指定確保（`new [init; len]`）では、CBMC 検証時に `__CPROVER_assert`、通常ビルド時にも既定で実行時検査を行い、違反時は呼び出し元の `.bt` の位置とメッセージを標準エラー出力へ出して `abort()` する。明示的に `--unchecked`（`-DBATT_UNCHECKED`）を指定した場合のみ通常ビルドの実行時検査を無効化できる。
- **ソース位置情報（`#line`）**: `build`・`run`・`verify` で生成する C23 ソースおよび共通ヘッダには `#line` ディレクティブを出力する（関数の先頭、各文、`requires` / `ensures` / `invariant` / `where` には元の `.bt` / `.bh` / `.bp` の位置を、自動生成した補助関数・ハーネスには `<batt generated>`、ランタイムには `<batt runtime>` を出力する）。`emit` の出力には `#line` を入れない。

## バックエンド

### ビルド（Clang）

生成した共通ヘッダ（`.h`）とアプリケーションの C23 ソースを、
`platform.toml` の `impl` および `[build]` 設定と合わせて **Clang**（`-std=c23`）でコンパイル・リンクする。

### 形式検証（CBMC）

生成した C23 コードに対して **CBMC** で有界モデル検査を行う。
既定で `--bounds-check`・`--pointer-check`・`--signed-overflow-check`・`--div-by-zero-check`・`--unwinding-assertions` を有効化する。
検証は既定（普段使いの `[verify]`）と CI 用（`--ci`、`[verify.ci]` + `-DBATT_VERIFY_CI`）の 2 段階を切り替えられる。

- **契約（`requires` / `ensures`）および精緻型（`where`）の変換**: すべて `#ifdef __CPROVER__` 内に生成し、通常ビルド（Clang）の実行時オーバーヘッドをゼロに保つ。
  - 関数入口では `requires` および精緻型仮引数の `where` 述語を `__CPROVER_assume(...)` として展開する。
  - 精緻型を期待する位置（`let`・代入・実引数・`return`）では `where` 述語を `__CPROVER_assert(..., "refinement failed")` として展開する。
  - `return` の直前では戻り値を一時変数 `result` に評価し、`ensures` を `__CPROVER_assert(..., "ensures failed")` として展開する。
  - 呼び出し側では呼び出し先の `requires` を呼び出し前に `__CPROVER_assert(..., "requires failed")` で検査し、プラットフォーム操作の `ensures` および精緻型戻り値の `where` 述語を呼び出し後に `__CPROVER_assume(...)` として仮定する。
- **ループ不変条件（`invariant`）の変換**:
  - `invariant` を持つ `while` には `#ifdef __CPROVER__` 内に `__CPROVER_loop_invariant(...)` およびループ内で代入されるローカル変数から自動生成した `__CPROVER_assigns(...)` を出力する。
  - `invariant` を含む検証単位では、`goto-cc` → `goto-instrument --dfcc main --apply-loop-contracts` → `cbmc` のパイプラインで帰納法によるループ契約検証を行う。
- **モジュラー検証（関数単位の分割検証）と再帰呼び出しの契約置換**:
  - 純粋関数（`;` のない関数）はそれぞれ個別の CBMC ハーネス（固定バッファアリーナ付き）で単体検証し、途中で失敗があっても残りの関数の検証を継続して最後に集計と結果（`VERIFICATION SUCCESSFUL` / `VERIFICATION SUCCESSFUL (pure functions only)` / `VERIFICATION INCOMPLETE` / `VERIFICATION FAILED`）を出力する。
  - 呼び出しグラフの強連結成分（SCC）により自己再帰・相互再帰（メソッドを含む）を検出し、検証時は再帰関数へのすべての呼び出し（非再帰関数および `main` からの呼び出しを含む）を契約スタブへ置き換える（呼び出し前に `requires` と仮引数の `where` を assert し、戻り値は非決定値に `where` と `ensures` を assume する）。本体を実行するのは、その関数自身の検証ハーネスが最初に呼ぶときのみである。
  - 再帰関数の検証は停止性を検査しない部分正当性であり、結果行に `partial` を付記する。`mut T*` / `mut T[]` 引数を持つ再帰関数、更新メソッド（`#`）の再帰、エフェクト引数（`;`）を持つ再帰関数、およびこれらへ到達する関数（`main` を含む）は `UNVERIFIED` とし、全体結果を `VERIFICATION INCOMPLETE`（終了コード非 0）とする。
  - モックあり時の全体検証（`main`）では、`mut T*` / `mut T[]` 引数および更新レシーバを持たない純粋ループ関数（契約または精緻型戻り値あり）のみを契約要約スタブへ差し替える（`mut` 引数を持つ関数は本体を展開する）。
  - 所要時間が閾値を超えた関数やタイムアウトした関数に `invariant` 未指定のループがある場合、該当行と改善ヒントを出力する。
- **検証失敗位置の解決**: CBMC を `--json-ui --trace` で実行し、失敗地点が `.bt` / `.bh` / `.bp` 以外（`<batt runtime>` や `<batt generated>`）の場合はコールスタック上の最も内側にあるユーザーソース位置を採用して `<file>:<line>: <message>` 形式で表示する（同一位置の重複は 1 件にまとめる）。生の CBMC 出力は既定で抑制し、`--verbose` 指定時に表示する。
- **モックあり**: `platform.toml` の `mock`（または `--mock` 指定）と生成 C23 コードを CBMC に渡し、純粋関数の単体検証に加えて `main` を起点にアプリケーション全体を検証する。
- **モックなし**: エフェクトを持たない純粋関数（`;` のない関数）のみを個別に検証し、エフェクト関数および入口関数が未検証であることは結果に明記する。

検証結果には、対象とした性質・検証範囲（モック有無）・ループの展開上限・入力長上限（`max_len`）・再帰型の生成深さ上限（`max_depth`）を明記する。
