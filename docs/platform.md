# batt プラットフォームの実装

[言語仕様](spec.md) で定めるプラットフォームを C23 で実装する。
プラットフォームの作者は、型・入口関数・操作を宣言する `.bp`、
実行を制御する C の `main` および操作の本体を定義する `.c`、
必要に応じて CBMC 検証用モックの `.c`、およびこれらをまとめるマニフェスト `platform.toml` を
1 つのフォルダに収めて提供する。

## プラットフォームの構成

プラットフォームは検索パス配下にプラットフォーム名と同じ名前のフォルダとして配置する。

```text
<search-path>/<name>/
  platform.toml    # マニフェスト（必須）
  <name>.bp        # プラットフォーム宣言（必須）
  impl/            # 実行用 C23 実装（必須）
    ...
  mock/            # CBMC 検証用モック（任意）
    ...
  modules/         # プラットフォーム同梱の batt モジュール（任意: *.bh / *.bt）
    ...
```

### マニフェスト（`platform.toml`）

`platform.toml` はプラットフォームのメタデータ、構成ファイル、C ビルド依存、および検証設定を記述する。

| 項目 | 必須 | 意味 |
| --- | --- | --- |
| `name` | 必須 | プラットフォーム名（フォルダ名および `.bt` の `platform` 節と一致させる） |
| `version` | 必須 | プラットフォームのバージョン |
| `bp` | 必須 | `.bp` ファイルの相対パス |
| `impl` | 必須 | 実行用 C23 ソースファイルの配列 |
| `mock` | 任意 | CBMC 検証用モック C ソースファイルの配列（省略時はモック未提供とみなす） |
| `[build].pkg_config` | 任意 | `pkg-config` で解決する外部 C ライブラリ名の配列 |
| `[build].cflags` / `ldflags` | 任意 | Clang に渡す追加フラグ（`[build.macos]` / `[build.linux]` 等で OS 別指定可） |
| `[verify].unwind` | 任意 | CBMC 検証時（既定・普段使い）のループ展開上限 |
| `[verify].max_len` | 任意 | CBMC 検証時（既定）の純粋関数ハーネスが生成する `text`・スライス入力の最大長（既定: `2`） |
| `[verify.ci].unwind` | 任意 | `batt verify --ci` 実行時のループ展開上限（省略時は `[verify].unwind` を使用） |
| `[verify.ci].max_len` | 任意 | `batt verify --ci` 実行時の `text`・スライス入力の最大長（省略時は `[verify].max_len` または既定: `4`） |

#### 外部 C ライブラリを使う例（`sdl_app/platform.toml`）

```toml
name = "sdl_app"
version = "0.1.0"
bp = "sdl_app.bp"
impl = ["impl/main.c"]
mock = ["mock/main.c"]

[build]
pkg_config = ["sdl3"]

[build.macos]
ldflags = ["-framework", "Cocoa"]

[verify]
unwind = 8

[verify.ci]
unwind = 16
```

`build` / `run` 時は `pkg-config` 等の依存を解決して `impl` を Clang でリンクする。
`verify` 時は外部 C ライブラリ（SDL3 等）をリンクせず、`mock` と生成 C コードだけを CBMC に渡す。

## 例 — `hello`

以下では、標準 C ライブラリだけで完結する `hello` プラットフォームを例に、
プラットフォーム実装と生成コードの関係を示す。

### マニフェスト（`hello/platform.toml`）

```toml
name = "hello"
version = "0.1.0"
bp = "hello.bp"
impl = ["impl/hello.c"]
mock = ["mock/hello.c"]
```

### プラットフォーム宣言（`hello/hello.bp`）

```batt
effect Cli

enum CliStatus {
    Ok = 0,
    Failed = 1,
    UsageError = 64,
    IoError = 74,
}

entry fn cli_main(cli: mut Cli*;) -> CliStatus

fn Cli.program_name() -> text

fn Cli.#print(value: text)
fn Cli.#println(line: text)

fn Cli.#eprint(value: text)
fn Cli.#eprintln(line: text)

fn Cli.#flush()
fn Cli.output_status() -> CliStatus
```

### アプリケーション（`hello.bt`）

```batt
platform hello

fn cli_main(cli: mut Cli*;) -> CliStatus {
    cli->#println("Hello, world!")
    return CliStatus.Ok
}
```

## 共通ヘッダと呼び出しの方向

