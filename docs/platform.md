# batt パッケージマニフェスト（`batt.toml`）とプラットフォーム

batt では、アプリケーション（`app`）、ライブラリ（`lib`）、プラットフォーム（`platform`）、およびエフェクト（`effect`）のすべてを共通のマニフェスト **`batt.toml`** で定義する。

## パッケージ種別と `batt.toml`

すべてのパッケージはルートディレクトリに `batt.toml` を持つ。

### `[package]` セクション（必須・全種別共通）

| 項目 | 必須 | 意味 |
| --- | --- | --- |
| `name` | 必須 | パッケージ名 |
| `version` | 必須 | パッケージのバージョン（SemVer） |
| `kind` | 必須 | パッケージ種別（`"app"` / `"lib"` / `"platform"` / `"effect"`） |

### `[app]` セクション（`kind = "app"` 時必須）

| 項目 | 必須 | 意味 |
| --- | --- | --- |
| `entry` | 必須 | エントリ `.p.bt` ファイルの相対パス（例: `"main.p.bt"`） |
| `platform` | 必須 | 使用するプラットフォーム名（`[dependencies.<platform>]` にも宣言必須） |

### `[platform]` セクション（`kind = "platform"` 時必須）

| 項目 | 必須 | 意味 |
| --- | --- | --- |
| `def` | 必須 | `.platform.bt` ファイルの相対パス（`use` と `entry fn` のみ宣言） |
| `impl` | 必須 | 実行用 C23 ソースファイルの配列 |
| `mock` | 任意 | テスト用モック C ソースファイルの配列 |

### `[effect]` セクション（`kind = "effect"` 時必須）

| 項目 | 必須 | 意味 |
| --- | --- | --- |
| `def` | 必須 | `.effect.bt` ファイルの相対パス（`effect`・型・操作・`extern C {}` を宣言） |
| `impl` | 必須 | 実行用 C23 ソースファイルの配列 |
| `mock` | 任意 | テスト用モック C ソースファイルの配列 |

### `[dependencies.<name>]` セクション（任意）

依存するライブラリまたはプラットフォームを標準テーブル記法で宣言する。`path` はその `batt.toml` があるディレクトリからの相対パスで解決され、遷移先の `[package].name` と `<name>` が一致しなければならない。

```toml
[dependencies.sys]
path = "../platforms/sys"

[dependencies.mylib]
path = "../mylib"
```

### `[build]` / `[build.<os>]` セクション（任意）

- `pkg_config`: `pkg-config` で解決する外部 C ライブラリ名の配列
- `cflags` / `ldflags`: Clang に渡す追加フラグ（`[build.macos]` / `[build.linux]` 等で OS 別指定可）

## プラットフォームの構成

```text
<platform-pkg>/
  batt.toml          # マニフェスト（kind = "platform"）
  <name>.platform.bt # プラットフォーム宣言（use + entry fn）
  impl/              # 実行用 C23 エントリ実装（必須）
  mock/              # テスト用モック（任意）
  modules/           # プラットフォーム同梱の batt モジュール（任意: *.h.bt / *.bt / *.ph.bt / *.p.bt）

<effect-pkg>/
  batt.toml          # マニフェスト（kind = "effect"）
  <name>.effect.bt   # エフェクト宣言（effect・型・操作・extern C {}）
  impl/              # 実行用 C23 実装（必須）
  mock/              # テスト用モック（任意）
```

#### 外部 C ライブラリを使うプラットフォームの例（`sdl_app/batt.toml`）

```toml
[package]
name = "sdl_app"
version = "0.1.0"
kind = "platform"

[platform]
def = "sdl_app.platform.bt"
impl = ["impl/main.c"]
mock = ["mock/main.c"]

[dependencies.sdl]
path = "../effects/sdl"

[build]
pkg_config = ["sdl3"]

[build.macos]
ldflags = ["-framework", "Cocoa"]
```

## 例 — `hello`

### エフェクト宣言（`effects/cli/cli.effect.bt`）

```batt
effect Cli

fn Cli.program_name() -> text
fn Cli.arg_count() -> i64
    ensures result >= 0
fn Cli.arg(index: i64) -> text
    requires index >= 0
fn Cli.#print(value: text)
fn Cli.#println(line: text)
fn Cli.#eprint(value: text)
fn Cli.#eprintln(line: text)

extern C {
    batt_cli_Cli *batt_cli_create(int argc, char **argv);
    void batt_cli_destroy(batt_cli_Cli *cli);
}
```

### プラットフォーム側（`examples/hello/platform/batt.toml` / `hello.platform.bt`）

