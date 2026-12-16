# batt CLI 仕様

`batt` は batt プログラムの検査、ビルド、実行、形式検証、および C コード生成を行う単一のコマンドラインツールである。

## 基本形式

```text
batt <command> [options] <file> [-- <args>...]
```

第一引数でサブコマンドを指定し、振る舞いを切り替える。

## サブコマンド

| コマンド | 概要 |
| --- | --- |
| `check <file.bt>` | 字句・構文・型・エフェクト分離・未使用エフェクト・網羅性を検査する（Clang・CBMC は起動しない） |
| `build <file.bt>` | C23 へ変換し、プラットフォーム実装と合わせて Clang でコンパイル・リンクする |
| `run <file.bt>` | `build` した実行ファイルをそのまま実行する。`--` 以降の引数を実行ファイルへ渡す |
| `verify <file.bt>` | C23 へ変換し、CBMC で有界モデル検査を実行する |
| `emit <file.bp\|file.bt>` | `.bp` から共通 C ヘッダ（`.h`）、または `.bt` から生成 C23 ソース（`.c`）を出力する |

## プラットフォームの解決

`check`・`build`・`run`・`verify` および `.bt` に対する `emit` では、ソースファイル先頭の `platform <name>` に対応するフォルダを検索パスから探索する。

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
| `--cbmc <path>` | 使用する CBMC バイナリを指定する（既定: `PATH` 上の `cbmc`） |
| `-h, --help` | ヘルプを表示する |
| `-V, --version` | バージョンを表示する |

## サブコマンド固有オプション

### `build`

| オプション | 説明 |
| --- | --- |
| `-o, --output <path>` | 出力バイナリのパスを指定する |
| `--unchecked` | 通常ビルドの実行時境界・範囲検査を無効化する（`-DBATT_UNCHECKED`） |

`platform.toml` の `impl` と `[build]`（`pkg_config`・`cflags`・`ldflags`・OS 別設定）を用いて Clang でコンパイル・リンクする。既定では境界・範囲検査が有効で、違反時は呼び出し元の `.bt` 位置とメッセージを標準エラー出力へ出して `abort()` する。

### `run`

| オプション | 説明 |
| --- | --- |
| `--unchecked` | 通常ビルドの実行時境界・範囲検査を無効化する（`-DBATT_UNCHECKED`） |

`build` と同様に一時バイナリを生成して実行する。`--` 以降の引数はそのままアプリケーションの実行バイナリへ渡される。終了コードは実行したアプリケーションの終了コードを返す。

### `verify`

| オプション | 説明 |
| --- | --- |
| `--ci` | CI 用の重い検証プロファイル（`platform.toml` の `[verify.ci]`）を使用し、CBMC へ `-DBATT_VERIFY_CI` を渡す |
| `--unwind <n>` | CBMC のループ展開上限を指定する（`platform.toml` の `[verify]` / `[verify.ci]` より優先） |
| `--max-len <n>` | 純粋関数ハーネスが生成する `text`・スライス入力の最大長を指定する（`[verify].max_len` / `[verify.ci].max_len` より優先） |
| `--timeout <sec>` | 1 検証単位あたりのタイムアウト秒数を指定する |
| `--mock <path>` | プラットフォーム付属の `mock` の代わりに、指定したモック C ソースファイルを使用する（複数回指定可） |
| `--verbose` | 検証失敗時に CBMC の生出力（JSON トレース等）も合わせて表示する |
| `--cbmc-arg <arg>` | CBMC へそのまま渡す追加引数（複数回指定可） |

`verify` は純粋関数（`;` のない関数）を関数単位で単体検証し、各検証単位の所要時間、検証範囲（モック有無・プロファイル・`unwind`・`max_len`・`max_depth`）、および重いネストループが検出された場合の改善ヒントを表示する。1 つの関数が失敗しても残りの関数の検証を継続し、最後に集計結果を表示する。

- 検証に失敗した場合は、CBMC のトレースから失敗地点または呼び出し元の `.bt` / `.bh` / `.bp` 位置を特定して `<file>:<line>: <message>` 形式で表示する（同一位置の重複は 1 件にまとめる）。
- 再帰関数の検証結果行には部分正当性であることを示す `partial` が付記される。検証対象外の再帰関数（`mut` 引数・更新メソッド `#`・エフェクト引数）およびそれらに到達する関数（`main` を含む）は理由付きで `UNVERIFIED` と表示される。
- 最終結果と終了コード:
  - 1 件以上の `FAIL` または `TIMEOUT` がある場合: `VERIFICATION FAILED`（終了コード非 0）
  - 上記がなく `UNVERIFIED` がある場合: `VERIFICATION INCOMPLETE`（終了コード非 0）
  - すべて `PASS` の場合: モックありなら `VERIFICATION SUCCESSFUL`、モックなしなら `VERIFICATION SUCCESSFUL (pure functions only)`（終了コード 0）

`platform.toml` の `mock`（または `--mock`）の有無に応じて次のように動作する。

- **モックあり**: 外部 C ライブラリ（`[build]`）をリンクせず、純粋関数の単体検証とあわせて、契約要約スタブとモックを用いた `main` 起点の全体検証を行う。
- **モックなし**: エフェクトを持たない純粋関数（`;` のない関数）のみを検証し、エフェクト関数および入口関数が未検証であることを結果に明記する。

### `emit`

| オプション | 説明 |
| --- | --- |
| `-o, --output <path>` | 出力先のファイルパスを指定する（省略時は標準出力） |

- `.bp` を渡した場合は共通 C ヘッダ（`.h`）を出力する。プラットフォーム作者が単独で `impl/` や `mock/` を実装する際のヘッダ生成に用いる。
- `.bt` を渡した場合は生成 C23 ソース（`.c`）を出力する。`emit` の出力には `#line` ディレクティブを含めない。

## 使用例

```sh
# 静的検査のみ
batt check hello.bt -P ./platforms

# ビルドして実行（-- 以降はアプリへの引数）
batt run hello.bt -P ./platforms -- --verbose

# バイナリを出力
batt build hello.bt -P ./platforms -o ./hello

# CBMC による検証（普段使い / CI 用）
batt verify hello.bt -P ./platforms
batt verify hello.bt -P ./platforms --ci

# 独自モックに差し替えて検証
batt verify hello.bt -P ./platforms --mock ./test_io_error.c

# プラットフォーム宣言から共通ヘッダを生成
batt emit ./platforms/hello/hello.bp -o ./platforms/hello/hello.h
```
