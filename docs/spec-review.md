# Batt v0.1.0 言語仕様のレビュー資料

[仕様本文](spec.md)と Suz の規則の対応を示す。[PR #1 のレビュー](https://github.com/TappoyGK/batt/pull/1#issuecomment-7694157059)で決まった内容を当初の案番号に沿って記す。レビューで決まっていなかった名前や型には、下記の実装上の選択を使った。

## 読み合わせの基準

1. 拡張子はこのプロジェクトで決めた [5 種類](../PLAN.md#ファイル拡張子)を使う。単体参照、配列の生成、呼び出し時の更新の表記は [Batt #2](https://github.com/TappoyGK/batt/issues/2)、比較連鎖と `text` からの型変換は [Batt #3](https://github.com/TappoyGK/batt/issues/3)、`TextBuf` の等値比較とハッシュは [Batt #4](https://github.com/TappoyGK/batt/issues/4) の決定に従う。以下では当初の案番号を維持し、決定と実装上の選択を分ける。
2. 取得済みの Suz #432 本文の第 1 部を v0.1.0 の範囲とする。第 2 部は後の版、第 3 部は不採用。議論中の例が最終決定と異なるときは本文を採る。
3. 変更が書かれていない規則は Suz を引き継ぐ。手元の Suz `fd0505a` の `docs/spec.md` と仕様例を基準にした。モジュールは同じリポジトリの `142af6d` の `docs/spec.md` にある #81・#82 の `module.*` を参照した。`commit` の字句的な対応は [Suz #406](https://github.com/TappoyGK/suz/issues/406) 本文の §2 と照合した。
4. 現在のコンパイラの受理・拒否を仕様の根拠にしない。#432 と Suz の規則が重なるところは、変更の及ぶ範囲を以下で示す。

Suz と同じく、仕様・設計説明・実装のコメントは日本語、コマンドの案内・診断・テストの出力は英語とする。たとえば診断本文は `integer literal is out of range for u8`、末尾の規則 ID は `[lit.range]` となる。利用者が書いた文字列、パス、理由は原文を保つ。規則 ID で診断から仕様へたどる。日本語の章名は診断の識別子に使わない。

## 第 1 部との対応

| #432 | 仕様本文 | 引き継ぐ部分と Batt での変更 |
|---|---|---|
| §1 型と式 | [5章](spec.md#5-型)・[7章](spec.md#7-式)・[8章](spec.md#8-関数と制御) | 値のコピー、要求型、列挙型の基底型、照合の網羅性を継承。ペイロードを導入。`if` と `match` の値を使える位置を `[branch.expression]` で限定 |
| §2 分離と寿命 | [1章](spec.md#1-はじめに)・[10章](spec.md#10-作業領域と寿命) | 保存先の実体と返却値の利用期間を区別。モジュール境界では `stores` と `returns` を使い、失敗時の参照も検査。`[arena.store-target]` で代理の保存先を検査 |
| §3 添字と証明 | [7章](spec.md#7-式)・[9章](spec.md#9-証明と契約) | `len_t` を `idx` に変更。区間と差制約、取得した値の区別、剰余の条件、折り返し前の証明、`continue` を含む不変条件の検証 |
| §4 算術と失敗 | [7章](spec.md#7-式)・[8章](spec.md#8-関数と制御)・[14章](spec.md#14-実行時の検査と資源) | Suz の整数除算、剰余、評価順を継承。通常整数は演算ごとに折り返す。未処理の `T or E` は保存不可。`or` の右辺は代替値か脱出文 |
| §5 更新 | [6章](spec.md#6-定数と変数)・[10章](spec.md#10-作業領域と寿命)・[11章](spec.md#11-メソッド) | 左辺を先に決定。値なら `s.x = v`、単体参照なら `p.*.x = v`。呼び出しで更新可能な受け手と実引数に `#` を付ける |
| §6 モジュール | [4章](spec.md#4-プログラムの構造)・[13章](spec.md#13-標準モジュールと入口) | #82 の公開契約、`impl fn`、ファイル単位の `use` を継承。構成ファイルの綴り制限とリンク追従を廃止。型指定、`std:option`、`std:list` を導入 |
| §7 入口と実行 | [4章](spec.md#4-プログラムの構造)・[13章](spec.md#13-標準モジュールと入口)・[14章](spec.md#14-実行時の検査と資源) | `platform std:cli`、貸し出す能力、UTF-8 入出力、外部プロセスと原子置換。C とコマンド側の条件は[後述](#コンパイラと共通-c-の条件) |
| §8 文字列 | [12章](spec.md#12-文字列) | UTF-8 とテンプレートを継承。長さと位置はバイト単位。`text` を不変にし、追記は `TextBuf` に分離 |
| §9 拡張子 | [4章](spec.md#4-プログラムの構造) | 実装と入口は `.bt`、公開契約は `.bh`。`.bp`、`.bdoc`、`.btest` は v0.3.0 以降 |
| §10 分割コンパイル | [4章](spec.md#4-プログラムの構造) | 契約だけで値の配置と依存先の呼び方を確定。型指定ごとの具体化、安定した名前、決定的な単一 C 出力 |

[2章](spec.md#2-表記と診断)・[3章](spec.md#3-字句)・[15章](spec.md#15-警告)は、Suz の診断順、列の単位、改行、カンマ、数値、命名、警告と `allow` を参照する。たとえば `//` の廃止は第 3 部に明記されている。文字列中の `"//"` や理由中の `//` にこの変更は及ばない。`len "鈴"` は 3、診断の列では `鈴` は 1 列である。

## 案1 予約語と省略形

[字句](spec.md#3-字句)と[構造体](spec.md#5-型)に反映した。Batt で使わない Suz の予約語と型名は予約しない。例えば `ifexpr`、`expr`、`log`、`nil`、`static` は通常の名前に使える。

- `stores` と `returns` は予約語とする。`here` と `nothing` は寿命契約でのみ特別な意味を持ち、契約で参照されうる仮引数名には使えない。
- 構造体の初期化では `[struct.literal]` に従い `Point { x: x, y: y }` と書く。Suz の `Point { x, y }` は廃止した。

## 案2 寿命契約の表記

[10章](spec.md#10-作業領域と寿命)の `[arena.contract]` から `[arena.failure]` に関わる。保存しない場合の `stores nothing`、保存を許す方向、成功・失敗に共通の返却元の検査は第 1 部 §2 に従う。#432 のコメント 7684198638・7684504115 は、別の実体へ参照を残す場合の定義側の責任を明記している。

`stores`、`returns` の順に書き、各句の直前で改行できる。`returns nothing` は結果に借用元を必要としないことを表す。`returns a, b` なら利用側は両方の寿命を満たす必要がある。

```batt
fn count(xs: ref [u8]) -> idx
    stores nothing
    returns nothing

fn choose(a: text, b: text, first: bool) -> text
    stores nothing
    returns a, b
```

`returns here` は呼び出し時の確保先、`returns self` は受け手に由来する。宣言に `returns a` とだけ書いた関数が、失敗時に `b` の一部を含む値を返すことはできない。実装を見ずに外側からこの検査ができる。非公開関数には Suz の `[arena.summary]` を同じモジュール内で用いる。呼び出し位置の作業領域による返却値の利用期間の上限も Suz の `[arena.return-lifetime]` を残した。

## 案3 整数演算の境界

[7章](spec.md#7-式)と [9章](spec.md#9-証明と契約)に関わる。第 1 部 §3・§4 と最終コメント 7685045521 を適用した。`x: u8` が 255 なら、`fix y: u16 = x + 1` の結果は 0。演算前に幅を広げる `(x as u16) + 1` は 256 になる。Suz の `[width.same-type]` の対象だった折り返し演算では、型の異なる通常整数を混ぜない。

| 境界 | 規則と適用例 |
|---|---|
| `a: i16`、`b: i32` の `a / b` | Suz の式全体の数学値を通常整数から外したため、`/`、`%`、`%%` にも同型を要求する。この例なら `(a as i32) / b` とし、ゼロ除算などは別に検査する |
| `xs[i + k] or 0` | `i`、`k` が `idx` なら数学的な和と長さを比較し、範囲外は添字の失敗とする。`xs[i - k]` の減算そのものには独立に `k <= i` の証明か処理が要る。`fix j: idx = i - k or return` と先に書けば失敗位置が明らかになる |
| `idx` の巨大な積 | Suz `[arith.width]` の部分式ごとの 128 ビット制限を継承。`size_t` の幅を途中の計算に使わない。#432 には 128 ビットの上限への直接の言及がない |
| 符号付き `d` が正負をまたぐときの `d != 0` | 第 1 部 §3 では区間と差制約だけを残す。区間の途中の 1 点だけを除く事実を保持しない。このとき `d > 0` と `d < 0` の各経路では非ゼロを使えるが、合流後は証明できない |

### 比較と文字列の変換について決まったこと

[Batt #3 の結論](https://github.com/TappoyGK/batt/issues/3#issuecomment-7693325258) により、Suz の比較連鎖と `text` からの `as` 変換は採用しない。将来版への持ち越しにも含めない。

- 比較演算子は 6 種とも非結合である。`a < b < c` も `false == false == false` も、二つ目の比較演算子で `[expr.associativity]` の構文エラーとなる。範囲の条件には `lo <= x && x < hi` を使う。
- 呼び出しで状態が変わる場合、評価する経路と回数を明示する。次の例では `ready` が偽なら `take` を呼ばず、真なら 1 回だけ呼ぶ。

```batt
if not ready { return false }
fix x = take(#c)
return 0 <= x && x < 10
```

- `idx` の途中値を `fix` に格納すると [idx.store] の検査が加わる。取得済みの `i` と `n` の和を数学値のまま比較するなら `lo <= i + n && i + n < len xs` と書ける。
- `0xFF` は整数リテラルとして扱う。一方、`"0xFF"` は `text` であり、`as` で数値として読み取れない。外部入力の数値は通常のループなどで解析し、許す表記や入力エラーの扱いを決める。`text.from_utf8` はバイト列を検証して文字列を作る操作であり、この決定の影響を受けない。

## 案4 標準機能の宣言

[7章](spec.md#7-式)・[12章](spec.md#12-文字列)・[13章](spec.md#13-標準モジュールと入口)に関わる。表の中央は第 1 部とその後の決定を反映した要件、右欄は宣言例や境界条件の案である。

**`TextBuf` の等値比較とハッシュは確定。** Suz #432 第 1 部 §1 は基本型に `TextBuf` を含め、基本型を比較とハッシュの対象に挙げていた。[Batt #4 の結論](https://github.com/TappoyGK/batt/issues/4#issuecomment-7693830864) に従い、`[expr.equality]` と `[value.hash]` の対象から `TextBuf` を外した。`buf.text()` を呼ぶ位置で、どの時点の内容を使うかを明示する。[追記の例](spec.md#123-追記)では、追記前に得た `text` と値でコピーしたバッファの両方に元の内容が残る。

診断では `buf.text()` を使うよう案内する。次は英語の文面の例である。

```text
cannot use == with TextBuf (use buf.text() to compare contents) [expr.equality]
cannot use != with TextBuf (use buf.text() to compare contents) [expr.equality]
cannot hash a TextBuf (use buf.text().hash()) [value.hash]
```

| 対象 | 要件 | 案と確認点 |
|---|---|---|
| 等値比較とハッシュ | 通常整数、`idx`、`bool`、`text`、ペイロードなし列挙型。`text` のハッシュは共通 C で計算 | 実装では結果を `u64` とした。整数は `u64` に変換したビット列、文字列は FNV-1a の64ビット値を使う |
| `TextBuf` | 追加専用。`#add`、`.text()` と過去の内容の保持。#2 に従い `textbuf[容量] 式` は容量指定、`textbuf (["A"][0])` は配列要素を使う | 容量を `idx` で扱い、Suz の初期容量の規則を引き継ぐ |
| `text.from_utf8` | 不正な先頭位置を返し、成功時は独立領域にコピー | 実装では `enum Utf8Error { Invalid(idx) }` を使う。過長形式、不正な継続バイト、不完全な末尾では不正な列の先頭位置を返す |
| `std:option` | 型を一つ受け取る通常のタグ付き列挙値 | `Option.None` と `Option.Some(item)` はコメント 7670381684 の具体例を採った |
| `std:list` | `use std:list(Item = text) as names` で `names.empty() -> names.List`、`#push`、`view() -> ref [Item]`。拡張前のビューを保持 | `#push` は要素の参照と拡張領域の両方、`view` は受け手由来の参照を契約に含める |
| `std:cli` のパス | 全て `path: text` の値渡しに統一。埋め込み NUL のパスは `InvalidPath` | `io.*#read_text(path)` など。自動参照変換は行わない |
| `std:cli` の結果 | `list_dir` の失敗と空の成功、`run` の起動失敗と `Code(u8)`・`Signal(u8)` を区別 | 実装では `DirEntry`、`Exit` と下記の `CliError` を使う |
| 入口引数 | `args: ref [text]` から `argv[0]` を除く。不正 UTF-8 なら入口を呼ばず終了コード 1 | `runtime/cli.c` の挙動と一致 |

## 案5 書き込み経路と参照先全体

**表記は確定。** [Batt #2 の結論](https://github.com/TappoyGK/batt/issues/2#issuecomment-7690039972) を [字句](spec.md#3-字句)、[式](spec.md#7-式)、[作業領域と寿命](spec.md#10-作業領域と寿命)、[メソッド](spec.md#11-メソッド) と [文法](spec.md#付録-a-文法) に反映した。Suz #432 の例で `io#read_text(path)` と書いていた呼び出しも、`io: mut Cli` からは `io.*#read_text(path)` と書く。

- 単体参照を 1 段たどる操作は後置の `.*` に統一した。`p = other` は変数の差し替え、`p.* = v` はその参照先の更新である。前置の `.p` と `#p = v`、単体参照からの暗黙のフィールド選択とメソッド呼び出しは廃止した。
- 定数配列は `[1, 2]`、新たな配列の確保は `new [1, 2]`、定数配列への参照値を格納する場所の確保は `new ([1, 2])` とする。旧表記の `.[1, 2]`、`new .[1, 2]`、`new #[1, 2]` はいずれも拒否する。
- `#` は呼び出しで更新可能な対象を渡す印である。`slot(#cursor).* = v` では `slot` の実引数に付く。実引数への `#` の要否は具体化前の仮引数の型で決める。`x: Item` に対する `xs#push(p)` は `Item = mut Cell` でも変わらない。

**値引数の内側も読み取り専用とする。** `struct Box { cell: mut Cell }` を `fn touch(b: Box) -> void` で受け取ると `b.cell.*.n = 7` は `[value.readonly]` の違反である。`fix p = b.cell` としても `p.*.n` を更新できない。更新は `b: mut Box` と `touch(#b)` を要求し、関数内で `b.*.cell.*.n = 7` と書く。`fix` に直接束縛した `mut` の参照先を更新できる `[var.fix-assign]` と、値引数経由の権限を区別する。

## 案6 失敗を直接照合する構文

[8章](spec.md#8-関数と制御)の `[err.match]` に関わる。第 1 部 §4 とコメント 7667876192 は、成功・失敗をその場で照合することを認める。Suz の `or error`・`recover` は第 3 部で廃止される。成功・失敗のパターンの綴りは PR #1 で確定した。

```batt
fn read_first(xs: ref [u8]) -> u8 {
    match first(xs) {
        ok(n) => { return n }
        fail(e) => {
            match e {
                ReadError.Missing(_) => { return 0 }
            }
        }
    }
}
```

`first` と `ReadError` は 8 章の例を使った。`ok(n)` は成功値、`ok()` は `void` の成功、`fail(e)` はエラー列挙値に一致する。`ok` はこのパターン位置だけで特別に扱う。列挙値を受け取る前の `T or E` そのものを `fix` には束縛できない。除算や添字の失敗に暗黙のエラー型を新設しない。

## 案7 作業領域の入れ子

[Suz #406 §2](https://github.com/TappoyGK/suz/issues/406) と PR #1 の決定に従い、[10章](spec.md#10-作業領域と寿命)の `[arena.commit]` で、同じ関数・メソッド本体内の字句的に最も近い `scratch` と対応させる。関数呼び出しを越えて対応を探索しない。

- `commit` が切り替えるのは確保先。既に一時領域を指す参照の寿命は延びない。
- `return` や `fail` の値を評価し、抜ける一時領域を回収してから呼び出し元へ渡す。
- 回収しても既存の実体への書き込みやファイル操作の効果は残る。

| 例 | 判定 |
|---|---|
| `scratch { commit { commit {} } }` | 拒否。同じ `scratch` に対して二重に入っている |
| `scratch { commit {} }` の `commit` を抜け、同じ `scratch` 内でもう一度 `commit {}` | 受理。各回とも同じ親へ確保する |
| `scratch { commit { scratch { commit {} } } }` | 受理。内側の `commit` は新たに開いた `scratch` に対応する |

## 複数のループ不変条件

[9章](spec.md#9-証明と契約)の `[contract.invariant]` に従い、`while 条件 @invariant(a) @invariant(b) { ... }` なら、入口、反復末尾、各 `continue` で `a` と `b` をともに証明する。片方だけ成立する経路があれば拒否する。

## コンパイラと共通 C の条件

Suz の言語仕様とツール仕様の区別に合わせ、ソースの意味を決める条件と、生成・配布の条件を分ける。次は第 1 部 §4・§7・§10 にある実装上の要件である。

- 共通 C と生成 C は C23（`-std=c23`）を前提とする。`batt check`、`batt build`、`batt emit-c` を提供する。`--cc` 省略時は `PATH` の `cc` を使い、`CC` は読まない。`emit-c` は生成 C、共通ヘッダー、ランタイム C、プラットフォーム C と引数配列の情報を渡す。
- `BattCtx` は引数で渡す。共通の `batt_cli.h` を使い、`cli.c` は `#include <batt_cli.h>` で読み、共通ヘッダーの場所を最初の `-I` にする。プラットフォーム C から直接呼ぶランタイム関数は `batt_alloc` と `batt_utf8_check` に限る。メモリ確保失敗とスタックあふれは `write(2)` と `_exit(101)` で扱う。
- 通常整数の折り返しは 32 ビット以上の符号なし演算と演算ごとの幅への切り戻しで実現し、C の整数昇格による符号付きオーバーフローを避ける。符号付きの結果は `(intN_t)(uintN_t)(式)` で得る。整数リテラルは C の定数として出力する。`idx` の途中の数学値は別に扱う。
- 公開型の値の配置は契約から判明する。非公開の指定型の配置は内部ヘッダーで渡す。`std:option` はタグ付き `union` を使う。v0.2.0 まで生成 C は決定的な順で一つにまとめる。分割キャッシュ、並列化、汎用プラットフォーム、`batt run` と `batt test` は v0.3.0 以降である。

## v0.1.0 の実装上の選択

第1部とレビューで具体名や容量が決まらなかった箇所を記録する。これらは PR #1 でレビューする選択である。

- `scratch` の開始時には空の領域を置く。容量の先取りはせず、確保ごとに整列したブロックを領域のリストに追加する。`commit` は確保先を親に切り替える。回収時には抜けた一時領域のブロックだけを解放する。初期容量の選択は [Suz #406](https://github.com/TappoyGK/suz/issues/406) の入れ子規則と独立である。
- `TextBuf` と `std:list` は確保済み領域の使用末尾を共有する。コピー後の値が末尾に一致しない場合は内容を別領域へ移してから追記する。容量不足時は原則2倍にし、必要量が大きい場合は必要量を使う。
- `CliError` は `InvalidPath`、`InvalidUtf8`、`Io`、`Spawn`、`Wait`、`InvalidArgument`。入口に到達した失敗は終了コード1にする。呼び出したプログラムの終了状態には `enum Exit { Code(u8), Signal(u8) }` を使う。
- `DirEntry` は `name: text` と `kind: DirKind` を持つ。`DirKind` は `File`、`Directory`、`Symlink`、`Other`。列挙ではリンクをたどらない。列挙順に依存する処理は利用側で順序を決める。

下表は `io.*#` に続く呼び出しと、成功時の型である。全操作が `or CliError` を返す。

| 呼び出し | 成功型 | 動作 |
|---|---|---|
| `read_file(path: text)` | `mut [u8]` | バイト列を読み込む |
| `read_text(path: text)` | `text` | 読み込んだ領域を UTF-8 として検証する |
| `write_file(path: text, data: ref [u8])`、`write_text(path: text, data: text)` | `void` | 書き込みとクローズが成功したファイルで置換する |
| `stdout(data: text)`、`stderr(data: text)` | `void` | NUL を含む全バイトを書き出す |
| `list_dir(path: text)` | `ref [DirEntry]` | 直下の名前と種類を列挙する |
| `temp_dir(parent: text)` | `text` | 指定した親に一時ディレクトリを作る |
| `replace(from: text, to: text)`、`remove(path: text)` | `void` | 原子的に置換する、またはファイルか空ディレクトリを削除する |
| `run(program: text, args: ref [text])` | `Exit` | 引数を分割せず子を起動し、終了まで待つ |

`run` はパスにスラッシュがなければ `PATH` の各候補を順に `posix_spawn` に渡す。形式不明の実行ファイルをシェルで再試行しない。環境依存の挙動を避けるため `posix_spawnp` に探索を委ねない。

## Suz に同名の規則 ID がない箇所

本文の 260 件のうち、216 件は上記のいずれかの Suz 仕様に同名の ID がある。同名でも意味が変わる例が `[src.comment]`、`[assign.target]`、`[len.targets]`、`[prog.main]` である。残る 44 件を下表に示す。ここには旧規則を別の名前で記述したものも含む。

| 起点 | Batt の規則 ID |
|---|---|
| 公開契約と分割単位（§2・§6・§10） | `module.independence`、`module.bh-items`、`module.bt-items`、`module.param`、`module.argument`、`module.instance` |
| 型、列挙値とハッシュ（§1・§3） | `type.idx`、`enum.payload`、`value.hash`、`match.payload` |
| 演算の幅と失敗（§3・§4） | `arith.wrap`、`arith.division`、`idx.arithmetic`、`idx.store`、`idx.exact-use`、`err.match` |
| 更新の権限（§5） | `value.readonly`、`fn.mut-argument` |
| 証明とループ（§3・§4、Suz の `facts.*`） | `facts.closure`、`facts.wrap`、`facts.remainder`、`facts.success`、`facts.loop`、`contract.invariant` |
| 確保先と寿命（§2・§4） | `arena.scratch`、`arena.commit`、`arena.contract`、`arena.stores`、`arena.store-target`、`arena.failure` |
| 文字列のバイト操作（§8） | `text.bytes`、`text.from-utf8` |
| Suz のテンプレート規則を `text` に集約（§8、第 3 部） | `text.template`、`text.escape`、`text.interpolation` |
| 標準コンテナ（§6） | `std.option`、`std.list`、`std.list-store` |
| 標準の入口と能力（§7） | `prog.platform`、`cli.capability`、`cli.files`、`cli.publish`、`cli.directory`、`cli.run` |
