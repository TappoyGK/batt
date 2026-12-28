# wheel0 の実装順と完成条件

[wheel/design/roadmap.md](../design/roadmap.md#初版の完成条件) に沿い、手順 2 までが試作、3 で wheel1 をビルドし、4 でセルフホストする。その後の実装先は wheel1 である。**初版には [手順 7 の通常の effect](#7-通常の-effect-を-c-に接続する) を含め、`tx` は初版後に扱う。** 日常は変更に関係する小さな例だけを使い、全件照合と性能測定はリリース前に行う。

## 1 公開宣言から検査を決める

対象は [integerHeader と naturalHeader](../design/conformance/cases.json)。どちらも `client.wh` から `client.spec.wh` と `reading.spec.wh` を読む。実装を探しにファイルシステムへ出ない。

| 順 | 実装して観測すること | 読む仕様 |
| --- | --- | --- |
| 1 | 原文の UTF-8 位置を保ち、`use`、宣言、契約、`impl fn`、束縛、`?`、末尾式を読む | [wheel/design/spec/01-lexical.md](../design/spec/01-lexical.md)、[wheel/design/spec/02-expressions.md](../design/spec/02-expressions.md)、[wheel/design/spec/03-declarations.md](../design/spec/03-declarations.md) |
| 2 | `r.read` を公開宣言に解決し、呼び出し側の三関数を自分の公開宣言と照合する | [wheel/design/spec/04-names.md](../design/spec/04-names.md) |
| 3 | 有値経路で受け取る整数の所属を調べる。確認できた条件を成功した経路の同じ値にだけ引き継ぐ | [wheel/design/spec/05-types.md](../design/spec/05-types.md) 第3〜5節、[wheel/design/spec/08-contracts.md](../design/spec/08-contracts.md) 第5〜6節 |

**合格条件**　`ℤ or none` では [client.wh の最初の束縛](../design/conformance/readings/client.wh#L13) にだけ `ℕ` の検査が残る。`ℕ or none` では 0 個。どちらも利用側の判定であり、提供側の実装や証明の検査が済んだことにはならない。行を挿入すれば報告位置も移る。

この時点で [wheel/design/conformance/README.md](../design/conformance/README.md#入力と出力) の JSON を読み書きするアダプターを用意する。既存の `--adapter` に渡すコマンドは実装者が決め、ここに実行例を追記する。アダプターは入出力の変換と起動を担当する。判断は batt で書いた wheel0 がソースから行う。ケース名は結果を返すキーとしてだけ使う。

### 照合の実行例

[adapter.py](adapter.py) がソースを一時フォルダに書き出し、引数に渡したコンパイラの `check` を起動して、行単位の出力を JSON に詰め替える。

```sh
tmp/batt test wheel/wheel0
tmp/batt build -o tmp/wheel0 wheel/wheel0
python3 -B wheel/design/check_conformance.py --case integerHeader --case naturalHeader --adapter python3 -B wheel/wheel0/adapter.py tmp/wheel0
```

`check` は単独でも使える。`--root` を省くと、フォルダの全ファイルをパッケージとして検査し、公開関数の実装がそろっていることも求める。

```text
$ tmp/wheel0 check --root client.wh <client.wh、client.spec.wh、reading.spec.wh を置いたフォルダ>
accept
check client.narrow let ℕ client.wh 323
```

拒否は `reject <理由> <ファイル> <バイト> <行> <列>`、未対応は `unsupported <ファイル> <バイト> <行> <列>` の一行になり、説明は標準エラーに出る。終了コードは受理 0、拒否 1、未対応 3。アダプターは未対応を結果に数えず、照合を失敗させる。

### 判定できる範囲

- この節は手順 2 までの例に必要な範囲を示す。データ宣言、列、文字、式の中の `if` と呼び出しは[手順 3](#ソースの読み取りと字句解析)で加えた。集合の演算、`÷`、式の中の `or` は構文だけを読み、検査では未対応とする。
- 呼び出しより前の値は定数か任意の入力である。検査に反する入力があれば、`impl fn f(n: ℤ): ℕ { n }` のように静的に拒否する。呼び出しの結果や、呼び出しの後では、公開宣言だけから実際に反する値が届くとは言えないので検査を残す。
- 所属の根拠に使うのは、宣言した型、通過した検査、枝の条件、公開契約、同じ純粋な関数を等しい引数で呼んだ結果の一致。整数の一次式と論理結合で示せれば検査を省く。変数同士の積など、扱えない計算から決まるかもしれない所属は、検査を残さず未対応と報告する。
- 枝では、等しさのほか、大小比較と `≠` から分かることも使う。どの値も届かないと示せた経路には検査を残さない。
- 自分の契約は経路ごとに調べる。示せれば検査を省き、入力だけで反例があれば `contract` として拒否する。呼び出しの後で決まらない節は出口の検査として残す。`check` は残した節を `contract <関数> <節> <ファイル> <バイト>` と表示する。
- 作用、証明、型引数、`pre` を持つ関数、分割したモジュールは未対応である。

## 2 四つの出口を生成した C で確かめる

[reading.wh](../design/conformance/readings/reading.wh) を追加した `fourExits` を使う。[wheel/design/spec/07-evaluation.md](../design/spec/07-evaluation.md) 第2〜4節と [wheel/design/ir.md](../design/ir.md#検査と実行の順序) に従い、分岐、非公開関数、末尾委譲、値の受け取り、違反を実行できるところまでつなぐ。

- 生成した C を Clang でビルドする。各呼び出しに独立した引数を渡し、生成物の出口か違反を記録する。違反で一回の実行を止めても残りの呼び出しを調べる。事前計算した観測値をドライバーに埋め込まない。
- C 側では正常・異常と値の有無を独立に表現できるようにする。不在経路で値を読まない。違反には元のファイルと位置が必要で、`fail` に変換できない。
- **合格条件**　最初の 3 件を wheel0 で照合する。論理上の検査は手順 1 と一致する。15 呼び出しでは `fail 3` の委譲と受け取りが区別され、負の値は正常でも異常でも最初の束縛で違反する。負の引数だけで不在の経路を拒まない。最適化を追加するたびに、無効・有効の両方で同じ結果を確認する。

### C の生成と実行例

`emit` はパッケージを検査し、公開関数を一つ呼び出す C23 のプログラムを標準出力に書く。アダプターはこれを Clang でビルドし、呼び出しごとに起動する。実行ファイルの後の引数は Clang に渡す。

```sh
python3 -B wheel/design/check_conformance.py --case integerHeader --case naturalHeader --case fourExits --adapter python3 -B wheel/wheel0/adapter.py tmp/wheel0 -O2
```

```text
$ tmp/wheel0 emit <fourExits の 4 ファイルを置いたフォルダ> > program.c
$ clang -std=c23 -o program program.c
$ ./program client.forward 3 true true
fail 3
$ ./program client.narrow -1 true true
violation ℕ client.wh 323
```

- [check.bt](check.bt) は残す検査を [code.h.bt](code.h.bt) の命令列に置き、[emit.bt](emit.bt) はその命令列だけから C を作る。`check` が表示する検査と実行する検査は同じものになる。最適化はまだない。
- `ℤ` は `int64_t` に収まる間はその値で持ち、溢れたら多倍長に切り替える（[runtime.c](runtime.c)）。確保したメモリは解放しない。
- 戻った後に検査が残らない自己末尾再帰は、C のループにする。Clang の最適化に頼らず、`-O0` でもスタックを消費しない。それ以外の末尾の呼び出しは C の呼び出しになり、深い再帰ではスタックを使い切ることがある。
- `ℚ` を持つ関数の生成は未対応である。

## 3 wheel0 で wheel1 をビルドする

**この手順の入力は wheel1 自身のソース一式。** 現時点では未作成のため、まず wheel1 の最初のモジュールを wheel で書き、それを wheel0 の次の入力にする。小さな整数式の言語を扱う [compiler](../design/examples/compiler/) は別のアプリである。

| wheel1 に書く部分 | wheel0 に必要な機能を判定する入力 |
| --- | --- |
| ソースの読み取りと字句解析 | 論理ファイル名と原文のバイト列を受け、Unicode 記号を含む有効な入力と不正な UTF-8 を区別し、位置を返す。列、添字、数、レコードを使う |
| 構文解析と宣言の照合 | 実際の wheel1 のモジュールを読み、相互の参照、公開宣言、実装、式を扱う。直和型、分岐、再帰、集合や写像はそのソースが使う範囲で加える |
| 型検査と意味層 | 自分の宣言と本体を検査し、解決先、所属の根拠、出口、違反位置を記録する。必要な契約や証明を無視して通さない |
| C 出力と入口 | 診断または C のファイル一式を返す。ホストはファイルの入出力、Clang の起動、実行を担える。字句解析、検査、コード生成をホストや wheel0 に委譲しない |

各部分で、wheel0 が扱えない最小のソースを切り出して実装し、元のモジュールで再確認する。wheel1 の実装を自然に書けるかも調べる。コンパイラ専用の組み込みや検査の免除を加えない。利用する機能と未対応の機能を分けて記録する。

**合格条件**　wheel0 が wheel1 の全ソースから生成した C を Clang でビルドする。その実行物で `integerHeader`、`naturalHeader`、`fourExits`、`signature` を照合する。正常な入力でさらに C を生成して実行でき、不一致は拒否できる。まだ自分自身をビルドできるとは判定しない。

世代ごとに次の `adapter` をその世代を起動するコマンドに置き換える。ここでは適合例の比較だけを行う。生成物の一致は次の手順で別に確認する。

```sh
python3 -B wheel/design/check_conformance.py --case integerHeader --case naturalHeader --case fourExits --case signature --adapter adapter
```

### ソースの読み取りと字句解析

最初の部分は [source.wh](../wheel1/source.wh)（UTF-8 の復号と位置）と [lexer.wh](../wheel1/lexer.wh)（仕様 01 の字句）である。wheel0 は両方を受理し、実行時の検査を一つも残さない。次のコマンドは生成した C をビルドし、約 3,160 件の入力で字句、位置、誤りの理由を[設計側のモデル](../design/check_lexical.py)と比べる。入力には wheel/ 以下のすべての `.wh` を含む。

```sh
python3 -B wheel/wheel1/check_lexer.py tmp/wheel0 -O0
```

```text
$ tmp/wheel0 emit wheel/wheel1 > wheel1.c
$ clang -std=c23 -o wheel1 wheel1.c
$ ./wheel1 lexer.lex @source.wh
ret Tokens([Token { kind ≔ Keyword, spelling ≔ "let", …
```

このソースのために wheel0 に加えたものは次のとおり。どれもソースの名前には依存しない。

| 加えたもの | 範囲 |
| --- | --- |
| データ宣言 | 直和型（再帰を含む）、レコード、`{ x ∈ T \| P }`。型引数と計算項目は未対応 |
| 式 | 文字列、列、添字、項目、レコード、`++`、`Code`、`indices` と集合リテラルへの `∈`、式の中の `if`、`failed ⇔ false` を宣言した関数の直接の呼び出し |
| 本体 | `match`（一段のパターン）、`if let`、`let Code(n) ≔ c` |
| 根拠 | 整数の一次式と論理結合。[types.bt](types.bt) が型、[values.bt](values.bt) が等式と一次式を扱う |

- 添字、`Code`、レコードの項目の条件は、枝と短絡の条件、部分型、呼び出し先の公開契約から示す。例えば `has(src, i, s)` の `post result ⇒ i ∈ indices(src)` により、呼び出し側は真の枝で `src[i]` を読める。示せない添字と `Code` は、検査を残せる場合でもまだ `unsupported` にする。
- 整数の判定は変数を順に消去する。成立を示せた場合だけ使い、示せない場合を反例とはみなさない。
- 列は末尾への追加が償却定数時間になるように持つ。どちらの列の値も変わらない。

まだ扱えないものは、集合の値、写像、内包表記と集計、証明、`pre` のある関数、型引数、分割モジュール、作用、`ℚ` の生成である。

### 構文解析

[tree.spec.wh](../wheel1/tree.spec.wh) が構文木、[phrase.wh](../wheel1/phrase.wh) が式、本体、型、契約、[parser.wh](../wheel1/parser.wh) が改行の結合とファイル単位の宣言を扱う。仕様 02 と 03 の構文を、wheel1 自身が使わない証明、作用、集計も含めて読む。名前の解決と、公開宣言と実装の照合はまだ行わない。

wheel0 は全ソースを受理し、実行時の検査を一つも残さない。次のコマンドは生成した C をビルドし、約 5,800 件の入力で木を[設計側のモデル](../design/check_declarations.py)と比べる。入力は wheel/ 以下のすべての `.wh`、モデル自身の検査が読む入力、それらの字句を無作為に変えたものである。

```sh
python3 -B wheel/wheel1/check_parser.py tmp/wheel0 -O0
```

```text
$ ./wheel1 parser.parse Implementation @source.wh
ret File(Unit { platform ≔ [], imports ≔ [], …
```

- 受理と拒否、受理した木は全件一致する。誤りの位置は仕様にないため、モデルが予約語を構文より先に調べる場合と、並びや式を読み終えてから報告する場合だけ、違いを認める。
- 並び、二項演算、`let`、宣言の繰り返しは自己末尾再帰なので、長さではスタックを消費しない。入れ子では消費する。`-O0` の限界は括弧が約 550 段、`else if` の連鎖が約 800 段で、超えると診断を出さずに異常終了する。

このソースのために wheel0 に加えたものは次の三つである。

| 加えたもの | 範囲 |
| --- | --- |
| `let ケース(…) ≔ e` と `?` | 一段のパターン。合わないケースと不在は、`ret` と `fail` の区別を保って返す。返す値にも戻り型の所属と契約を確かめる。中身の型引数と入れ子のパターンは未対応 |
| `if` 式の値が `ℕ` に属する根拠 | それぞれの枝の条件の下で示す |
| 生成したプログラムの引数 | 中身のないケースを名前で渡せる |

### 公開宣言と実装の照合

仕様 04 を扱う。ファイルの参照、名前解決、公開宣言と実装の対応、入口の `impl[…]` の選択を調べる。

| モジュール | 担当 |
| --- | --- |
| [names](../wheel1/names.spec.wh) | 宣言元と束縛の位置で表した型と式、その比較、問題の報告 |
| [package](../wheel1/package.wh) | ファイルの参照、`use` と `on`、宣言の一覧 |
| [scope](../wheel1/scope.wh) | 一ファイルの中の名前解決。型、契約、本体、証明 |
| [grid](../wheel1/grid.wh) | 刻みの値 |
| [shape](../wheel1/shape.wh) | 所属条件を外し、候補を区別する入力型 |
| [pairing](../wheel1/pairing.wh) | 重複、対応、シグネチャの一致 |
| [host](../wheel1/host.wh) | ホストが読んだファイルを受け取る入口 |

wheel0 は全ソースを受理し、実行時の検査を一つも残さない。次のコマンドは約 3,000 のパッケージで[設計側のモデル](../design/names.py)と比べる。受理なら対応と、解決したシグネチャの木を比べる。拒否なら理由の種類を比べる。無作為に変えて問題が二つ以上になった入力だけは、先に見つける問題の違いを認める。

```sh
python3 -B wheel/wheel1/check_pairing.py tmp/wheel0 -O0
```

パッケージのフォルダで論理パスを一行ずつ書いたファイルを渡す。三つ目は調べるファイルの指定で、空なら全部を調べる。

```text
$ ls *.wh > paths; : > roots
$ ./wheel1 host.check @paths @paths @roots
ret Matched([Pair { public ≔ Place { file ≔ "grid.spec.wh", …
```

- 呼び出す候補の選択は、実引数の型が要るため含まない。型検査で扱う。
- 本体の名前は解決するが、解決した木は返さない。モデルとの比較も受理と拒否だけである。
- 名前は宣言の一覧を先頭から探す。wheel1 自身の全ソースは `-O0` で約 0.3 秒、最大メモリは約 82 MB である。

このソースのために wheel0 に加えたものは、レコードリテラルの項目を改行で区切る書き方と、生成したプログラムに複数のファイルを渡す引数である。入れ子の列でも、各要素の所属を受け取る時に確かめる。

### 型検査

仕様 05 のうち、型の形、呼び出す候補の選択、値の有無を調べる。値が型の条件を満たすか、契約と出口が守られるかは次の意味層で扱う。

| モジュール | 担当 |
| --- | --- |
| [solve](../wheel1/solve.wh) | 型変数の代入と単一化 |
| [typed](../wheel1/typed.spec.wh) | 型と呼び出し先を決めた式。意味層が受け取る |
| [typing](../wheel1/typing.wh) | 式、束縛、枝、契約の条件、型の条件の検査 |

候補は実引数の形だけで選び、期待する型は選んだ後に合わせる。型変数は、束縛の右辺、条件、返す式をそれぞれ調べ終えた時点で決まっていなければならない。`match` は全ケースを扱うか、`?` に伝える不在か別のケースがあるか、契約の節が `defined`、`failed`、`result` を参照できる位置かも調べる。

```sh
python3 -B wheel/wheel1/check_types.py tmp/wheel0 -O0
```

一回に約 3,000 件を次の三つと比べる。環境変数 `SEED` で無作為な変形を変えられる。

| 比べる相手 | 入力 | 比べるもの |
| --- | --- | --- |
| [設計側のモデル](../design/type_rules.py) | 仕様 05 と 06 の適合例と、その字句を変えたもの | 受理と拒否、選んだ宣言。所属の判定は外す |
| wheel0 | wheel1 のソースと小さな関数の字句を変えたもの | wheel0 の受理と、型、名前、引数、不在による拒否 |
| 手で決めた答え | 227 件 | 受理、拒否の理由、未対応 |

モデルが受理して wheel1 が未対応と答えた入力は、食い違いに数えず件数を表示する。型付きの木の中身は、次の意味層の照合で命令列にして動かし、確かめる。

入口は `host.typing` で、引数は `host.check` と同じである。次の構文は誤りと区別して `Unsupported` を返す。

- 作用、`tx`、失敗の詰め替え、証明の本体、`trace`、`by`、`with`
- 関数値と匿名関数、計算で決まる項目や型の条件を持つレコード
- 入れ子のパターン、直和型以外への `match`、型引数の違う別ケースの `?`

このため `wheel/design/examples` の例は、まだどれも型検査を通らない。wheel1 自身の全ソースは受理する。`-O0` で約 0.5 秒、最大メモリは約 210 MB である。

この比較で、wheel0 が仕様に反する次の入力を受理していたことが分かり、拒否するように直した。

| 入力 | 根拠 |
| --- | --- |
| 同名の局所値や項目に隠れた修飾名、型名、ケース名の使用 | [仕様 04](../design/spec/04-names.md) 式の中の名前 |
| 必ず値を返す右辺に付けた `?` | [仕様 07](../design/spec/07-evaluation.md) 出口を受け取る順序 |
| 公開したケースと同じ名前の非公開関数 | [仕様 04](../design/spec/04-names.md) |

### 意味層

仕様 05、07、08 のうち、値が型の条件を満たすか、契約と出口が守られるかを経路ごとに調べる。示せないものは実行時の検査として残し、反例になる入力が必ず届く違反は拒否する。検査した関数は、C 出力に渡す命令列にする。

| モジュール | 担当 |
| --- | --- |
| [facts](../wheel1/facts.wh) | 値の等しさ、整数の一次式、条件。一つの経路で分かっていることからの証明 |
| [code](../wheel1/code.spec.wh) | 命令列。呼び出し、出口、残した検査、枝 |
| [meaning](../wheel1/meaning.wh) | 型付きの木をたどる判定と、命令列の組み立て |

判定の手順は wheel0 と同じである。残した検査は命令列の中に置くので、報告する検査と実行する検査は一致する。整数のリテラルは値で持つため、桁数の上限はない。

```sh
python3 -B wheel/wheel1/check_meaning.py tmp/wheel0 -O0
```

一回に約 3,300 件を次のものと比べる。環境変数 `SEED` で無作為な入力を変えられる。

| 比べる相手 | 入力 | 比べるもの |
| --- | --- | --- |
| [独立な解釈器](../wheel1/random_programs.py) | 無作為なプログラム | 拒否に反例があること。受理したものは、[命令列を動かした](../wheel1/machine.py)出口と違反 |
| [設計側のモデル](../design/case_model.py) | 引数と束縛の所属だけを使う本体 | 受理、拒否、残る検査の位置 |
| wheel0 | 上の二つ、小さな関数、wheel1 のソースと、それらの字句を変えたもの | 受理、拒否、未対応の別、残る検査、拒否の位置 |
| 手で決めた答え | 判定 72 件、実行 14 件 | 残る検査の有無、拒否の規則、呼び出しの結果 |
| [適合例](../design/conformance/README.md) | 本体を調べる 10 件 | 状態、所属の検査、呼び出しの結果 |
| wheel0 が生成した C | wheel1 自身の命令列で字句解析、宣言の照合、型検査、意味層を動かしたもの | 出力の値 |

- 引数と項目の検査の位置は、wheel1 が式の先頭、wheel0 が演算子などを指す。比較ではこの差を認める。
- 型と所属の両方に誤りがあれば、wheel1 は全体の型の誤りを先に答える。
- wheel0 が未対応で wheel1 が判定した入力は、件数を表示する。式の中の `n ∈ ℕ` や刻みの型の受け渡しなどである。

入口は `host.meaning`（判定と残る検査）と `host.program`（命令列を含むすべて）で、引数は `host.check` と同じである。型検査が未対応とするもののほか、次を `Unsupported` とする。

- `pre` のある関数、型引数のある関数
- 集合の値、写像、内包表記、集計、量化、組、`ℚ`、式の中の `or`、`match`、`if let`
- 条件の中の呼び出しと `if`、`failed ⇔ false` を宣言していない関数の、式の中の呼び出し
- 示すことも反例を挙げることもできない所属、契約、添字のうち、実行時の検査にできないもの

次の保守的な判定も wheel0 と同じである。

- 呼び出し先の `defined ⇔ n > 0` のように比較を使う節は、呼び出し側の `defined` と `failed` の証明に使わない。同じ節を書いても検査が残る。
- `ℕ` の `n − 1` を `ℕ` で受け取るような、`n = 0` だけが反例の違反は、拒否でなく未対応になる。

wheel1 自身の全ソースは、残る検査なしで受理する。`-O0` で約 1.2 秒、`-O2` で約 0.3 秒、最大メモリは約 480 MB である。

このソースのために wheel0 に加えたものは、`[…]` と `++` で作った列の所属を部分から示す規則である。比較で見つかった wheel0 の見逃しも直した。`Code` という名前の関数があるとき、`let Code(n) ≔ c` の `Code` はその関数を指すので拒否する（[仕様 04](../design/spec/04-names.md)、[仕様 06](../design/spec/06-operations.md)）。

`tx` は、プラットフォームとの開始、確定、取り消しの受け渡しが仕様で決まっていない。作用とともに未対応のままにする。

### C 出力と入口

命令列から C23 のプログラムを作り、wheel1 をコマンドとして使えるようにする。

| ファイル | 担当 |
| --- | --- |
| [spelling](../wheel1/spelling.wh) | 十進数、C の文字列、モジュール名 |
| [layout](../wheel1/layout.wh) | 使う型、文字列、列の所属の検査を集め、番号を振る |
| [emit](../wheel1/emit.wh) | 型、関数、検査、公開関数を呼ぶ `main` の C |
| [report](../wheel1/report.wh) | `check` の出力行、拒否の規則名、説明 |
| [host](../wheel1/host.wh) | `host.report` と `host.emit`。終了コードと、標準出力と標準エラーに書く文字列を返す |
| [host.c](../wheel1/host.c) | フォルダを読み、上の二つを呼び、答えを書く |
| [runtime.c](../wheel1/runtime.c) | どのプログラムにも共通の C。wheel0 は[自分の写し](runtime.c)を使う |

`host.c` は字句解析、検査、コード生成を行わない。`emit` の出力は `runtime.c` の後に `host.emit` の答えを続けたものである。生成した C を `-DWHEEL_HOST` で読むと `main` が外れ、公開関数を `wheel_<モジュール>_<関数>` の名前で呼べる。これはコンパイラを動かすための接続で、アプリのプラットフォームとの接続は手順 7 で決める。

```sh
tmp/wheel0 emit wheel/wheel1 > tmp/wheel1.c
clang -std=c23 -O2 -DWHEEL_HOST -include tmp/wheel1.c -o tmp/wheel1 wheel/wheel1/host.c
tmp/wheel1 check wheel/wheel1
python3 -B wheel/design/check_conformance.py --case integerHeader --case naturalHeader --case fourExits --case signature --adapter python3 -B wheel/wheel0/adapter.py tmp/wheel1
```

コマンド、出力行、終了コードは wheel0 と同じなので、同じ `adapter.py` をつなげる。**手順 3 の合格条件である上の四例は、`-O0`、`-O2`、サニタイザのどれでも一致する。** 本体を調べるほかの六例も一致する。

```sh
python3 -B wheel/wheel1/check_emit.py tmp/wheel0 -O0
```

| 確かめること | 方法 |
| --- | --- |
| 自己再ビルド | wheel1 が自分のソースから出した C で作り直した wheel1 が、同じ C を出す |
| 生成した C の動作 | 無作為なプログラムと手で決めた例、約 480 個を wheel0 と wheel1 で C にし、約 8,400 回の呼び出しの出口と違反を[独立な解釈器](../wheel1/random_programs.py)や手で決めた答えと比べる |
| 判定行 | 約 1,300 件で、`check` の判定と残る検査を wheel0 と比べる |

- 分割したモジュールは wheel1 だけが読む。
- `ℚ`、型引数のある型など、C での表し方がない型を使う関数があれば、`check` が受理しても `emit` は `unsupported` を返す。
- 刻みの型を引数に持つ関数は生成するが、コマンドからは呼べない。
- 生成したプログラムはメモリを解放しない。wheel1 自身のソース約 10,800 行の `emit` は `-O2` で約 0.4 秒、`-O0` で約 1.8 秒、最大メモリは約 650 MB である。

この照合の準備で wheel0 の誤りが一つ見つかった。`[any(n)]` を `Seq[ℕ]` で受け取るとき、検査が残ると報告しながら、生成した C は要素を調べていなかった。全要素を調べる関数を生成するように直した。

手順 3 はここまでである。

## 4 セルフホストして開発を移す

同じ wheel1 のソース一式を W とし、同じ環境・オプション、毎回空の出力先で次を行う。C 一式には生成ヘッダーと実行に必要な生成ファイルを含む。

| 世代 | W を処理するコンパイラ | 得られるもの |
| --- | --- | --- |
| 1 | batt で書いた wheel0 | C1 を Clang でビルドした wheel1 の実行物 S1。ここまでが手順 3 |
| 2 | S1 | C2 とその実行物 S2 |
| 3 | S2 | C3 とその実行物 S3 |

**合格条件**　世代 2 以降は batt、wheel0、Python の照合モデルをコンパイル経路から外す。C2 と C3 の相対パスと全ファイルのバイト列が一致し、S1、S2、S3 が手順 3 の四例で同じ期待値を満たす。C1 は別の実装が出力するので C2 との一致を要求しない。同じ誤りを繰り返しても不動点にはなり得るため、適合結果も確認する。

確認した世代から再出発できるよう、生成 C 一式、必要なホスト、ビルド手順とソースの版を保存する。空の作業場所で復元し、wheel1 の一箇所を変えてビルドし直し、変更が効くことを確かめる。新構文を使い始めるときは、旧構文だけでその構文を読める世代を先に作る。

### 結果

合格条件をすべて満たした。以後のコンパイラは [wheel/Makefile](../Makefile) が、保存した種から Clang だけで作る。

```sh
make -C wheel                    # 種から今のソースのコンパイラを作る。tmp/wheel/wheel
make -C wheel selfhost           # 作り直しても同じ C が出ることを確かめる
make -C wheel update-bootstrap   # selfhost を通った今のコンパイラを次の種にする
python3 -B wheel/wheel1/check_selfhost.py tmp/wheel0
```

[wheel/bootstrap](../bootstrap/) に、生成した C（`wheel1.c`）、ホスト（`host.c`、`runtime.c`）、それを作ったソースのハッシュ（`sources.txt`）を保存した。C 一式は `wheel1.c` の一ファイルで、パスは論理パスだけを含む。種は、今のソースを読めれば古くてよい。種では読めない構文をソースで使い始める前に更新する。

`check_selfhost.py` が確かめることは次のとおりである。

| 項目 | 結果 |
| --- | --- |
| 三世代 | C2 と C3 が一致（1,660,712 バイト）。S1、S2、S3 のそれぞれで、四例を含む本体の適合例 10 件が期待どおり |
| 復元 | 種、ソース、Makefile だけの空の場所で、`PATH` に Clang、`cmp`、`mkdir` だけを置いて作り直す。できた C は C2 とも種とも一致 |
| 実装一箇所の変更 | 診断の文を変えて作り直すと、変えた文が出る。誤った変更では位置を示して止まり、前のコンパイラが残る |
| 公開宣言の変更 | 関数一つを改名して使う側も直すと、作り直した C に新しい名前が現れ、再び不動点に達する |

Apple Silicon の Mac で、ほかの項目と並べて動かしたときの時間と最大メモリは次のとおり。

| 作業 | 時間 | メモリ |
| --- | --- | --- |
| 種から作り、不動点まで確かめる | 約 14 秒 | 約 620 MB |
| 実装一箇所の変更から新しいコンパイラまで | 約 8 秒 | 約 620 MB |
| 公開宣言一つの変更から新しいコンパイラまで | 約 8 秒 | 約 620 MB |

どの変更でも全ファイルを検査し直す。検査と C 出力は `-O2` で約 0.4 秒なので、時間の大半は一つの大きな C に対する Clang の `-O2` である（一回約 5 秒）。間の世代は `-O0` で作る。先に改善するなら、生成する C の分割と、解放しないメモリである。

`wheel0` は、`check_*.py` が比べる相手として残す。コンパイラを作る経路では使わない。

[batt の Makefile](../../Makefile#L30) と [CHANGELOG.md](../../CHANGELOG.md#L335) には、自己再ビルドの確認と、その後の分割コンパイル・キャッシュの導入が記録されている。wheel でも初回ビルド、実装一箇所だけの変更、公開宣言の変更を分け、再検査したファイル、経過時間、ピークメモリを記録する。開発を妨げる処理から改善する。日々の変更で三世代すべてを作り直す必要はない。

## 5 セルフホスト後に命中処理で五層をつなぐ

[scene.spec.wh](../design/fixtures/impact/scene.spec.wh)、[frames.wh](../design/fixtures/impact/scene.wh/frames.wh)、[impact.wh](../design/fixtures/impact/scene.wh/impact.wh) を同一モジュールとして読む。集合、写像、内包表記、総和は [wheel/design/spec/06-operations.md](../design/spec/06-operations.md)、同時更新は [wheel/design/spec/07-evaluation.md](../design/spec/07-evaluation.md) 第5節に従う。

1. まず直接評価する経路で、同じ相手への二発、死亡を含む更新、旧版保持、機械語の幅を超える値を照合する。
2. [wheel/design/ir.md](../design/ir.md#セルフホスト後の到達点) の五層を通し、等価変形の根拠、走査の選択、二つの呼び出し元での寿命の違い、生成した C をたどれるようにする。
3. **合格条件**　[wheel/wheel0/optimization.md](optimization.md#命中処理の合格条件) の結果と生成手順の両方を満たす。既存の [check_ir.py](../design/check_ir.py) は配置と寿命を与えた設計実験。ここで求める推論は処理系が行う。

### 直接評価の結果

手順 5 の 1 は通った。

命中処理を名前で見分ける処理はない。集合、写像、内包表記、∑ ∏、∀ ∃、計算で決まる項目、`with`、組、型引数の具体化を、一般の機能として wheel1 に加えた。ソースは wheel0 でもビルドできる。

```sh
make -C wheel
python3 -B wheel/design/check_impact.py --adapter python3 -B wheel/wheel0/adapter.py tmp/wheel/wheel -O2
python3 -B wheel/wheel1/check_collections.py tmp/wheel/wheel -O1
```

| 対象 | 結果 |
| --- | --- |
| 命中処理の 3 パッケージ、26 呼び出し | `-O0`、`-O2`、`-O1` とサニタイザのどれでも期待値と一致 |
| 手で答えを決めた 22 例 | 判定、残る検査、呼び出しの結果が一致 |
| 無作為な関数 1,500 個 × 448 入力 | 受理したものは命令列の結果が一致し、証明済みとした契約と所属に反例なし。生成した C も約 6,600 呼び出しで一致 |
| わざと壊した 10 通りの wheel1 | どれも `check_collections.py` が検出 |

- **所属の推論**　型に書いた集合は、その場所での値として扱う。`target: hits → w.alive` から `target[b] ∈ w.alive` を、内包表記からその範囲と条件を導く。任意の要素について調べた事実は外へ持ち出さない。集合が空かもしれないためである。
- **残る検査**　`max` の契約は結果が非負だとは言わない。このため `hp: players → ℕ` の確認が一つ、`with` で完成した値への実行時検査として残る。
- **型引数**　本体はどの型でも成り立つことを一度調べ、C は使う型の組ごとに作る。
- **表現**　この時点では、集合と写像を値の並びで持ち、線形に探した。命中処理は相手と弾の数の積に比例し、`with` は写像全体を写した。改善は次の節に書く。
- **コマンドの引数**　表示と同じ綴りで書く。例は `'World { players ≔ {#0}, hp ≔ {#0 ↦ 10} }'`。計算で決まる項目は書かない。`#0` は個体の番号。値が仮引数の型に属さなければ呼び出さない。型引数のある関数、自分自身を含む型、中身のあるケースを持つ型の引数はコマンドから渡せない。

次は拒否と区別して未対応（unsupported）と報告する。

- ⋃ ⋂、写像どうしの集合演算、複数の束縛や `⊆` を使う量化、列の添字の更新、組のパターン。
- キーが束縛そのものでない写像の内包表記と、キーが互いに違うと示せない写像。定義域にあると示せないキーの読み出しと更新。
- 契約の条件の中の `if`。
- 型の表示で引数の名前は出せず、`$1→ℕ` のように番号で示す。

ソースが増えたため、wheel1 自身の検査と C 出力は `-O2` で約 0.4 秒から約 0.6 秒、最大メモリは約 860 MB になった。

### 五層と最適化の結果

手順 5 の 2 と 3 は通った。`emit` は受理したプログラムを五層に通してから C を出す。`emit --direct` は書かれたとおりの手順を出し、意味の比較に使う。`explain` は、選んだ手順と根拠を層ごとに一行ずつ出す。

```sh
make -C wheel
tmp/wheel/wheel explain wheel/design/fixtures/impact
python3 -B wheel/wheel1/check_optimize.py tmp/wheel/wheel
COUNTS=1 python3 -B wheel/wheel1/check_optimize.py tmp/wheel/wheel   # 段階ごとの計数も表示する
```

| 層 | 実装 | 命中処理で残る記録 |
| --- | --- | --- |
| 意味 | `meaning.wh`、`code.spec.wh` の `Claim` | 引数の型から分かること、呼び出し前に一度だけ行う所属検査、更新前の HP だけを読む式 |
| 代数 | `algebra.wh` | 相手が弾の行き先の像であること、同じキーの行だけを足すこと、威力が非負で `(h ∸ a) ∸ b = h ∸ (a + b)` が成り立つこと。`∸` は下限を 0 とする引き算。完成後の `ℕ` の検査は、項から成り立つので省く |
| 計画 | `plan.wh` | 相手ごとの探索、キー別の合計表、行ごとの更新の三候補について、走査、表、複製の数と採否の理由 |
| 配置 | `plan.wh` | 旧 HP の領域に書くか、一度写して書くか。その理由 |
| 命令 | `emit.wh`、`runtime.c` | 生成した C の注釈 `// plan f3own.v35`。`explain` の同じ印と対応する |

各行は元の位置で始まる。機械語は `clang -std=c23 -O2 -g -fno-inline -c` の後に `objdump -d --disassemble-symbols=_f3own` でたどれる。`f3own` は弾の一つのループで、キーの検索が 3 回、比較の後の引き算と書き込みが 1 回ずつである。

命中の 8 条件を計数用のビルド（`-DWH_COUNT`）で一度ずつ動かした。更新に入った後の弾の走査はどれも 1 回、被弾者の集合と合計表の構築は 0 回。表は均等に当てた場合。先頭に集中させても、更新の列は同じである。

| 呼び出し、人数 | 更新での HP の複製 | 更新での追加確保 | 確保の合計（読み取り、検査、更新、出力） |
| --- | --- | --- | --- |
| `advance`、64 | 0 回 | 0 個 | 102,074 バイト |
| `replay`、64 | 1 回、1,536 バイト | 2 個、1,576 バイト | 105,690 バイト |
| `advance`、4,096 | 0 回 | 0 個 | 6,768,362 バイト |
| `replay`、4,096 | 1 回、98,304 バイト | 2 個、98,344 バイト | 6,998,010 バイト |

生成したプログラムは確保した領域を解放しないので、確保の合計がそのままピーク生存量になる。キーから行を引く索引は、引数の読み取りと検査の間に作られ、更新中には作られない。値域と所属の検査のための走査は、更新とは別に数えている。

| 照合 | 結果 |
| --- | --- |
| 命中処理の 26 呼び出し | 最適化の有無 × `-O0`、`-O2`、`-O1` とサニタイザの 6 通りで期待値と一致 |
| 書き方を変えた 31 例 | 選んだ手順と複製の回数が手で決めたものと一致し、値も一致 |
| 無作為な更新の式 120 個 | 最適化の有無によらず、Python で計算した答えと一致 |
| `check_collections.py` | 最適化の有無の両方で一致 |

31 例は、変換してよいものと見送るべきものの両方を含む。`target[b] = p` の左右の交換、`max(0, power[b] − 1)`、名前の変更では同じ手順を選ぶ。`≠`、行の条件の違い、相手で変わる量では相手ごとの探索を残す。威力が `ℤ` なら、下限が途中で効くのでキー別の合計表を使う。

- **領域の引き継ぎ**　書き込める版の関数（`f3own`）は、必要な関数にだけ作る。使うのは、コマンドの入口と、引数がそこで最後の使用になり、ほかの値から届かない呼び出しだけである。ホストが `wheel_…` で呼ぶ関数は、引数に書き込まない。
- **索引**　集合と写像は 8 件までは線形に、それより多ければハッシュ表で探す。表は最初に必要になったときに作る。
- **繰り返しの外での計算**　引数の計算項目は、集計の中で何度読んでも一度だけ計算する。

次の場合は、正しいが手間が残る。

- 自分を繰り返す関数の引数と、呼び出しの結果は、ほかの値と領域を分け合うかもしれないとみなし、更新のたびに写像を一度写す。
- 集計が条件の枝の中の式にある場合など、`with` の右辺と同じ並びにない集計は、行ごとの更新にしない。
- 数は 64 ビットに収まるかを演算のたびに調べる。固定幅の列にはしない。

wheel1 自身には集計がないので、選ぶ手順は変わらない。ソースが増えたため、自分の C 出力は `-O2` で約 0.6 秒から約 1.0 秒、最大メモリは約 860 MB から約 1,140 MB になった。

実用性能の比較（手順 8）はまだ行っていない。

## 6 取引を除く適合例を扱う

[wheel/design/conformance/README.md](../design/conformance/README.md#一覧) で先に通した例を保ち、残りを次のまとまりで一つずつ追加する。結果の意味は [wheel/design/spec/08-contracts.md](../design/spec/08-contracts.md)、[wheel/design/spec/09-effects.md](../design/spec/09-effects.md)、[wheel/design/spec/10-tests.md](../design/spec/10-tests.md) に従う。

| 対象 | 合格条件 |
| --- | --- |
| `nameCharacter`、`ordinaryAssert`、`arithmetic` | 字句・構文の違反位置と演算の結合順が一致する |
| `signature`、`privateName`、`optionalRet`、`negativeConstant` | 不一致、可視範囲、不在、所属のいずれで拒否したかが一致する |
| `length`、`emptySequence` | 任意長で成立する証明と空列で崩れる証明を区別する。有限個の成功で一般化しない |
| `allowedRead`、`missingPermission` | 実体ごとに必要な操作を求め、読み取りの許可が欠けていれば拒否する。外部操作の実行は手順 7 で確かめる |
| `allButtons`、`someButtons` | 16 組の完了と 15 組での打ち切りを区別する。探索予算を値域に置き換えない |

全 18 件から `transactionBounds` と `transaction` を除いた 16 件を、最適化の有無を変えて照合する。追加で、非公開関数にも検査が届くこと、途中再開と依存先の変更で古い成功を誤用しないことを確認する。16 件だけで仕様全体を検査できたとは扱わない。

### 適合例の結果

`tx` に関わる `transaction` と `transactionBounds` は保留し、残る 16 件が、最適化の有無 × `-O0`、`-O2`、`-O1` とサニタイザの 6 通りで期待値と一致した。`tx` の新しい構文は読まず、使っているファイルを未対応と答える。

```sh
make -C wheel
python3 -B wheel/design/check_conformance.py --case length --case emptySequence --case allowedRead --case missingPermission --case allButtons --case someButtons --adapter python3 -B wheel/wheel0/adapter.py tmp/wheel/wheel -O2
python3 -B wheel/wheel1/check_proofs.py tmp/wheel/wheel
python3 -B wheel/wheel1/check_search.py tmp/wheel/wheel
```

`WHEEL_DIRECT=1` を付けると、アダプターは最適化しない C を使う。

| 出力に加えた行 | 意味 |
| --- | --- |
| `proof <モジュール.名前> <ファイル> <バイト>` | 手順と結論をすべて静的に示した証明。非公開のものも含む |
| `given <仮引数> <value か length> <値>` | 拒否の次に続く、反例の入力 |
| `effect <モジュール.名前> <実体の番号> <操作> <ファイル> <バイト>` | 本体のどれかの枝が必要とする外部の操作 |

**証明**　手順は経路ごとに調べ、結論を各経路の終わりで示す。示せなければ、整数は −1 から 2、列は長さ 0 から 2 の入力（最大 63 組）でやり直す。その入力が必ず届き、条件が偽だと示せたときだけ反例として拒否する。小さい入力で成り立っても受理の根拠にはせず、未対応と答える。証明の中の呼び出しは、同じモジュールなら本体を計算し、別のモジュールなら `f(x)↓` を結論に持つ公開の証明から値を得る。結果を保存しないので、依存先を変えたときに古い成功は使われない。

**通常の effect**　必要な操作を本体の全部の枝から集め、宣言した上限と比べる。呼び出し先は宣言の上限だけを見る。実体は仮引数の名前でだけ渡せ、値としては使えない。C への接続は[手順 7](#接続の結果) で行い、作用のある関数を含むパッケージの `emit` は未対応と答える。

**全数検査**　`search <モジュール.関数> <フォルダ>` は、その関数と依存先だけを調べ、入力に番号を付けて一つずつ実行する C を出す。非公開の関数も指定できる。どの値にも番号が一つだけ付き、有限の型は番号が尽きる。

| 結果 | 意味 |
| --- | --- |
| `exhaustive` | 有限の入力をすべて実行し、違反がなかった |
| `incomplete` | 入力は有限で、件数の上限か、終わらない入力で止めた |
| `sampled` | 入力が無限にあり、途中まで実行した。証明ではない |
| `counterexample` | 違反した入力がある。値を示す |

[search.py](../wheel1/search.py) は途中再開を受け持つ。生成した C の全文、Clang の版、引数が前回と同じときだけ続きから始め、新しく調べた件数と引き継いだ件数を分けて示す。

```sh
python3 -B wheel/wheel1/search.py --record tmp/damage.json --inputs 8 tmp/wheel/wheel duel.damage wheel/design/examples/game
```

| 照合 | 結果 |
| --- | --- |
| 手で決めた証明 50 件 | [13-proofs](../design/13-proofs.md) の「変更後にどこまで検査し直すか」の変更、循環する証明、本体のない証明を含めて一致 |
| 手で決めた effect 22 件 | 受理と必要な操作、拒否の規則が一致 |
| 無作為な証明 6,000 件 | 受理したものに、範囲内で偽になる手順や結論はない。拒否したものにはすべて反例がある。約 6% は未対応 |
| 列挙 14 型 | 重複がなく、有限の型は全値、無限の型は決めた小さい値がすべて出る |
| 無作為なプログラム 600 件の探索 | 反例は解釈器でも違反になり、見つからなかったものは解釈器の入力でも違反しない。約 45% は拒否か未対応で、探索まで進まない |
| 再開 | 続きからの実行、本体、契約の変更、書き換えた記録と壊れた記録、終わらない関数で期待どおり |
| わざと壊した 16 通り | 15 通りを検査が見つけた。残る一つは、拒否が未対応に減るだけで、誤った答えにはならない |

まだ扱わないもの:

- 帰納法を使う証明、証明の中での再帰する関数と `pre` のある関数の呼び出し、`by`。
- 探索での `pre` のある関数、型引数のある関数、同じ名前で重ねた関数、作用のある関数、集合、写像、関数を引数に取る関数。
- `{ n ∈ ℕ | n < 5 }` のような型は、元の型が無限なので、全部を試しても `sampled` と答える。
- `fresh`、状態を持つ effect、作用の変数。

## 7 通常の effect を C に接続する

**初版の目標は、wheel1 でビルドしたアプリが `Fs` を使ってファイルを読み書きできること。** 手順 6 の `check` で操作と許可を照合できる。次はヘッダー生成、実体の受け渡し、外部操作の実行を wheel1 に実装する。wheel0 の機能追加、`tx`、`fresh`、外部状態の契約、作用変数、三つの実用例の完成は今回の条件に含めない。

- **言語仕様**　[wheel/design/spec/09-effects.md](../design/spec/09-effects.md#2実体の受け渡しと操作の許可) の実体と上限、[wheel/design/spec/07-evaluation.md](../design/spec/07-evaluation.md) の出口と評価順を守る。外部実装が公開契約を守ることは信用する。
- **初版の C 接続案**　[wheel/design/proposals/effects/README.md](../design/proposals/effects/README.md) に各作者が書く全ファイルと C の型を示す。ここでは既存の C の提供者とプラットフォームを変更せずに接続できることを判定に使う。内部表現、アロケーターの実装、CLI の名前、ビルドの分割方法は実装者が選べる。
- **設計検証用の試作**　[wheel/design/proposals/effects/prototype.md](../design/proposals/effects/prototype.md) は比較用。Python の試作を wheel1 のビルドや実行に組み込まない。

### 最初に使う入力

リポジトリのルートで実行する。以下は Python 3.12 で確認した。`--prepare` は例ごとにアプリと公開宣言の五ファイルを取り出す。[platform](../design/examples/platform/) 直下には別の題材の `players` もあるため、ディレクトリ全体を指定すると `fresh` の未対応で先に止まる。

```sh
python3.12 -B wheel/design/proposals/effects/check.py --prepare tmp/wheel-effects/inputs
tmp/wheel/wheel check tmp/wheel-effects/inputs/read
tmp/wheel/wheel check tmp/wheel-effects/inputs/second
python3.12 -B wheel/design/check_conformance.py --case allowedRead --case missingPermission --adapter python3.12 -B wheel/wheel0/adapter.py tmp/wheel/wheel
```

`read` の `openFile` は実体番号 0、`second` の `openFile` は 1 を使う。呼び出される `source.load` はどちらも自身の 0 番を使う。番号は関数ごとに付く。手順 6 終了時点でこの判定まで通り、`emit` と `emit --direct` は外部操作を含むため未対応で止まる。

### 実装の順序

1. **公開ヘッダー生成**　`fs.effect.wh` だけから `fs.effect.h` を作り、`viewer.platform.wh` とそれが参照する `fs.effect.wh` から `viewer.platform.h` を作る。アプリの三ファイルを渡さずに、[disk.c](../design/proposals/effects/disk.c) と [viewer.c](../design/proposals/effects/viewer.c) をそれぞれコンパイルできればよい。使っていない `writeFile` の宣言も残す。
2. **実体の引き渡し**　[typed.spec.wh](../wheel1/typed.spec.wh) の `Performs` は呼び出し先と渡す実体の番号列を持つ。手順 6 の [meaning.wh](../wheel1/meaning.wh) は `typed.Performs(target, _)` で番号列を捨て、`afterReceivers` で関数の引数と呼び出しから実体を除いている。この対応を [code.spec.wh](../wheel1/code.spec.wh) の関数と呼び出しに残し、末尾呼び出し、分岐、値の束縛でも保つ。`Program.outside` は必要な許可の報告用で、各呼び出しの順序や回数を復元できない。
3. **アプリの C へのトランスパイル**　[emit.wh](../wheel1/emit.wh) の `arranged` は作用があると一律に未対応を返す。対応した範囲で入口を公開し、`openFile → source.load → Fs!readFile` を実行する。ホストは入口を呼び、実際に読み取るかをアプリが決める。入力の名前や例の構文で処理を決めない。外部操作を消去、重複、共通化しない。未対応の型や呼び出しは明示して止める。
4. **値と寿命**　この例の C 境界では `Wheel_Text` は UTF-8 のバイト列で、[runtime.c](../wheel1/runtime.c) の内部の `wh_char` 列は文字単位。変換は処理系が担う。`__Exit` は正常・異常、値の有無、値を運ぶ C の構造体。末尾式では三つをまとめて返す。外部操作には `Wheel_Allocator` を渡し、入口を抜けても参照する本文や列の各要素は、呼び出し側が破棄するまで保持する。実体の破棄や次の呼び出しで以前の結果を無効にしない。

### 完了の判定

| 入力 | wheel1 でビルドしたアプリで観測すること |
| --- | --- |
| `read` | [viewer.c](../design/proposals/effects/viewer.c) が実体を破棄した後も本文を読める。提供者を差し替えると同じ `NotFound` でも正常と異常を区別できる |
| `second` | [second.c](../design/proposals/effects/second.c) が一度の呼び出しで二実体を渡す。`source.load!(b; path)` で a は 0 回、b は 1 回だけ読み取る。許可を変えず a を指定すると `check` が `permission` で拒否する |
| `write` | [writer.c](../design/proposals/effects/writer.c) が本文の NUL を含めて保存する。ファイル名に NUL を含むと失敗し、先の内容を壊さない |
| `exits` | [probe.c](../design/proposals/effects/probe.c) が `Seq[Text] or none` の四つの出口を区別し、別の結果を繰り返し解放した後も最初の結果を読める |

[wheel/design/proposals/effects/prototype.md の照合手順](../design/proposals/effects/prototype.md#wheel1-の成果物を照合する) に従い、まず `read` 一例を `--compiled` で照合する。最後に四例で最適化の有無による違いがないことを確かめ、実際のヘッダー生成、トランスパイル、照合のコマンドと未対応範囲をここに追記する。Python の試作が通っただけで、この手順を完了にしない。

### 接続の結果

四例とも、wheel1 が作ったヘッダーとアプリで照合を通った。最適化した版と `--direct` の版で結果は同じである。

```sh
make -C wheel
python3 -B wheel/wheel1/check_effects.py tmp/wheel/wheel
```

一例を手でビルドする手順は次のとおり。`read` を残る三つに替えても同じである。

```sh
python3 -B wheel/design/proposals/effects/check.py --prepare tmp/wheel-effects/inputs
in=tmp/wheel-effects/inputs/read out=tmp/wheel-effects/compiled/read
mkdir -p $out/include
tmp/wheel/wheel header fs.effect.wh $in > $out/include/fs.effect.h
tmp/wheel/wheel header viewer.platform.wh $in > $out/include/viewer.platform.h
tmp/wheel/wheel app $in > $out/app.c
clang -std=c23 -O2 -I $out/include -I wheel/wheel1/include -c $out/app.c -o $out/app.o
clang -std=c23 -O2 -I wheel/wheel1/include -c wheel/wheel1/allocator.c -o $out/allocator.o
python3 -B wheel/design/proposals/effects/check.py --compiled tmp/wheel-effects/compiled --case read
```

| コマンドとファイル | 役割 |
| --- | --- |
| `header <ファイル> <フォルダ>` | `.effect.wh` か `.platform.wh` 一枚の C ヘッダー。その宣言と参照先だけを読むので、アプリがなくても作れる |
| `app [--direct] <フォルダ>` | プラットフォームから入口を呼ぶ C。`main` は含まない |
| [include/](../wheel1/include/) と [allocator.c](../wheel1/allocator.c) | 処理系に付属する `wheel.h`、`platform.h` と、その関数の本体 |
| `emit` | これまでどおり、コマンドの引数で関数を呼ぶ C を出す。外部の操作があれば未対応で止まる |

- **実体**　命令列の呼び出しと自己末尾呼び出しに、渡す実体の番号を残した。実体は値ではなく、変数に入らない。
- **外部の操作**　本体のない関数として加えた。中身が分からない呼び出しなので、最適化で除くことも一つにまとめることもない。
- **出口**　`failed`、`defined`、値をまとめて返す。`or none` のない操作が値を渡さなければ、提供者の違反として止まる。
- **寿命**　入口を呼ぶたびに一時のアロケーターを作り、計算と操作の結果をそこに置く。渡す値だけを呼び出し側のアロケーターに写し、一時の分は戻る前に捨てる。複数のスレッドから同時に呼べ、操作の途中で別の入口を呼んでもよい。
- **停止**　契約違反、提供者の違反、C から受け取った不正な UTF-8 では、標準エラーに理由を書いて `abort` する。C の側に戻り値では伝えない。この扱いは仮のもので、設計側の決定を待つ。

| 照合 | 結果 |
| --- | --- |
| 設計側の四例 | 最適化した版と `-O2`、`--direct` と `-O0`、最適化した版とサニタイザの三通りで一致 |
| 無作為な入口 180 個 | 操作の順序、回数、実体、引数、出口が、独立に計算した答えと一致。一回の実行で入口を 6,480 回呼ぶ |
| 手で決めた例 | 操作を置ける位置と置けない位置、ヘッダーで断る型、付属の名前との重なり、実体を入れ替える繰り返し、六つの出口と停止、4 スレッド、入れ子の呼び出しで期待どおり |
| メモリ | 1 MiB の本文を 60 回渡しても、使用量は 200 MB 未満 |
| わざと壊した 15 通り | すべて検査が見つけた |

まだ扱わないもの:

- C との境目を越える型は、`Text`、`Seq[Text]`、それらを一つまで持つ選択型に限る。`ℤ`、`Bool`、レコード、集合、写像などは、C での形を決めてから加える。
- 同じ名前で重ねた入口。
- 作用を伴う `or` と `fail { … }`。枝の中で `let` を使う式と、`?` の前の枝で異常終了し得る呼び出し。
- 本文は入口と操作の前後で文字の列に変換する。そのまま返すだけの本文でも変換するので、一時に本文の 20 倍ほどのメモリを使う。

### 初版後に扱う実用例

取引は `.tx.wh` で扱う。`transactionBounds` と `transaction` はこの段階で加え、全 18 件の適合例を照合する。振込では確定・取り消しとその確認を別途検査する。

| 対象と入力 | 開発時にまず照合すること | リリース前の判定 |
| --- | --- | --- |
| [対戦ゲーム](../design/examples/game/) | 同時命中、更新と発音の同時公開、取得後に更新しても音声が変わらないこと、再戦 | [wheel/design/game.md](../design/game.md#検証範囲) の 15,376 組、取得順 81 通り、記録の再生、描画と音声、再戦 |
| [整数式コンパイラ](../design/examples/compiler/) | [cycle.txt](../design/examples/compiler/cycle.txt) から [cut.txt](../design/examples/compiler/cut.txt) に変え、循環を含む到達集合と発行した命令を比較 | [wheel/design/compiler.md](../design/compiler.md#検証範囲) の全 3,600 組で全件再計算と比較。診断の関連位置と順序も確認 |
| [振込の受付](../design/examples/database/) | [transfer](../design/examples/transfer/) から `fees.spec.wh`、`fees.wh`、`ledger.tx.wh` だけを加える。取り消しの確認後に拒否を記録し、再送で二重に処理しない | [wheel/design/database.md](../design/database.md#検証範囲) の手数料別各 2,520 件、途中失敗、確認待ち、再開、同時受付 |

**合格条件**　既存の比較用入力を生成物で処理し、最適化の有無で仕様上の観測結果が変わらない。別の実行で生成した個体は同じ値と仮定せず、同一性の関係を照合する。モデルを呼んだ結果は比較の基準として記録する。

## 8 実用性能を判定する

手順 5 と 7 の各対象で手書き C の比較実装を用意し、同じ入力で結果と検査責任が一致することを先に確認する。[wheel/wheel0/optimization.md](optimization.md#実用性能の測定手順) に従い、各条件で実行時間とピークメモリを別々に判定する。未測定、差を判定できない条件、再現する劣化が残ればその対象の性能目標は未達となる。
