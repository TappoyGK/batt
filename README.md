# Batt

Batt は公開契約から利用側を検査し、C を生成する言語を目指している。[開発計画](PLAN.md) に版ごとの範囲をまとめている。

## 最小の入口を検査する

Rust 2024 対応のツールチェーンを使い、リポジトリのルートで実行する。Rust 製コンパイラに外部クレートの依存はない。

```sh
cargo build --offline
./target/debug/batt check cases/entry/minimal/main.bt
```

現在は `platform std:cli` と `fn main(io: mut Cli, args: ref [text]) -> u8 or CliError` を宣言し、本文で10進整数を1つ返すプログラムを検査できる。仮引数名は変更できる。戻り値は 0〜255 とする。

`check` は成功時に何も表示せず終了コード0を返す。入力の誤りは1、コマンドの使い方の誤りは2を返す。ソースの診断は標準エラーに出し、位置は1始まりの行と UTF-8 バイト列で表す。

```text
cases/entry/overflow/main.bt:4:12: error[int.range]: 戻り値が u8 の範囲（0〜255）を超えています
```

## 検証

```sh
cargo fmt --all --check
cargo clippy --offline --all-targets -- -D warnings
cargo test --offline
cargo build --offline
python3 -m unittest discover -s tools
python3 tools/check_cases.py target/debug/batt
```

外部仕様例は Python 3 の標準ライブラリだけで実行できる。`cases/entry/` は開発計画の入口宣言・算術・ファイル拡張子の規則に対応する。各ディレクトリの `main.bt` を検査し、`expect.json` の `ok` または診断の種類・行・列と照合する。実行するコンパイラは最後の引数で切り替える。
