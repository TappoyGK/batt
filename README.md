# Batt

v0.1.0 の[言語仕様（レビュー稿）](docs/spec.md)と、[Suz からの変更点・未決事項・先行実装との相違](docs/spec-review.md)を掲載している。以下は開発中のコンパイラの使い方である。

Batt は公開契約から利用側を検査し、C を生成する言語を目指している。現在は Rust 製コンパイラで最小の CLI プログラムをビルドできる。[開発計画](PLAN.md) に版ごとの範囲をまとめている。

## 最小の入口を検査する

Rust 2024 対応のツールチェーンを使い、リポジトリのルートで実行する。Rust 製コンパイラに外部クレートの依存はない。

```sh
cargo build --offline
./target/debug/batt check cases/entry/minimal/main.bt
```

現在は `platform std:cli` と `fn main(io: mut Cli, args: ref [text]) -> u8 or CliError` を宣言し、入口で 0〜255 の値を返す。仮引数名は変更できる。値を受け取る関数、`fix` / `var`、`if`、`while`、`loop`、`for i in lo..<hi`、`rev i in lo..=hi`、`break`、`continue`、`bool` と固定幅整数（符号付き・なしの8・16・32・64ビット）を利用できる。型指定のない整数リテラルは文脈に従い、手がかりがなければ `i64` とする。[折り返しの例](cases/values/wrap64/main.bt) と [関数とループの例](cases/values/flow/main.bt) を参照。

`check` は成功時に何も表示せず終了コード0を返す。ソースの誤りは1、使い方・入出力・ツールの起動失敗は2、内部エラーは3、起動した C コンパイラの失敗は4を返す。ソースの診断は標準エラーに出す。行と列は1から数え、列の単位は Unicode スカラー値とする。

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

共通の C とヘッダーは Rust 版のビルド時に埋め込む。現在の C 入口は成功値だけを返す。`CliError` を返す処理は今後の工程で実装する。

## 検証

```sh
cargo fmt --all --check
cargo clippy --offline --all-targets -- -D warnings
cargo test --offline
cargo build --offline
python3 -m unittest discover -s tools
python3 tools/check_cases.py target/debug/batt
```

Python のテストは標準ライブラリを使う。ビルドの結合テストには C23 対応の `cc` が必要になる。`tools/test_build.py` は `BATT` 環境変数で検証対象を切り替えられる。

`cases/entry/` は開発計画の入口宣言と整数の範囲に対応する。`tools/check_cases.py` は各ディレクトリの `main.bt` を検査し、`expect.json` の `ok` または診断の種類・行・列と照合する。`run N` は実行ファイルを作り、終了コード N と出力の有無まで検査する。実行するコンパイラは最後の引数で切り替える。
