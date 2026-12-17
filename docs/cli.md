# batt CLI 仕様

`batt` は batt パッケージ（`batt.toml`）の検査、ビルド、実行、および C23 コード生成を行う単一のコマンドラインツールである。

## 基本形式

```text
batt <command> [options] [dir|batt.toml] [-- <args>...]
```

第一引数でサブコマンドを指定する。ターゲット（パッケージディレクトリまたは `batt.toml` パス）を省略した場合はカレントディレクトリ（`.`）の `batt.toml` を対象とする。

## サブコマンド

| コマンド | 概要 |
| --- | --- |
| `check [dir]` | パッケージおよび依存グラフの字句・構文・型・エフェクト分離・網羅性・アリーナ寿命を検査する（Clang は起動しない） |
| `build [dir]` | アプリパッケージを C23 へ変換し、プラットフォーム実装・`[build]` 設定と合わせて Clang でコンパイル・リンクする |
| `run [dir]` | `build` した実行ファイルをそのまま実行する。`--` 以降の引数を実行ファイルへ渡す |
| `emit [dir\|file.bp]` | `app` パッケージからは分割 C23 ファイル群（`-o <dir>` 必須）、`platform` パッケージまたは `.bp` からは共通 C ヘッダ（`.h`）を出力する |
| `version` | バージョンを表示する |

## パッケージ解決（`batt.toml`）

すべてのビルド・検査・実行は `batt.toml` を起点とする。プラットフォームおよび外部ライブラリは `batt.toml` の `[dependencies.<name>]`（`path = "..."`）によって明示的に解決する。パッケージマニフェストの詳細は [platform.md](platform.md) を参照。

## 共通オプション

| オプション | 説明 |
| --- | --- |
| `-h, --help` | ヘルプを表示する |
| `-v, --version` | バージョンを表示する |

## サブコマンド固有オプション

### `build`

| オプション | 説明 |
| --- | --- |
| `-o <path>` | 出力バイナリのパスを指定する（省略時は `[package].name`） |
| `--no-contracts` | 契約・精緻型（`requires` / `ensures` / `where`）の実行時検査のみを無効化する（`-DBATT_NO_CONTRACTS`）。境界・オーバーフロー・ゼロ除算の安全性検査は残る |
| `--unchecked` | 契約・精緻型に加えて、境界・範囲・オーバーフロー・ゼロ除算の安全性検査もすべて無効化する（`-DBATT_UNCHECKED`） |

### `run`

| オプション | 説明 |
| --- | --- |
| `--no-contracts` | 契約・精緻型の実行時検査のみを無効化する（`-DBATT_NO_CONTRACTS`） |
| `--unchecked` | 契約・精緻型および安全性検査をすべて無効化する（`-DBATT_UNCHECKED`） |

`build` と同様に一時バイナリを生成して実行する。`--` 以降の引数はそのままアプリケーションの実行バイナリへ渡される。終了コードは実行したアプリケーションの終了コードを返す。

### `emit`

| オプション | 説明 |
| --- | --- |
| `-o <path\|dir>` | `platform` / `.bp` 時は出力先ファイルパス（省略時は標準出力）。`app` 時は出力先ディレクトリ（必須） |

- `platform` パッケージまたは `.bp` ファイルを渡した場合はプラットフォーム共通 C ヘッダ（`.h`）を出力する。
- `app` パッケージを渡した場合は `-o <dir>` へ分割 C23 ファイル群（`<platform>.h`, `_batt_plat.h`, 各モジュールの `mod_<name>.h` / `mod_<name>.c`, `main.c`）を出力する。`emit` の出力には `#line` ディレクティブを含めない。

## 使用例

```sh
# 静的検査のみ
batt check examples/hello

# ビルドして実行（-- 以降はアプリへの引数）
batt run examples/loc -- compiler

# バイナリを出力（全検査あり / 契約のみ無効化 / 全検査無効化）
batt build -o ./tmp/batt compiler
batt build --no-contracts -o ./tmp/batt compiler
batt build --unchecked -o ./tmp/batt compiler

# プラットフォームパッケージから共通ヘッダを生成
batt emit platforms/sys -o sys.h

# 分割 C23 ソース群を出力
batt emit -o ./out compiler
```
