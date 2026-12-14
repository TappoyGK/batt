# Batt

Batt は公開契約から利用側を検査し、C を生成する言語を目指している。現在は Rust 製コンパイラで最小の CLI プログラムをビルドできる。[開発計画](PLAN.md) に版ごとの範囲をまとめている。

## 最小の入口を検査する

Rust 2024 対応のツールチェーンを使い、リポジトリのルートで実行する。Rust 製コンパイラに外部クレートの依存はない。

```sh
cargo build --offline
./target/debug/batt check cases/entry/minimal/main.bt
```

現在は `platform std:cli` と `fn main(io: mut Cli, args: ref [text]) -> u8 or CliError` を宣言し、本文で10進整数を1つ返すプログラムを検査できる。仮引数名は変更できる。戻り値は 0〜255 とする。

`check` は成功時に何も表示せず終了コード0を返す。入力の誤りは1、コマンドの使い方の誤りは2を返す。ソースの診断は標準エラーに出す。行と列は1から数え、列の単位は UTF-8 のバイトとする。

```text
cases/entry/overflow/main.bt:4:12: error[int.range]: 戻り値が u8 の範囲（0〜255）を超えています
```

## 実行ファイルを作る

```sh
./target/debug/batt build cases/entry/minimal/main.bt -o target/example
./target/example
```

この例は何も表示せず、`return 7` の指定どおり終了コード7を返す。`build` は `--cc` で指定した C コンパイラを使う。省略時は `PATH` から `cc` を探し、環境変数 `CC` は参照しない。`-o` を省略すると入力と同じ場所に拡張子を外した名前で保存する。既存の成果物はコンパイルに成功してから置換する。

## C を取り出す

```sh
./target/debug/batt emit-c cases/entry/minimal/main.bt -o target/example-c
```

`emit-c` は新しいディレクトリに `main.c`、`batt_cli.h`、`runtime.c`、`cli.c`、`cc-args.txt` を出力する。`-o` 省略時は `main.bt` の隣の `main.c-src` を使う。既存ディレクトリへの上書きは拒否する。

このディレクトリを別の場所へ移しても、そこを作業ディレクトリとして `cc-args.txt` の各行をそのまま1引数ずつ `cc` に渡すと `program` を作れる。現在の引数は次のコマンドに対応する。

```sh
cc -I. -std=c17 main.c runtime.c cli.c -o program
```

共通の C とヘッダーは Rust 版のビルド時に埋め込む。現在の C 入口は成功値だけを返す。`CliError` を返す処理、一般の式、モジュールの読込みは今後の工程で実装する。

## 検証

```sh
cargo fmt --all --check
cargo clippy --offline --all-targets -- -D warnings
cargo test --offline
cargo build --offline
python3 -m unittest discover -s tools
python3 tools/check_cases.py target/debug/batt
```

Python のテストは標準ライブラリを使う。ビルドの結合テストには C17 対応の `cc` が必要になる。`tools/test_build.py` は `BATT` 環境変数で検証対象を切り替えられる。

`cases/entry/` は開発計画の入口宣言と整数の範囲に対応する。`tools/check_cases.py` は各ディレクトリの `main.bt` を検査し、`expect.json` の `ok` または診断の種類・行・列と照合する。実行するコンパイラは最後の引数で切り替える。
