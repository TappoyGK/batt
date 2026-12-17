# batt CLI 仕様

`batt` は batt プログラムの検査、ビルド、実行、および C コード生成を行う単一のコマンドラインツールである。

## 基本形式

```text
batt <command> [options] <file> [-- <args>...]
```

第一引数でサブコマンドを指定し、振る舞いを切り替える。

## サブコマンド

| コマンド | 概要 |
| --- | --- |
| `check <file.bt>` | 字句・構文・型・エフェクト分離・未使用エフェクト・網羅性・アリーナ寿命を検査する（Clang は起動しない） |
| `build <file.bt>` | C23 へ変換し、プラットフォーム実装と合わせて Clang でコンパイル・リンクする |
| `run <file.bt>` | `build` した実行ファイルをそのまま実行する。`--` 以降の引数を実行ファイルへ渡す |
| `emit <file.bp\|file.bt>` | `.bp` からプラットフォーム C ヘッダ（`.h`）、または `.bt` から分割 C23 ファイル群（`-o <dir>`）を出力する |

## プラットフォームの解決

`check`・`build`・`run` および `.bt` に対する `emit` では、ソースファイル先頭の `platform <name>` に対応するフォルダを検索パスから探索する。

探索順は次の通りである。

1. `-P` / `--platform-path` で指定されたディレクトリ（指定順）
2. 環境変数 `BATT_PLATFORM_PATH`（`:` 区切り、先頭優先）
3. カレントディレクトリ（上記がいずれも未指定の場合）

検索パス内の `<dir>/<name>/platform.toml` が見つかった最初のフォルダを採用し、`platform.toml` の `name` が `<name>` と一致することを検証する。フォルダ構成および `platform.toml` の仕様は [platform.md](platform.md) を参照。

## 共通オプション

| オプション | 説明 |
| --- | --- |
| `-P, --platform-path <dir>` | プラットフォーム検索パスを追加する（複数回指定可） |
| `--cc <path>` | 使用する Clang バイナリを指定する（既定: `PATH` 上の `clang`） |
| `-h, --help` | ヘルプを表示する |
| `-V, --version` | バージョンを表示する |

## サブコマンド固有オプション

### `build`

| オプション | 説明 |
| --- | --- |
| `-o, --output <path>` | 出力バイナリのパスを指定する |
| `--no-contracts` | 契約・精緻型（`requires` / `ensures` / `where`）の実行時検査のみを無効化する（`-DBATT_NO_CONTRACTS`）。境界・オーバーフロー・ゼロ除算の安全性検査は残る |
| `--unchecked` | 契約・精緻型に加えて、境界・範囲・オーバーフロー・ゼロ除算の安全性検査もすべて無効化する（`-DBATT_UNCHECKED`） |

`platform.toml` の `impl` と `[build]`（`pkg_config`・`cflags`・`ldflags`・OS 別設定）を用いて Clang でコンパイル・リンクする。既定では契約・精緻型および安全性検査（境界・範囲・オーバーフロー・ゼロ除算）が有効で、違反時は元の `.bt` / `.bh` / `.bp` 位置とメッセージを標準エラー出力へ出して `abort()` する。無効化オプションは単に検査を省くだけであり、コンパイラへの最適化仮定（`assume` 等）には用いない。

### `run`

| オプション | 説明 |
| --- | --- |
| `--no-contracts` | 契約・精緻型の実行時検査のみを無効化する（`-DBATT_NO_CONTRACTS`） |
| `--unchecked` | 契約・精緻型および安全性検査をすべて無効化する（`-DBATT_UNCHECKED`） |

`build` と同様に一時バイナリを生成して実行する。`--` 以降の引数はそのままアプリケーションの実行バイナリへ渡される。終了コードは実行したアプリケーションの終了コードを返す。

### `emit`

| オプション | 説明 |
| --- | --- |
| `-o, --output <path\|dir>` | `.bp` 時は出力先ファイルパス（省略時は標準出力）。`.bt` 時は出力先ディレクトリ（必須） |

- `.bp` を渡した場合はプラットフォーム共通 C ヘッダ（`.h`）を出力する。プラットフォーム作者が単独で `impl/` や `mock/` を実装する際のヘッダ生成に用いる。
- `.bt` を渡した場合は `-o <dir>` で指定したディレクトリへ分割 C23 ファイル群（`<platform>.h`, `_batt_plat.h`, 各モジュールの `mod_<name>.h` / `mod_<name>.c`, `main.c`）を出力する。`build` / `run` と同一のコード生成経路を用い、`emit` の出力には `#line` ディレクティブを含めない。

## 使用例

```sh
# 静的検査のみ
batt check hello.bt -P ./platforms

# ビルドして実行（-- 以降はアプリへの引数）
batt run hello.bt -P ./platforms -- --verbose

# バイナリを出力（全検査あり / 契約のみ無効化 / 全検査無効化）
batt build hello.bt -P ./platforms -o ./hello
batt build --no-contracts hello.bt -P ./platforms -o ./hello
batt build --unchecked hello.bt -P ./platforms -o ./hello

# プラットフォーム宣言から共通ヘッダを生成
batt emit ./platforms/hello/hello.bp -o ./platforms/hello/hello.h

# 分割 C23 ソース群を出力
batt emit -P ./platforms -o ./out hello.bt
```
