# Changelog

batt の変更履歴を記録します。

## [0.3.1] - 2026-12-21

書き込みの権限を呼び出し側から読めるように、`#` と `mut` の規則を作り直しました。あわせて、単体テストの仕組み（`batt test`）、欠損あり戻り値（`-> T or none`）、固定容量スライスを追加しています。

**0.3.0 のソースは、そのままではコンパイルできないことがあります。** 書き換えが要る所は「変更（互換性なし）」にまとめました。

### 変更（互換性なし）

- **エフェクトの受け渡しと操作の呼び出し** (#79)
  - 仮引数は、`;` の左に型の名前だけを書く。`mut`・`*`・`#` は付けない
  - 操作は `fn Cli~>println(...)` と宣言し、`cli~>println(...)` と呼ぶ。操作の `#` の有無の区別はなくした

  ```batt
  // 0.3.0
  fn greet(cli: mut cli.Cli*; name: text) { cli->#println(name) }
  greet(#cli; "hi")

  // 0.3.1
  fn greet(cli: cli.Cli; name: text) { cli~>println(name) }
  greet(cli; "hi")
  ```

- **引数の `#`** (#80)
  - 仮引数にも `#` を宣言し（`fn bump(#p: mut Cell*)`）、呼び出し側の `#` と一致させる。`mut T*` / `mut T[]` の仮引数では必須
  - 使われない `#` は、仮引数でも更新メソッドの `self` でもコンパイルエラー
  - `#` のない引数や読み取り専用の参照の先からは、`mut` 参照を含む値を複製して取り出せない。読むことと、`#` のない引数へそのまま渡すことはできる
  - 契約の中では、`#` を渡す呼び出しと更新メソッドの呼び出しを禁止
- **スライスの C での表現** (#73): `{ ptr, len, cap }` へのポインタにした。エフェクトの C 実装でスライスを扱っている所は書き換えが要る
- **エフェクト操作の C での `self`** (#79): `const` が付かなくなった
- **`util.list`**: `make(cap, dummy)` を `make()` にした (#73)。`slice()` は呼んだ時点の写しを返し、`mut` 参照を含む要素型では呼べない (#76)
- **`util.strbuf`**: `text_index_byte` / `text_last_index_byte` を削除した。`text` の組み込みメソッドを使う (#72)

### 追加

- **言語機能**
  - **欠損あり戻り値 `-> T or none`** (#71): `let x = f() else { ... }`、`let x = f()?`、`if let x = f() { ... }`、`f() or 既定値` で受ける
  - **エラー伝播 `let Pat = expr?` / `let Pat = expr? else { ... }`** (#66)
  - **固定容量スライス `new [; cap]` と `.cap()` / `.#push()` / `.#pop()`** (#73)
  - **`text`・スライスの組み込みメソッド** (#71): `text` の `is_empty` / `contains` / `index_of` / `last_index_of` / `index_byte` / `last_index_byte`、スライスの `is_empty` / `first` / `last`
  - **複製しない読み取り** (#75): 参照の先の連鎖読み取り、単項 `&`、`for it* in xs`、`Enum.Variant(v*)`
  - **総称モジュールの条件 `param unmut T` / `when unmut T`** (#81): 総称モジュールの本体は、`#` の規則について、型引数が `mut` 参照を含む場合と含まない場合のすべての組み合わせで検査する
- **単体テスト `batt test`** (#67, #69): `.test.bt` ファイルに `test` / `smoke` / `trap`（異常終了を期待するテスト）と `assert` を書く。1 件ずつ別のプロセスで実行する
- **`util.list`** (#76): `List.last()`、`List.first_chunk()`、`Chunk.items()`、`Chunk.next()`
- **`Proc` エフェクト** (#70): 環境変数を渡す `exec_env` / `spawn_env`

### 修正・改善

- **`util.list` をチャンク連結リストに変更** (#76): 伸ばすときに既存の要素を写さない
- **実行時エラーの行番号** (#82): `for`・`match`・`or`・`requires` などの中で失敗した検査が、ソースの正しい行を示すようにした
- **生成する C の読みやすさ** (#82): 長い構造体リテラルを 1 フィールド 1 行で出す
- **コンパイラの分割** (#59): `main.p.bt` を `project`・`builder`・サブコマンド別のファイルに分けた
- **テストの移行** (#68, #70): `tests/run_tests.sh` を廃止し、`batt test` と batt 製の E2E ランナー（`tests/e2e/`）に移した
- **`make loc`** (#58): `bootstrap/` を分けて集計し、Shell・TOML・Makefile を個別に分類する

## [0.3.0] - 2026-12-18

言語仕様・パッケージ／エフェクトアーキテクチャ・型システム・コード生成・ビルド並列化を大幅に拡充したメジャーアップデートです。

### 追加

- **言語機能・表現力**
  - **関数型（`fnshape`）・関数値・キャプチャなし匿名関数**: `fnshape Name(a: T, ...) -> R`（`.effect.bt` / `.h.bt` / `.ph.bt` / `.bt` / `.p.bt` で宣言可、構造的互換、`.p.bt`/`.ph.bt`/`.effect.bt` ではエフェクト引数 `;` 付きも対応）、トップレベル／モジュール公開関数の関数値化、`fn(...) { ... }` 匿名関数（キャプチャ禁止、契約付き関数の `_batt_fnval_*` サンク対応）
  - **モジュール可視性制御（`opaque` / `sealed` / `impl`）**: ヘッダでの `opaque struct/enum`（実装側で `impl struct/enum`、外部からはポインタ専用かつ `.o` キャッシュ完全分離）、`sealed struct/enum`（値型・外部から中身非公開）、公開関数およびプラットフォームエントリの `impl fn` 必須化
  - **パラメータ化モジュール（単相化）**: `param T` 宣言および `use mod(T = X)` による型安全なジェネリックモジュール展開（`modules/util/list` を提供・コンパイラへ全面適用）
  - **制御構文・パターンマッチ**: `for` ループ（スライス・`text`・範囲 `s..<e` / `s..=e`）、`match` のワイルドカード `_` と OR パターン `|`、`let ... else`（ブロック形式・アーム形式）、`if let` / `else if let`
  - **文字列・埋め込み**: エスケープシーケンス、`#{expr}` 文字列テンプレート、複数行テンプレート（`"""..."""`）と複数行生文字列（`'''...'''`）、組み込み `.to_text()` / `.inspect()`、コンパイル時静的ファイル埋め込み `embed "path" as text|u8[]`（C23 `#embed`）
  - **戻り値無視禁止（no-discard）と明示破棄**: すべての非 `void` 呼び出しの戻り値無視をコンパイルエラーにし、`let _ = expr` による明示的破棄を導入
  - **一般左辺値チェーン代入**: `dag.a->v = 99`、`pts[0].x = 50`、`wp->p->y = 80` などの任意チェーン代入をサポート
- **パッケージ・エフェクト・拡張子体系**
  - **パッケージマニフェスト（`batt.toml`）と外部パッケージ依存**: `app` / `platform` / `effect` / `lib` パッケージ種別、明示的 `[dependencies]`、外部パッケージ `use pkg.mod`
  - **独立エフェクトパッケージ（`.effect.bt`）と `extern C {}`**: エフェクト定義をプラットフォームから分離し再利用可能化。`.platform.bt` は `use` と `entry fn` のみに特化
  - **`.bt` 複合拡張子による純粋性の静的分断**: 純粋ファイル（`.bt` / `.h.bt`）とプラットフォーム依存ファイル（`.p.bt` / `.ph.bt`）を厳格に分離し、コンパイラ本体も `main.p.bt` 以外の全モジュールを純粋化
  - **再利用可能モジュール群の切り出し**: `modules/util`（`list`, `strbuf`, `diag`, `toml`）および `modules/batt_lang`（`token`, `lexer`, `ast`, `parser`, `manifest`, `loader`, `checker`）へ分離
- **ビルド・検証基盤**
  - **分割 C23 出力の並列コンパイル**: `Proc` エフェクトへ `cpu_count()` / `pid()` / `#spawn` / `#wait` / `#wait_any`、`Fs` エフェクトへ `#rename` を追加し、`batt build` / `batt run` で未キャッシュ C ユニットをアトミック `.o` キャッシュ＋完了順ワーカープールで並列コンパイル（`-j <N>` オプション対応）
  - **C23 品質ゲート**: 3 モード厳格 Clang 警告（通常 / `--no-contracts` / `--unchecked`）、C23 ハイジーン（`(void)` / `NULL` / `_Alignof` / `<stdbool.h>` / `maybe_unused` ゼロ）、`clang-tidy`、`cppcheck` をテストスイートに統合・並列化（全 152 項目、約 22 秒）

### 修正・改善

- **`keep` のグラフ保存と重複部分スライス対応**: アクティブレーンのフレーム単位判定とフォワーディングテーブル（`batt_keep_map`）＋スライス確保スパン（`batt_slice_span`）を導入し、循環参照・DAG 共有・親／静的領域ポインタ・重複部分スライス（`a[0:4]` と `a[1:3]` 等）のエイリアスを安全に保存
- **右辺値メソッド呼び出し・組み込みポインタ `->` 操作の修正**: `ids[0].value()` 等の右辺値レシーバおよび `pi->to_text()` / `ps->len()` 等の組み込みポインタ操作を修正
- **`emit` と `build` の C23 生成経路を分割出力へ統一**し、`bootstrap/` も分割 C23 ソース構成へ刷新
- **契約（`requires` / `ensures`）カバレッジをコンパイラ・`modules/`・`examples/loc` 全体へ拡充**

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
