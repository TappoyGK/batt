# wheel1 の中間表現の定義

**対象はコミット `9ec561b` の wheel1。** [五層の設計案](ir.md#全体構成)と照合できるよう、既存の型と演算を役割別に整理した。型名は実装の綴りを使う。各型のフィールドの順序と型はリンク先の宣言に従う。

| 層 | 入力 | 実装で実際に受け渡すもの |
| --- | --- | --- |
| [IR1 意味層](#ir1-意味層) | SRC のファイルと検査対象 | `meaning.Program`。関数の中身は `code.Block` |
| [IR2 代数層](#ir2-代数層) | 関数の引数に関する事実と命令列 | 式に戻せた部分の `algebra.Term`、集計の `Grouping`、変形の可否 |
| [IR3 計画層](#ir3-計画層) | 元のブロックと IR2 の判断 | 候補を比較して選んだ `code.Block`。選択理由は `plan.Note` |
| [IR4 配置層](#ir4-配置層) | 選んだ手順、呼び出し元と値の使用箇所 | 書き換えた `meaning.Program`。C 出力時には `layout.Layout` も作る |
| [IR5 命令層](#ir5-命令層) | ブロック、配置、出力中の関数に関する情報 | `emit` が具体的な操作を C23 のテキストに書き出す。独立した IR5 の命令型はない |

[実際の呼び出し](../wheel1/host.wh)は次の通り。矢印は成功したときのデータの流れを示す。

```text
                  meaning.program → Sound(p)
emit                       p → plan.improve → Improved(q, notes) → q → emit.program
emit --direct              p                                         → emit.program
explain                    p → plan.improve → Improved(q, notes)     → plan.report
```

`Improved` は `program` と `notes` を持つレコードで、p と q はどちらも `meaning.Program`。IR2〜IR4 の処理は [plan.improve](../wheel1/plan.wh/rewriting.wh) の中で組み合わされている。`--direct` でも型の配置と C への変換は行う。`explain` は記録を層別に並べる。例えば `code` 行は [配置を決めた段階で用意する](../wheel1/plan.wh/layout.wh)。実際の命令を確認するときは、行に記載された印を出力 C で探す。

## IR1 意味層

[meaning.spec.wh](../wheel1/meaning.spec.wh) の `program(files, roots)` は、[型の付いた式](../wheel1/typed.spec.wh)を検査し、`Sound(Program)` または `Unsound(Problem)` を返す。`Program` は型の定義、関数、部分型、導出項目、残した検査と契約、確認した証明、作用・個体生成・外部境界の情報などを持つ。

[code.spec.wh](../wheel1/code.spec.wh) が各関数の表現を定める。最適化後もこの型を使う。

- `Function` は宣言位置、型引数、実体、値引数、戻り型、外部入力の条件 `accepts`、引数から分かる事実 `known`、本体 `body` を持つ。`opens` は取引を開始する本体を示す。`owned` と `outset` の用途は [IR4](#ir4-配置層) で述べる。
- `Block` は順に実行する `Step` の列と、一つの終端 `End`。`Side` は `Step` の列と、その後で使う式 `Value`。結果を置く `Slot` は関数内の番号と型の組。実体は別に仮引数の位置で指す。
- `Value` は値を表す式。計算の前に呼び出しや検査が必要なら、それを `Step` に置き、式から番号で結果を参照する。

| `Value` の語彙 | 表すもの |
| --- | --- |
| `Variable`、`Integer`、`Fraction`、`Truth`、`Quoted` | 番号による参照、整数、有理数、真偽、引用した原文の綴り |
| `Minus`、`Not`、`Operation` | 符号の反転、論理否定、演算子とオペランドの型を持つ二項演算 |
| `Fields`、`FieldAt`、`CaseValue`、`IsCase`、`PayloadAt` | 項目を宣言順に持つ値とその参照、ケースの構築、判別、内容の取り出し |
| `Items`、`IndicesOf`、`IsIndex`、`IndexAt` | 列、添字の範囲、添字が範囲内かの判定、要素の参照 |
| `Group`、`HasItem`、`AsMany`、`SubsetsOf` | 集合または写像の構築、集合への所属、要素数の一致、部分集合全体。`SubsetsOf` は `Loop` の範囲だけで使う |
| `KeysOf`、`ValueAt`、`Replaced` | 写像の定義域、キーでの参照、一部の対応を置き換えた新しい写像 |
| `IsMember`、`IsNew` | 型への所属、関数の開始後に生まれた個体かの判定 |
| `NumberOf`、`CharOf`、`RationalOf`、`Recast` | 文字から番号、番号から文字、整数から有理数への変換と、同じ値を別の内部表現に移す変換 |
| `Closure`、`Given` | 関数の参照先と束縛済みの値、または [IR4](#ir4-配置層) が呼び出し先へ渡し切ると決めた値 |
| `ExitFailed`、`ExitDefined`、`ExitValue`、`ExitWhole` | 失敗の有無、値の有無、存在する値、出口全体。`ExitWhole` は `Pick` で出口を選ぶときに使う |

| `Step` と `End` の語彙 | 意味と使える範囲 |
| --- | --- |
| `Set`、`Pick`、`Leave` | 値を決める。条件に従って片方の `Side` を選ぶ。条件が偽なら指定のブロックで終わる |
| `Call`、`Make`、`Take` | 呼び出しで出口を得る。正常・異常と値の有無を指定して出口を作る。値を受け取り、不在なら指定の処理に進む |
| `Bear`、`Require`、`Keep`、`Here` | 個体を一つ生成する。所属を検査する。契約の節を検査する。番号にソース位置を対応させる。`Bear` の二回を一回にまとめない |
| `Loop` | 範囲と要素の束縛、要素ごとの命令と式、集め方を持つ。`filter`、`Set`、`Seq`、`→`、`↦`、`∑`、`∏`、`⋃`、`⋂`、`∀`、`∃` を区別する |
| `Fold` | 状態と初期値、列、添字、一段のブロックを持つ。完走すれば最後の状態を返す。途中で囲む関数を終えることもできる |
| `Tally`、`Spread`、`Refuse` | 最適化後の同じ型で使う。前二つは [IR3](#ir3-計画層) で選んだ集計と更新、最後は外部入力の拒否 |
| 終端 `Return`、`Again`、`Branch`、`Next` | 指定の出口を返す。自分の実体と引数を入れ替えて再開する。条件で片方のブロックに進む。囲む `Fold` に次の状態を渡す |

`Return` が指す出口は異常でもよい。取引外で呼び出しの出口をそのまま渡す場合と、値を受けて正常な出口を作る場合の違いは、[再帰と反復の二例](ir.md#再帰と反復)に示した。

`known` の要素 `Claim` は `Keyed(m, s)`（写像 m の定義域は s）、`Counted(m)`（m の値はすべて非負）、`Natural(x)`（x は非負）、`Declared(x, t)`（宣言した整数の範囲）を区別する。例えば `power: hits → ℕ` からは `Keyed` と `Counted` の両方が得られる。`ℤ` に変えると後者の根拠がなくなる。

検証中の一経路で分かることは [facts.Facts](../wheel1/facts.spec.wh) が持つ。そのすべてが `known` に渡るわけではない。例えば [関数の組み立て](../wheel1/meaning.wh/declarations.wh) では、`returns` に[実行時の型の形](../wheel1/shape.wh)を入れる。`ℕ` と `ℤ` はどちらも `ℤ` になり、戻り値の非負性を表す専用の `Claim` はこの版にはない。[非負性を別に渡した実験](ir.md#非負性を手順選択に使う)では、この区別が計画の選択に影響した。

## IR2 代数層

[algebra.spec.wh](../wheel1/algebra.spec.wh) と [algebra.wh](../wheel1/algebra.wh) に従う。`baseOf` が宣言と `Claim` から定義域と非負性を集め、`following` が命令を読んで `Env` に番号と式の対応を加える。式にできない命令は対応を増やさず、元のブロックに残る。

| `Term` の形 | 意味 |
| --- | --- |
| `Leaf(value)` | 引数、定数、式の外で決まる値 |
| `Item(id)` | 集計の要素。変数の番号と区別し、束縛の対応を取って式を比較する |
| `Made(value, parts)` | 演算と子の式。元の `code.Value` の子を `Truth(false)` に置き換え、実際の子を `parts` に持つ |
| `Choose(ty, cond, yes, no)` | 型、条件、二つの選択肢。下限 0 の減算と判定できれば内部演算 `∸` で表せる |
| `Each(g)` | `Gathering` が集め方、範囲と結果の型、要素の束縛、範囲の式、選別条件、集める式を持つ |

`grouped` は更新対象の像と総和を照合する。同じ範囲を読み、キーと対象の等式を除いた条件が一致し、一行の量が対象変数に依存しなければ `Agreed(Grouping)`。範囲、束縛、選別条件、キー、一行の量、元の総和が得られる。不成立なら `Refused(理由)`。

`acting` は同じキーの旧値を更新する式を調べる。`+`、`−`、各項が非負のときの `∸` を一行ずつ適用できれば `Acts(演算)`、それ以外は `Stays(理由)`。この判定と集計表を作れるかの判定は独立する。

**反復の区別**　この版には SRC の `fold`、[構文木の `tree.Fold`](../wheel1/tree.spec.wh)、[型付きの `typed.FoldOf`](../wheel1/typed.spec.wh)、命令の `code.Fold` がある。`algebra.Term` には [設計案の `Fold`](ir.md#順序を持つ反復-fold) がない。計画を立てる際には `code.Fold` の一段の中にある集計も調べる。

## IR3 計画層

[plan.wh/rewriting.wh](../wheel1/plan.wh/rewriting.wh) の `chosen` は、像を対象にする写像の構築で `grouped` が成功すると、次の候補を比較する。失敗したら元の探索を保つ。

| `Candidate.name` | 成立条件と採用後の表現 |
| --- | --- |
| `search for each target` | 元のブロック。対象ごとに行を調べる |
| `sums by key` | 対象が分かる位置で総和を読み替えられる。`Tally(slot, rows)` でキー別の和を作り、その表のキーについて `Loop` を実行する |
| `update by row` | `acting` が成立し、作る対応を写像の置換以外で必要としない。`Spread(slot, map, false, op, rows)` で一行ずつ反映する。上書きの可否は後で決める |

[Rows](../wheel1/code.spec.wh) は範囲の型と値、要素、条件を計算する命令列 `steps` と条件 `test`、真のときだけ行う `inner` とキー・量の式を持つ。[rowsOf](../wheel1/plan.wh/lowering.wh) が IR2 の束縛を新しい変数に置き換える。

候補は `refused` に理由があれば除く。`products`（対象と行の全組を調べるか）、`scans`（行の走査数）、`tables`（途中の集合と表の数）、`copies`（元の写像の複製数の上限）の順に比較し、最初に差がついた項目の小さい方を選ぶ。同点なら先の候補を残す。現行のこの比較では、IR4 で上書き可能と分かった後に費用を再計算して選び直すことはない。

## IR4 配置層

| 語彙 | 誰が何を決めるか |
| --- | --- |
| `Spread` の第3引数 | [plan.wh/layout.wh](../wheel1/plan.wh/layout.wh) の `obstacle` が元の変数と別名をたどる。同じ段や後続で必要、呼び出し元などが保持し得る、由来が分からない場合は `false` で複製。最後の使用で専有できれば `true` で上書き |
| `Owned(params, body)`、`Given(value)` | 領域を引き継げる引数の位置と別の本体を記録し、渡し切れる呼び出しだけ実引数に印を付ける。通常の本体も残す |
| `outset`、`Refuse` | [outset.joined](../wheel1/outset.spec.wh) が外部入力の検査と更新を同じ走査でできる場合に作る入口用の本体と、不適合な入力を断る命令。走査の統合は IR3、上書きの可否は IR4 の判断 |
| `int64` | [narrow.fitted](../wheel1/narrow.spec.wh) が整数の両辺と結果の範囲から、64 ビットに収まると判定した演算に付ける。範囲を示せない演算には付けない |
| `Layout`、`Kind`、`Form` | [layout.arrange](../wheel1/layout.spec.wh) が C 出力に必要な型と表現を集める。`Kind` は元の型、C の名前に使うキー、形、宣言の要否を持つ。形は `Plain`、`Items`、`Elements`、`Pairs`、`Members`、`Variants`、`Function`、`Missing`。配置結果は `Ready(Layout)` または `Impossible(関数, 型)` |

`plan.improve` は `Spread` がある場合に上書きの解析と入口の統合を行い、最後に `narrow.fitted` を呼ぶ。`layout.arrange` はその後の [emit の中](../wheel1/emit.wh/program.wh) で呼ばれる。

## IR5 命令層

[emit.spec.wh](../wheel1/emit.spec.wh) の結果は `Written(Text)` または `Unwritten(Problem)`。成功時のテキストは共通のランタイムに続ける C23 の本体である。[Context](../wheel1/emit.wh/program.wh) に配置、呼び先、引数、使用可能な格納場所、後で必要な値、囲む反復の状態などを持ち、[steps.wh](../wheel1/emit.wh/steps.wh) と [values.wh](../wheel1/emit.wh/values.wh) が書き出す。

| 入力 | 具体的な動作 |
| --- | --- |
| `Branch`、`Return`、`Again` | 条件分岐、出口の返却、実引数をすべて計算してから仮引数を更新して再開 |
| `Fold`、`Next` | 列の長さまで添字を進める。更新する状態を一時変数にすべて求め、同時に置き換える。完走時に状態を結果へ渡す |
| `Require`、`Keep` | 残った条件を検査し、違反を元の位置に結び付ける。有値のときだけ調べる条件は不在時に評価しない |
| `Tally`、`Spread` | キー別の表を構築するか、複製先または引き継いだ写像の該当位置を読み書きする。`∸` では減算前に比較する |
| `Here` | 実行する命令を出さない。計画の印と元の位置の対応に使う |

この版で `explain` の `code` 行から分かるのは選んだ処理の要約である。独立に検査できるベクトル命令やメモリ依存の一覧は含まない。

## 同じ命中処理を五層で追う

[impact.wh](fixtures/impact/scene.wh/impact.wh) と [二つの呼び出し元](fixtures/impact/scene.wh/frames.wh) を使う。次の番号はこの版の観察値で、別のビルドに要求する番号ではない。

| 見る場所 | `power: hits → ℕ` | 宣言を一貫して `power: hits → ℤ` に変更 |
| --- | --- | --- |
| IR1 の `impact.known` | `Keyed` 3 件、`Counted` 2 件 | `Keyed` 3 件、`Counted` 1 件。HP の非負性は残る |
| IR2 | 更新対象と総和が同じ弾を読む。各項が非負なので `∸` を一発ごとに使える | 同じキーで集計できる。各項の非負性は不明 |
| IR3 | `Spread` | `Tally` と `Loop` |
| IR4 | `impact` の通常本体は複製し、引数 0 を引き継ぐ本体は上書きする。`replay` は更新前も返す | この更新について `Spread` の上書き版を作らない |
| IR5 | 直接更新。出力 C には `// plan f3.v37` と `// plan f3own.v37` がある | キー別の合計を求めてから HP に反映する |

実装の調査では一時コピーに観察用の関数を足し、`host.program` の本体、`algebra.following` で復元した式、`plan.improve` 後の本体、`layout.arrange` の結果を取り出した。例えば元の命中処理では、番号 22 の写像を作る `Loop` が IR2 では `Each` になり、最適化後の本体では番号 37 の `Spread` に置き換わる。観察用の関数は wheel1 のコマンドには含めていない。

通常のビルドで選択理由を見るには、リポジトリのルートで `tmp/wheel/wheel explain wheel/design/fixtures/impact` を実行する。[check_optimize.py](../wheel1/check_optimize.py) の `impact_calls` は元の例、改名した例、負数を許す例で手順の選択と実行結果を調べる。