[トランスパイラ](impl.md) は `hello.bp` から共通の C ヘッダ（例: `hello.h`）を、
`hello.bt` から入口関数 `cli_main` の定義を含む C ソースを生成する。
プラットフォーム作者が書く `impl/hello.c`（および `mock/hello.c`）と生成した C ソースは
同じヘッダを読み込む。これにより、両者の関数定義と呼び出しを `hello.bp` に由来する
同じ宣言に照らして検査できる。

| `.bp` の宣言 | 呼び出す側 | 実装する側 | `hello.bp` の例 |
| --- | --- | --- | --- |
| `entry fn` | プラットフォーム（`impl/`・`mock/`） | アプリケーション（`hello.bt`） | `cli_main` |
| 型に属する操作 `fn` | アプリケーション（`hello.bt`） | プラットフォーム（`impl/`・`mock/`） | `Cli.#println`, `Cli.output_status` |

入口関数をいつ何回呼び出し、戻り値をどう扱うかはプラットフォームが決める。

## C23 への変換例

[処理系設計](impl.md) の C23 変換規約に従い、`hello.bp` の主な宣言から `hello.h` を生成する例を示す。

| `hello.bp` の宣言 | 生成する `hello.h` の宣言 |
| --- | --- |
| `effect Cli` | `typedef struct batt_Cli batt_Cli;` |
| `enum CliStatus { Ok = 0, ... }` | `typedef enum batt_CliStatus : int32_t { batt_CliStatus_Ok = 0, ... } batt_CliStatus;` |
| `entry fn cli_main(cli: mut Cli*;) -> CliStatus` | `batt_CliStatus batt_cli_main(batt_arena *arena, batt_Cli *cli);` |
| `fn Cli.#println(line: text)` | `void batt_Cli_println(batt_arena *arena, batt_Cli *cli, batt_text line);` |
| `fn Cli.output_status() -> CliStatus` | `batt_CliStatus batt_Cli_output_status(batt_arena *arena, const batt_Cli *cli);` |

引数のエフェクト分離子 `;` は C23 側では通常の引数区切り `,` として展開され、第 1 引数には暗黙の `batt_arena *arena` が付与される。

プラットフォーム側の `impl/hello.c` では `struct batt_Cli` の実体、各操作の本体、および `main` を定義する。

```c
#include "hello.h"

struct batt_Cli {
    // 出力ストリームや状態など
};

void batt_Cli_println(batt_arena *, batt_Cli *cli, batt_text line) {
    // line.ptr から line.len バイトを標準出力へ書き出す
}

int main(void) {
    batt_arena arena = batt_arena_init_growable(64 * 1024);
    batt_Cli cli = {0};
    batt_CliStatus status = batt_cli_main(&arena, &cli);
    batt_arena_destroy(&arena);
    return (int)status;
}
```

`main` が `batt_cli_main(&arena, &cli)` を呼ぶと、アプリケーション側の入口関数は既定のアリーナと `cli` へのポインタを受け取る。
`hello.bt` 内の `cli->#println("Hello, world!")` は `batt_Cli_println(arena, cli, ...)` に変換され、
プラットフォーム側の操作に同じアリーナとアドレスが渡る。`batt_cli_main` が返した `CliStatus.Ok`
（`batt_CliStatus_Ok`）をどう扱うかは `impl/hello.c` の `main` が定める。

## ビルドと検証

- **ビルド・実行**: `platform.toml` の `impl` と `[build]` 設定を用いて、プラットフォームとアプリケーションの生成 C ソースを Clang でコンパイル・リンクする。
- **CBMC による検証**:
  - 既定（普段使い）では `[verify]` の設定を使い、`--ci` 指定時は `[verify.ci]` の設定とマクロ `-DBATT_VERIFY_CI` を CBMC へ渡す（モック側で `#ifdef BATT_VERIFY_CI` により入力サイズ上限等を切り替えられる）。
  - `platform.toml` に `mock` が定義されている場合（または検証時に独自モックを指定した場合）は、`hello.h` に従うモックと生成 C ソースを CBMC に渡し、純粋関数および入口関数（アプリ全体）を検証する。モデルが `cli_main` を呼び出す条件と各操作の振る舞いが検証結果の前提となる。
  - `mock` が未定義の場合は、エフェクトを持たない純粋関数（`;` のない関数）のみを CBMC で検証し、エフェクト関数および入口関数が未検証であることを結果に明記する。
