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
| `test [dir]` | パッケージ配下の `*.test.bt`（直下および `tests/` 配下）を自動発見し、テストランナーをビルド・実行する（`lib` / `app` 両対応） |
| `emit [dir\|file.effect.bt]` | `app` パッケージからは分割 C23 ファイル群（`-o <dir>` 必須）、`platform` パッケージからはプラットフォーム共通 C ヘッダ、`effect` パッケージまたは `.effect.bt` からはエフェクト共通 C ヘッダを出力する |
| `version` | バージョンを表示する |

## パッケージ解決（`batt.toml`）

すべてのビルド・検査・実行は `batt.toml` を起点とする。プラットフォーム・エフェクト・外部ライブラリは `batt.toml` の `[dependencies.<name>]`（`path = "..."`）によって明示的に解決する。パッケージマニフェストの詳細は [platform.md](platform.md) を参照。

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
| `-j <N>` | 分割 C ユニットの並列コンパイル数を指定する（省略時は CPU コア数） |
| `--no-contracts` | 契約・精緻型（`requires` / `ensures` / `where`）の実行時検査のみを無効化する（`-DBATT_NO_CONTRACTS`）。境界・オーバーフロー・ゼロ除算の安全性検査は残る |
| `--unchecked` | 契約・精緻型に加えて、境界・範囲・オーバーフロー・ゼロ除算の安全性検査もすべて無効化する（`-DBATT_UNCHECKED`） |
| `--asan` | AddressSanitizer を有効にしてビルドする（`-DBATT_ASAN`）。寿命を終えた変数や解放済みアリーナ領域への読み書きを実行時に検出し、位置を出力して停止する。実行速度は低下し、解放済み領域を再利用しないため `arena fn` の呼び出しごとにメモリ使用量が増加する |

### `run`

| オプション | 説明 |
| --- | --- |
| `-j <N>` | 分割 C ユニットの並列コンパイル数を指定する（省略時は CPU コア数） |
| `--no-contracts` | 契約・精緻型の実行時検査のみを無効化する（`-DBATT_NO_CONTRACTS`） |
| `--unchecked` | 契約・精緻型および安全性検査をすべて無効化する（`-DBATT_UNCHECKED`） |
| `--asan` | AddressSanitizer を有効にしてビルドする（`-DBATT_ASAN`）。寿命を終えた変数や解放済みアリーナ領域への読み書きを実行時に検出し、位置を出力して停止する。実行速度は低下し、解放済み領域を再利用しないため `arena fn` の呼び出しごとにメモリ使用量が増加する |

`build` と同様に一時バイナリを生成して実行する。`--` 以降の引数はそのままアプリケーションの実行バイナリへ渡される。終了コードは実行したアプリケーションの終了コードを返す。

### `test`

| オプション | 説明 |
| --- | --- |
| `-j <N>` | 分割 C ユニットの並列コンパイル数を指定する（省略時は CPU コア数） |
| `--asan` | AddressSanitizer を有効にしてビルドする（`-DBATT_ASAN`）。寿命を終えた変数や解放済みアリーナ領域への読み書きを実行時に検出し、位置を出力して停止する。実行速度は低下し、解放済み領域を再利用しないため `arena fn` の呼び出しごとにメモリ使用量が増加する |

パッケージ直下および `tests/` 配下の `*.test.bt` を収集し、テストごとに独立したアリーナ＋プロセス分離で実行する。`kind = "lib"` パッケージもプラットフォーム宣言なしでそのままテストできる。全件通過時は終了コード 0、1 件以上失敗時は終了コード 1 を返す。

### `emit`

| オプション | 説明 |
| --- | --- |
| `-o <path\|dir>` | `platform` / `effect` / `.effect.bt` 時は出力先ファイルパス（省略時は標準出力）。`app` 時は出力先ディレクトリ（必須） |

- `platform` パッケージを渡した場合はプラットフォーム共通 C ヘッダ（`.h`）を、`effect` パッケージまたは `.effect.bt` ファイルを渡した場合はエフェクト共通 C ヘッダ（`.h`）を出力する。
- `app` パッケージを渡した場合は `-o <dir>` へ分割 C23 ファイル群（各エフェクトの `<effect>.h`, `<platform>.h`, `_batt_plat.h`, 各モジュールの `mod_<name>.h` / `mod_<name>.c`, `main.c`, および `embed` 対象があれば `embeds/`）を出力する。`emit` の出力には `#line` ディレクティブを含めない。

## 使用例

```sh
# 静的検査のみ
batt check examples/hello

# ビルドして実行（-- 以降はアプリへの引数）
batt run examples/loc -- compiler

# 単体テストの実行（lib / app パッケージ）
batt test modules/util
batt test modules/batt_lang
batt test examples/loc

# バイナリを出力（全検査あり / 契約のみ無効化 / 全検査無効化）
batt build -o ./tmp/batt compiler
batt build --no-contracts -o ./tmp/batt compiler
batt build --unchecked -o ./tmp/batt compiler

# 寿命切れ領域へのポインタ参照を検出する（エフェクトやプラットフォームの C 実装の検証など）
batt test --asan modules/util

# プラットフォーム・エフェクトパッケージから共通ヘッダを生成
batt emit platforms/sys -o sys.h
batt emit effects/cli -o cli.h

# 分割 C23 ソース群を出力
batt emit -o ./out compiler
```
