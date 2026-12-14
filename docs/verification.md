# Batt v0.1.0 の検証

[Suz #432](https://github.com/TappoyGK/suz/issues/432) 第1部と [Batt の開発計画](../PLAN.md) の工程1〜10に対する試験を記す。仕様の個々の規則は[言語仕様](spec.md)を参照する。

## 再現手順

Rust 2024、64ビットの `size_t`、C23 と `__int128` を扱える C コンパイラ、POSIX のファイル・プロセス操作、Python 3 を使う。Rust 版に外部クレートは必要ない。

```sh
cargo fmt --all --check
cargo clippy --offline --all-targets -- -D warnings
cargo test --offline --locked
cargo build --offline --locked
cargo build --release --offline --locked
python3 -m unittest discover -s tools
python3 tools/check_cases.py target/debug/batt
python3 tools/check_cases.py target/release/batt
python3 tools/check_bundles.py target/release/batt
python3 tools/check_bundles.py target/release/batt --sanitize
python3 tools/benchmark.py target/release/batt
```

- [外部仕様例](../cases)は各入力の `main.bt` と同じ階層のモジュールを使う。各グループの `expect.json` に `ok`、`run 終了コード`、または `規則ID [相対パス:]行:列` を記す。成功時に警告を期待する場合は `run` の終了コードの後に `規則ID@行:列` を表示順に記す。予期しない出力も失敗になる。
- [仕様書の試験](../tools/test_spec.py)は本文から17個の Batt コードブロックを抽出する。断片には必要な宣言と入口を添え、契約・実装の例は別ファイルにしてコンパイルし、実行結果も検査する。
- [生成物の試験](../tools/check_bundles.py)は全ての `run` 例と [Batt 製の翻訳プログラム](../examples/translate/main.bt) を `emit-c` で出力する。それぞれを `-O0` と `-O2` で C から独立に再構築し、終了状態と出力を調べる。`--sanitize` は AddressSanitizer と UndefinedBehaviorSanitizer を両方有効にする。
- [ビルド試験](../tools/test_build.py)と [CLI 試験](../tools/test_platform.py)は無効な UTF-8、ツール探索、既存出力の保護、実行権限のある形式不明のファイル、子の正常・異常終了、パニックや資源枯渇を含む。`BATT` 環境変数に別のコンパイラのパスを指定できる。

## 第1部と入力の対応

下表は主な試験の入口を示す。一つの入力で複数の規則を通る。規則 ID の定義数とテスト件数は別々に数える。

| 第1部 | 主な規則 | 試験群と確認する境界 |
|---|---|---|
| §1 型と式 | `type.expected`、`enum.payload`、`match.exhaustive`、`expr.associativity` | [data](../cases/data) の欠けた腕・位置限定の分岐、[language](../cases/language) の列挙タグ・型同一性・定数パターン、[suz](../cases/suz) の比較連鎖 |
| §2 参照と寿命 | `arena.store`、`arena.store-target`、`arena.return-lifetime`、`arena.exit` | [memory](../cases/memory) の `proxy`、`scratch-fail`、`commit`、[contracts](../cases/contracts) の `recommit`、`call-store`、`summary-store`、反復中の領域回収 |
| §3 整数と証明 | `arith.wrap`、`idx.exact-use`、`arith.width`、`facts.closure`、`contract.invariant` | [values](../cases/values) の符号・幅、[numeric](../cases/numeric) の128ビット途中値と不変条件、[contracts](../cases/contracts) の差制約・変数の再代入・除数の区間 |
| §4 失敗 | `err.or-fail`、`err.match`、`expr.arithmetic-scope`、`facts.success` | [data](../cases/data) の成功・失敗両経路と異型の転送、[contracts](../cases/contracts) の失敗後の評価停止、[memory](../cases/memory) のアクセス成功後の証明 |
| §5 更新 | `fn.mut-argument`、`value.readonly`、`assign.eval-order`、`method.self-write` | [memory](../cases/memory) の明示的な参照解除・更新権限・共有、[contracts](../cases/contracts) の `eval-order`、`mut-item` |
| §6 モジュール | `module.independence`、`module.use-cycle`、`module.instance`、`std.option`、`std.list` | [modules](../cases/modules) の実装差し替え・分割・綴り・診断順、[standard](../cases/standard) の型指定・旧ビュー、[contracts](../cases/contracts) の実装経由の循環 |
| §7 ランタイムと CLI | `cli.files`、`cli.publish`、`cli.directory`、`cli.run`、`rt.panic`、`rt.stack` | [entry](../cases/entry)、ビルド試験と CLI 試験。翻訳成功時の終了コード42、不正入力と C コンパイラ失敗時の既存ファイル保護 |
| §8 文字列 | `text.slice`、`text.from-utf8`、`text.append`、`value.hash` | [standard](../cases/standard) の UTF-8 境界・NUL・検証後の独立性・過去の内容・バッファ比較拒否、[language](../cases/language) の埋め込みの評価順 |
| §9 ファイル・§10 継承規則 | `module.files`、`src.nesting-limit`、`src.trailing-comma`、`allow.rule-check` | [modules](../cases/modules)、[suz](../cases/suz)、[language](../cases/language)、[contracts](../cases/contracts) とビルド試験。入口・契約・構成ファイル、改行、警告の抑制 |

## 手書き C との比較

2026年12月14日、Apple M3 Max、macOS 26.5 arm64、Rust 1.100.0、Apple Clang 21.0.0。リリースビルドのコンパイラが生成した [Batt 版](../benchmarks/main.bt) と [手書き C 版](../benchmarks/reference.c) を同じ `-std=c23 -O2` で構築した。両方で同じ共通 C のファイル読込、UTF-8 検査、比較、追記、ハッシュを使った。

入力は ASCII の `abc abcdefgh geh dbfa eabcdef f ` を末尾の空白込みで131,072回繰り返した4,194,304バイト。各処理で両者の出力を照合し、初回を除いて順番を入れ替えながら各11回測った。表は実時間の中央値と最小〜最大、単位はミリ秒。プロセス起動、入力読込と結果出力を含み、ビルド時間を除く。

| 処理 | 出力 | Batt | 手書き C |
|---|---:|---:|---:|
| 空白で区切った単語を走査して数える | 786432 | 6.758（6.155〜14.139） | 6.636（6.230〜7.489） |
| 単語を切り出し8件の記号表で線形検索して添字を加算する | 1966080 | 26.039（24.850〜26.965） | 25.763（24.816〜26.702） |
| 各文字を置換して追記しハッシュを求める | 6860919180809347877 | 32.848（30.112〜33.541） | 32.835（30.438〜34.289） |

この計測が示すのは共通 C を使う上記の三つの処理での実行時間である。入力分布、記号表の大きさ、最適化条件、CPU を変えたときの差や、コンパイラ全体の実行速度は別に測定する必要がある。
