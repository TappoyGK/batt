# Changelog

batt の変更履歴を記録します。

## [0.2.1] - 2026-12-16

セルフホスティング後の開発体制へ移行し、Go 依存を完全に撤廃しました（Clang のみでビルド・テスト・3 段階自己検証が完結）。あわせてモジュール単位の分割コンパイルと `.o` キャッシュを導入し、ビルドを大幅に高速化しました。

### 追加

- **C23 ブートストラップ基盤（`bootstrap/`, `Makefile`）**
  - C23 シード（`bootstrap/sys.h`, `bootstrap/batt.c`）と `Makefile`（`make bootstrap`, `make selfhost`, `make test`, `make loc`, `make update-bootstrap`, `make clean`）を追加
- **モジュール分割コンパイル＋コンテンツハッシュ `.o` キャッシュ**
  - `build` / `run` 時に共通ヘッダ（`_batt_common.h`）＋モジュール単位の `.c` → `.o` キャッシュ（`BATT_CACHE_DIR` / `$TMPDIR/batt_cache`）へ分割コンパイルし、`compiler/main.bt` の再ビルドを約 7.6 倍高速化（466 ms → 61.6 ms）
  - `platforms/sys` に汎用操作 `Fs.#mkdir_all` を追加
- **Go 非依存テストスイート（`tests/run_tests.sh`）**
  - CLI・パーサ・ローダー・型検査・サンプル・2 段階実行時検査・`--unchecked` ビルド・3 段階セルフホスト不動点検証の 37 項目を Clang と `batt` のみで実行（約 4.0 秒）

### 変更

- セルフホスティング処理系ディレクトリを `batt1/` から `compiler/` へリネーム
- `platforms/sys/sys.bp` の `ProcOutput` フィールドを `stdout`/`stderr` から `out`/`err` へ変更（`--unchecked` 時の macOS `<stdio.h>` マクロ衝突を解消）

### 削除

- 初代 Go 実装 `batt0/` を削除（`v0.1.0` / `v0.2.0` タグに保存）

## [0.2.0] - 2026-12-16

batt 自身によるセルフホスティング処理系 `batt1`（全 11 モジュール）および汎用 OS/CLI プラットフォーム `platforms/sys/` を実装し、3 段階ブートストラップ（Stage 1 → Stage 2 → Stage 3）の不動点（生成ヘッダ・生成 C23 のバイト完全一致）を達成しました。

### 追加

- **汎用 OS/CLI プラットフォーム（`platforms/sys/`）**
  - `batt` 固有の知識を一切持たない汎用ホストプラットフォーム `sys`（`Cli`, `Fs`, `Proc`, `Env` エフェクト）を追加
- **セルフホスティング処理系（`batt1/`）**
  - 共通基盤モジュール: `strbuf`, `diag`, `toml`
  - フロントエンド: `token`, `lexer`（RFC 3629 UTF-8 検証含む）, `ast`, `parser`（`.bt` / `.bh` / `.bp`）
  - プラットフォーム・モジュール解決: `manifest`（`-P` / `BATT_PLATFORM_PATH` / `pkg-config` / OS 別フラグ）, `loader`（`.bt` / `<mod>.bt/*.bt` / 同梱モジュール / DAG ソート・循環検出）
  - 型検査・静的解析: `checker`（ID ベース型環境、値サイクル、網羅 `match`、エフェクト分離・未使用検査、`#` 更新明示、深い不変性、ダブルバッファアリーナ静的エスケープ防止、精緻型・契約検査）
  - C23 バックエンド: `codegen`（純粋 batt による `batt_runtime.h` 生成、`#line`、`keep` ディープコピー、2 段階実行時検査 `--no-contracts` / `--unchecked`）
  - CLI: `check` / `build` / `run` / `emit` / `version`
- **3 段階ブートストラップ検証**
  - `batt0` → `batt1_s1` → `batt1_s2` → `batt1_s3` の 3 段階ビルドおよび生成 C23・ヘッダのバイト完全一致（不動点）テストを追加

## [0.1.0] - 2026-12-16

batt プログラミング言語および初代処理系 `batt0`（Go 実装・外部依存ゼロ）の初回リリースです。

### 追加

- **言語仕様・型システム**
  - 組み込み型（`bool`, `u8`, `i64`, `text`）、`struct`、整数 `enum`、タグ付き `enum`（ADT）、精緻型（`type R = Base where ...`）
  - 再帰型・相互再帰型（ポインタ・スライス経由）と直接／相互の値サイクル検出
  - 構造体・列挙型メソッド（`fn T.f` / `fn T.#f`）
  - 暗黙変換なし、`nil` なし、網羅的 `match`
  - 文字列連結（`text.concat`）、`u8`/`i64`/`u8[]`/`text` 変換メソッド
- **エフェクト分離とプラットフォーム境界**
  - `.bp` によるプラットフォーム宣言と `;` によるエフェクト引数・純粋引数の分離、未使用エフェクト検査
  - `platform.toml` によるプラットフォーム定義（`-P` / `BATT_PLATFORM_PATH` / カレントディレクトリ探索、`pkg-config` / OS 別ビルドフラグ対応）
- **メモリ安全と更新明示**
  - ダブルバッファアリーナ（`arena` / `new` / `keep`）と静的エスケープ防止（固定バッファ / チャンク連結伸長の 2 モード）
  - ポインタ（`T*` / `mut T*`）、スライス（`T[]` / `mut T[]`、`new [v; n]`、`new [...]`、部分スライス `a[s:e]`）
  - `#` による呼び出し側の更新明示と、読み取り専用参照先の深い不変性（`p->field`, `*p`, `a[i]`, `match *h`）
- **モジュールシステム**
  - `.bh` 公開ヘッダ、`.bt` / `<mod>.bt/*.bt` 実装、`use ... as ...`
  - プラットフォーム同梱モジュールと DAG 循環依存検出
- **薄い C23 出力と 2 段階の実行時検査**
  - Clang（`-std=c23`）向け C23 コード生成と `batt check` / `build` / `run` / `emit` サブコマンド
  - `#line` による元の `.bt` / `.bh` / `.bp` 位置でのエラー表示
  - 既定で有効な実行時検査: 契約（`requires` / `ensures`）・精緻型（`where`）および安全性検査（スライス・`text` 境界、`i64.to_u8`、算術オーバーフロー・ゼロ除算）
  - 2 段階無効化フラグ: `--no-contracts`（契約・精緻型のみ無効化）、`--unchecked`（全検査を無効化）
- **サンプル・ドキュメント**
  - `examples/hello`、`examples/loc`（マルチモジュール行数カウンター）
  - 仕様・設計ドキュメント（`docs/spec.md`, `docs/impl.md`, `docs/cli.md`, `docs/platform.md`）