```toml
[package]
name = "hello"
version = "0.1.0"
kind = "platform"

[platform]
def = "hello.platform.bt"
impl = ["impl/hello.c"]

[dependencies.cli]
path = "../../../effects/cli"
```

```batt
use cli

entry fn cli_main(c: mut cli.Cli*;) -> i64
```

### アプリ側（`examples/hello/batt.toml` / `hello.p.bt`）

```toml
[package]
name = "hello_app"
version = "0.1.0"
kind = "app"

[app]
entry = "hello.p.bt"
platform = "hello"

[dependencies.hello]
path = "platform"
```

```batt
platform hello

impl fn cli_main(c: mut cli.Cli*;) -> i64 {
    c->#println("Hello, world!")
    return 0
}
```

## 共通ヘッダと呼び出しの方向

[トランスパイラ](impl.md) は `cli.effect.bt` からエフェクト共通ヘッダ `cli.h`、`hello.platform.bt` からプラットフォーム共通ヘッダ `hello.h`、`hello.p.bt` から入口関数 `cli_main` の定義を含む C ソースを生成する。
エフェクト作者が書く `effects/cli/impl/cli.c`、プラットフォーム作者が書く `impl/hello.c`、および生成した C ソースは同じヘッダを読み込む。これにより、C 実装と Batt 側の宣言・呼び出しを同じヘッダに照らして検査できる。

| 宣言 | 呼び出す側 | 実装する側 | 例 |
| --- | --- | --- | --- |
| `.platform.bt` の `entry fn` | プラットフォーム（`impl/`・`mock/`） | アプリケーション（`hello.p.bt` の `impl fn`） | `cli_main` |
| `.effect.bt` の操作 `fn` | アプリケーション（`.p.bt`） | エフェクト（`effects/cli/impl/`） | `Cli.#println`, `Cli.program_name` |
| `.effect.bt` の `extern C {}` | プラットフォームの C 実装のみ（Batt からは不可） | エフェクト（`effects/cli/impl/`） | `batt_cli_create`, `batt_cli_destroy` |

入口関数をいつ何回呼び出し、戻り値をどう扱うかはプラットフォームが決める。

## C23 への変換例

[処理系設計](impl.md) の C23 変換規約に従い、`cli.effect.bt`・`hello.platform.bt` から `cli.h`・`hello.h` を生成する例を示す。

| Batt 側の宣言 | 生成する C ヘッダの宣言 |
| --- | --- |
| `effect Cli`（`cli.effect.bt`） | `typedef struct batt_cli_Cli batt_cli_Cli;` |
| `fn Cli.#println(line: text)`（`cli.effect.bt`） | `void batt_cli_Cli_println(batt_arena *arena, batt_cli_Cli *self, batt_text line);` |
| `entry fn cli_main(c: mut cli.Cli*;) -> i64`（`hello.platform.bt`） | `int64_t batt_cli_main(batt_arena *arena, batt_cli_Cli *c);` |

引数のエフェクト分離子 `;` は C23 側では通常の引数区切り `,` として展開され、第 1 引数には暗黙の `batt_arena *arena` が付与される。

プラットフォーム側の `examples/hello/platform/impl/hello.c` では、エフェクトの `extern C {}` で公開されたライフサイクル関数を用いて `main` を定義する。

```c
#include "hello.h"

int main(int argc, char **argv) {
    batt_arena arena = batt_arena_init_growable(4096);
    batt_cli_Cli *cli = batt_cli_create(argc, argv);
    int64_t code = batt_cli_main(&arena, cli);
    batt_cli_destroy(cli);
    batt_arena_destroy(&arena);
    return (int)code;
}
```

`main` が `batt_cli_main(&arena, cli)` を呼ぶと、アプリケーション側の入口関数は既定のアリーナと `cli` へのポインタを受け取る。
`hello.p.bt` 内の `c->#println("Hello, world!")` は `batt_cli_Cli_println(arena, c, ...)` に変換され、
エフェクト側の操作に同じアリーナとアドレスが渡る。`batt_cli_main` が返した終了コードをどう扱うかは `impl/hello.c` の `main` が定める。

## ビルドと実行

- **ビルド・実行**: 各パッケージの `batt.toml`（`[platform].impl`・`[effect].impl`・`[build]` 設定）を用いて、エフェクト・プラットフォーム・アプリケーションの C23 ソースを Clang でコンパイル・リンクする。既定では契約（`requires` / `ensures` / `where`）および境界・範囲・オーバーフロー検査が実行時に有効であり、`--no-contracts` で契約・精緻型のみ、`--unchecked` で全検査を無効化できる。
