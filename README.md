# Batt

Batt はモジュールの公開契約に基づいてソースを検査し、C23 を生成する。v0.1.0 のコンパイラは Rust 製で、実行時の領域管理と固定の `std:cli` は C で実装している。

[言語仕様](docs/spec.md) · [Suz との対応とレビューでの決定](docs/spec-review.md) · [仕様例と検証手順](docs/verification.md) · [版ごとの開発計画](PLAN.md)

## 最小の入口を検査する

Rust 2024 対応のツールチェーンを使い、リポジトリのルートで実行する。Rust 製コンパイラに外部クレートの依存はない。

```sh
cargo build --offline
./target/debug/batt check cases/entry/minimal/main.bt
```

入口には `platform std:cli` と `fn main(io: mut Cli, args: ref [text]) -> u8 or CliError` を書く。仮引数名は変更できる。整数リテラルの型は文脈から決め、手がかりがなければ `i64` とする。[折り返し](cases/values/wrap64/main.bt)、[反復中の範囲の証明](cases/numeric/prove/main.bt)、[参照とメソッド](cases/memory/methods/main.bt)、[追記と過去の文字列](cases/standard/views/main.bt) に実行できる例がある。

`check` は成功時に終了コード0を返す。警告があるときは位置と規則 ID を標準エラーに表示する。ソースの誤りは1、使い方・入出力・ツールの起動失敗は2、内部エラーは3、起動した C コンパイラの失敗は4を返す。ソースの診断は標準エラーに出す。行と列は1から数え、列の単位は Unicode スカラー値とする。

```text
cases/entry/overflow/main.bt:4:12: integer literal is out of range for u8 [lit.range]
```

## 実行ファイルを作る

```sh
./target/debug/batt build cases/entry/minimal/main.bt -o target/example
./target/example
```

この例は何も表示せず、`return 7` の指定どおり終了コード7を返す。`build` は `--cc` で指定した C コンパイラを使う。省略時は `PATH` から `cc` を探し、環境変数 `CC` は参照しない。`-o` は必須。最適化は `-O0` が既定で `-O2` を選べる。`--force` を付けた場合に限り、成功後に既存の通常ファイルを置換する。入力の別名やシンボリックリンクは置換できない。

## C を取り出す

```sh
./target/debug/batt emit-c cases/entry/minimal/main.bt -o target/example-c
```

`emit-c` は新しいディレクトリに `main.c`、`batt_cli.h`、`runtime.c`、`cli.c`、`cc-args.txt` を出力する。`-o` は必須。既存ディレクトリへの上書きは拒否する。

このディレクトリを別の場所へ移しても、そこを作業ディレクトリとして `cc-args.txt` の各行をそのまま1引数ずつ `cc` に渡すと `program` を作れる。現在の引数は次のコマンドに対応する。

```sh
cc -I. -std=c23 -O0 main.c runtime.c cli.c -o program
```

共通の C とヘッダーは Rust 版のビルド時に埋め込む。入口で処理しなかった `CliError` は終了コード1となる。プログラム固有の診断には `io.*#stderr(message) or fail` を使う。

## Batt で書いた式の翻訳プログラム

[翻訳プログラム](examples/translate/main.bt)は入力を字句に分け、構文木と記号表を組み立てて C のソースを生成する。出力先の親ディレクトリに一時領域を作り、`cc` が正常終了したときに実行ファイルを置換する。

```sh
./target/debug/batt build examples/translate/main.bt -o target/translate
./target/translate examples/translate/input.expr target/translated
./target/translated
```

[入力例](examples/translate/input.expr)では `base = 6;` と `extra = 2 * 3;` を定義する。最後の式 `(base + 1) * extra` の結果が終了コード42になる。入力言語は符号なし64ビットの十進数、ASCII の識別子、括弧、加減乗算を扱い、最後の式の下位8ビットを返す。名前の重複、未定義名、範囲外の数、構文の誤りでは行・列を表示して終了コード1を返す。再実行時は翻訳プログラム自身を作り直す場合だけ最初のコマンドに `--force` を付ける。

## 検証

```sh
cargo fmt --all --check
cargo clippy --offline --all-targets -- -D warnings
cargo test --offline
cargo build --offline
python3 -m unittest discover -s tools
python3 tools/check_cases.py target/debug/batt
python3 tools/check_bundles.py target/debug/batt --sanitize
```

Python のテストは標準ライブラリを使う。ビルドの結合テストには C23 対応の `cc` が必要になる。`tools/test_build.py` は `BATT` 環境変数で検証対象を切り替えられる。

`cases/entry/` は開発計画の入口宣言と整数の範囲に対応する。`tools/check_cases.py` は各ディレクトリの `main.bt` を検査し、`expect.json` の `ok` または診断の種類・行・列と照合する。`run N` は実行ファイルを作り、終了コード N と出力の有無まで検査する。実行するコンパイラは最後の引数で切り替える。
