# batt プラットフォームの実装

[言語仕様](spec.md) で定めるプラットフォームを C23 で実装する。
プラットフォームの作者は、型・入口関数・操作を宣言する `.bp`、
実行を制御する C の `main` および操作の本体を定義する `.c`、
必要に応じてテスト用モックの `.c`、およびこれらをまとめるマニフェスト `platform.toml` を
1 つのフォルダに収めて提供する。

## プラットフォームの構成

プラットフォームは検索パス配下にプラットフォーム名と同じ名前のフォルダとして配置する。

```text
<search-path>/<name>/
  platform.toml    # マニフェスト（必須）
  <name>.bp        # プラットフォーム宣言（必須）
  impl/            # 実行用 C23 実装（必須）
    ...
  mock/            # テスト用モック（任意）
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
| `mock` | 任意 | テスト用モック C ソースファイルの配列（省略可） |
| `[build].pkg_config` | 任意 | `pkg-config` で解決する外部 C ライブラリ名の配列 |
| `[build].cflags` / `ldflags` | 任意 | Clang に渡す追加フラグ（`[build.macos]` / `[build.linux]` 等で OS 別指定可） |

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
```

`build` / `run` 時は `pkg-config` 等の依存を解決して `impl` を Clang でリンクする。

## 例 — `hello`

以下では、標準 C ライブラリだけで完結する `hello` プラットフォームを例に、
プラットフォーム実装と生成コードの関係を示す。

### マニフェスト（`hello/platform.toml`）

```toml
name = "hello"
version = "0.1.0"
bp = "hello.bp"
impl = ["impl/hello.c"]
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

## ビルドと実行

- **ビルド・実行**: `platform.toml` の `impl` と `[build]` 設定を用いて、プラットフォームとアプリケーションの生成 C ソースを Clang でコンパイル・リンクする。既定では契約（`requires` / `ensures` / `where`）および境界・範囲検査が実行時に有効であり、`--unchecked` 指定時のみ無効化される。
