# 設計側に確認してほしいこと

仕様か設計側の例だけでは決められなかったことを並べる。決まったものは仕様に入れてから質問を消す。

## 回答待ち

15〜17 は、処理系の側で決めて実装した。仕様に書かれていないので、これでよいかを決めてほしい。18 と 19 は、仕様のとおりにすると書けない証明と、仕様と実装の食い違いである。

- **15　停止の大きさと選び直し**　停止を示すときの大きさに、列の中の木の高さを加えた。一度選んだ組で必ず減る呼び出しを除き、残った呼び出しだけで組を選び直す。どちらも [13 章の候補の表](../design/13-proofs.md#処理系が試す候補)にない。
- **16　`∑` と `∏` の範囲を分ける規則**　重ならない和集合、一つの要素を足した集合、条件で二つに分けた範囲について、合計や積を分けた式と等しいとする。どの形までを、どの処理系でも示せなければならない範囲とするか。
- **17　関数の引数を持つ `search`**　反例は、呼ばれた引数についての答えだけで表す。条件付きの答えを持つ関数では、ほかの引数にも条件を満たす答えがあることを仮定し、`assumed fn0 answers all arguments` の行で示す。この仮定の付いた反例を、違反の報告としてよいか。
- **18　証明で使える積と存在の規則**　[13 章](../design/13-proofs.md#一次式と分岐の判定)は積の展開を判定に含めないので、`proof` で `sum(n) × 2 = n × (n + 1)` を帰納法で示せない。途中式を書いても、`n × (n + 1) = n × n + n` 自体を導く規則がない。`∃k. n = k + k` から `∃k. n + 2 = k + k` を示すときも、証人 `k + 1` を書く構文がない。積の展開を規則に加えるか、証人を示す手順を加えるか。通常の契約では、両方とも検査を省くのに使っている。
- **19　証明が使っている、規則にない根拠**　13 章は、規則の外の根拠で受理を変えないと定めている。`proof` は 15、16 のほか、次の根拠でも受理する。規則に加えるか、受理をやめるかを決めてほしい。
  - 列を先頭から読む反復を `xs ++ [x]` に使った結果を、`xs` に使った結果からもう一段進めた値とすること。
  - 長さの決まった列の反復を、8 段まで順に計算すること。
- **20　集合の要素についての前提の反例**　`u: Set[ℤ]` を受け取る公開関数が、`pre ∀x ∈ u. x > 0` の関数を条件なしで呼ぶと、wheel1 は `u = {0}` を示して拒否するようになった。[13 章の表](../design/13-proofs.md#5どの処理系でも同じ判定を得るために)の「到達できる違反を確認」に当たると読んだ。設計側の [check_least.py](../design/proposals/check_least.py) は、`(∀s ⊆ u. s ⊆ u) ∧ (∀x ∈ u. x > 0)` を実行時検査つきで受理すると期待しており、この一件だけ失敗する。期待を拒否に直すか、この反例を受理の判定に使わないか。

## 回答の参照先

| 番号 | 決定と根拠 |
| --- | --- |
| 1 | [再帰の停止](../design/13-proofs.md#自然数を減らす場合と添字を進める場合)では、通常関数の引数と局所関数が捕捉した値のレコードに格納された列も調べる。 |
| 2 | [`scan` の契約](../design/examples/compiler/syntax.wh)に、`Illegal` の行が入力と同じで列が 1 から行の長さまでに入ることを追加した。 |
| 3 | [診断の分類](../design/coverage.md#診断から引く判定根拠)に、全域写像、契約内の正常終了と値の存在、局所関数の計4件を追加した。 |
| 6 | [単調性](../design/09-fixed-points.md#式ごとに必要な包含の向き)は和集合と存在量化の両方の例を受理する。有限の `∃` は範囲と条件に同じ方向、`∀` は範囲だけ逆方向を求める。 |
| 7 | [局所関数](../design/spec/03-declarations.md#局所関数)は関数の実装中に宣言できる。契約・証明内の宣言は拒否する。局所関数自身には契約を書ける。 |
| 8 | 公開証明には引き続き [`impl proof` を一つ置く](../design/14-modules.md#契約と証明)。手順不要なら [`{ auto }`](../design/spec/03-declarations.md#6証明の手順) と書く。実装の欠落は `implementation`、書きかけの `{}` は `syntax` で拒否する。 |
| 9 | [字句と参照の位置](../design/compiler.md#提供側で使う帰納の根拠)を [syntax.wh](../design/examples/compiler/syntax.wh) の非公開契約に追加した。公開宣言に変更はない。[全称の具体化、列の連結と和集合の分割](../design/13-proofs.md#全称の具体化と範囲の分割)の三つを正式に使う。 |
| 10 | [到達集合の最小性](../design/compiler.md#到達集合の最小性)には[存在と添字付き和集合の証拠](../design/13-proofs.md#存在と添字付き和集合の証拠)を使う。[grow](../design/examples/compiler/compiler.wh) に開始集合を含むこと、辺について閉じること、最小性の三節を追加した。別の非公開証明は不要。 |
| 11 | [check_least.py](../design/proposals/check_least.py) の `client.rounds` は検査0件を要求する。到着点が辺の先にあるという前提を外した対照例では、引数の検査が1件残る。 |
| 12 | 入力を除外せず [names.py](../design/names.py) を修正した。[`Full[Candidate]` の型引数](../design/spec/04-names.md#候補を区別するもの)を代入し、候補の選択に `Seq[Candidate]` を使う。公開宣言との照合では `Full` を保つ。 |
| 13 | [計算項目の依存](../design/spec/05-types.md#計算項目の依存)は現状の判定を採用する。`ok` は `∧` の結果から `Bool` と決まる。`total` は整数と有理数のどちらを仮定しても式が成立するため `cycle` で拒否し、戻り型を宣言した通常関数で書く。 |
| 14 | [列の内包表記](../design/spec/06-operations.md#内包表記)の長さ、要素、長さと添字集合の等しさの相互導出を採用する。絞り込み後の位置が増えれば元の位置も必ず増えることを、[契約と証明の両方](../design/spec/08-contracts.md#5静的に要求する範囲)で使う。 |

### 8　自動証明の実装

[`sets.spec.wh`](sets.spec.wh) の公開宣言はそのままで、[`sets.wh`](sets.wh) の実装は次のように書ける。

```wheel
impl proof leastStops[T](u: Set[T], rule: fn(Set[u]): Set[u]) {
    auto
}
```

[`auto` を予約語に加え](../design/spec/01-lexical.md#3名前と予約語)、証明の本体の先頭で読んだら次に `}` を要求する。非公開証明でも同じ。途中の手順や枝では認めない。構文解析で `tree.Steps([])` を一つ作ると、既存の [`proofFrom`](meaning.wh/proofs.wh) が直ちに[全結論を検査する](../design/spec/08-contracts.md#3証明を提供する)。本体自体を欠落させると、証明の検査対象から外れてしまう。

### 10　任意の部分集合と存在の証拠

[check_compiler.py](../design/check_compiler.py) の `compare_growth` に単独で検査できる入力を置いた。処理系が使う規則は[仕様08 第5節](../design/spec/08-contracts.md#5静的に要求する範囲)に従う。

- `fixed` と `arbitrary` は同じ一段の包含を調べる。後者では `∀s ⊆ dom(edges)` を開き、任意の s と含意の前件をその枝の前提に加える。前者と同じ根拠で示せる。空の上界にも部分集合は一つある。
- `witness` は `∃x ∈ a. f[x] = q` からその枝でだけ使える x を置く。`∀x ∈ a. f[x] ∈ b` にその x を当てはめると `q ∈ b` が分かる。別の r については言えない。
- `grow` は宣言位置の型を ℕ に置き換えた実例。再帰先で `next ⊆ s` を示し、帰納法の仮定を同じ s に具体化する。全部分集合を列挙する実行時検査は残せない。実例全体では次に `reachable` で辺と参照を両方向に対応付ける。

**`reachable` だけを調べる手順**　[整数式コンパイラ](../design/examples/compiler/)の `syntax.spec.wh`、`syntax.wh`、`compiler.spec.wh`、`compiler.wh` を一時ディレクトリに写す。`compiler.wh` から `grow` を取り除き、`use helper` を追加して呼び出しを `helper.grow(edges, r.sites["main"])` に変える。`helper.spec.wh` に `use syntax` と元の `grow` の宣言・契約だけを置く。`tmp/wheel/wheel check --root syntax.wh --root compiler.wh` の末尾にそのディレクトリを指定する。これで `grow` の契約を前提に、利用側を独立に調べられる。

この写しも受理する。示すときの根拠は次のとおり。戻り型から `p ∈ result ⇒ p ∈ dom(r.decls)`。その p の本文の参照 u は、p を証拠として `r.uses` の和集合に入る。`pre` の `r.uses = dom(r.bound)` でキーの存在が分かる。この判定には `grow` の最小性を使わない。

### 14　絞り込みで元の順序を保つことの証明

[第13章の `nonzero`](../design/13-proofs.md#列の内包表記から得る長さと位置) は、昇順の列から 0 を除いても昇順であることを保証する。二つの結果がそれぞれ条件を満たすどれかの位置から来たと分かるだけでは、その二位置に入力の昇順の前提を適用できない。

[`itemMade`](meaning.wh/numbers.wh) で絞り込み後の位置 k を読むときに置く元の位置を j(k) とする。元の長さ n、結果の長さ m について、次の条件を現在の枝で使う。

- `0 ≤ j(k) − k ∧ j(k) − k ≤ n − m`。差は k より前までに除いた個数。
- 同じ絞り込みについて `k ≤ l ⇒ j(k) − k ≤ j(l) − l`。従って `k < l` なら `j(k) < j(l)`。この二位置で元の列の全称を具体化する。

元の位置は、絞り込みを作った式と入力・捕捉値、結果の添字に対応させる。添字が後から等しいと分かっても同じ元の位置を使う。結果の列や要素の値が等しいだけで別の絞り込みの位置をまとめない。扱うのは証明中に読んだ位置の組だけで、入力列の全組を走査する必要はない。

## wheel1 との照合

リポジトリのルートで次を実行する。

```sh
tmp/wheel/wheel check --root syntax.wh wheel/design/examples/compiler
python3 -B wheel/design/check_monotonicity.py --compiler tmp/wheel/wheel
python3 -B wheel/design/check_public_proofs.py --compiler tmp/wheel/wheel
python3 -B wheel/wheel1/check_universals.py tmp/wheel/wheel
python3 -B wheel/design/check_compiler.py --compiler tmp/wheel/wheel
tmp/wheel/wheel check wheel/design/examples/compiler
python3 -B wheel/design/proposals/check_least.py --wheel tmp/wheel/wheel
python3 -B wheel/wheel1/check_pairing.py tmp/wheel/wheel
python3 -B wheel/wheel1/check_rows.py tmp/wheel/wheel
python3 -B wheel/design/check_collections.py --compiler tmp/wheel/wheel
```

- 2・9　`syntax` の公開証明3件を受理し、実行時検査は0件。全称の肯定13件、否定11件も一致する。
- 6　3 件とも一致する。
- 8　14 件とも一致する。
- 10　単独の照合は 8 件とも一致する。整数式コンパイラ全体も受理する。検査は約 33 秒。C にして動かした答えも、15 件のソースで [model.py](../design/examples/compiler/model.py) と一致する（[check_example.py](check_example.py)）。`reachable` の 2 番目の `post` など、契約の一部には実行時検査が残る。
- 11　元の前提と、前提を弱めた対照例の両方が一致する。
- 12　長い照合に wheel1 自身を含め、3,137件中モデルの停止による除外は0件。後の段階で扱う8件、複数の誤りのうち先に報告する理由が異なる20件がある。
- 13　仕様05の `ok` と関数版 `total` は受理する。計算項目版 `total` は `cycle`、`ok` の左辺を整数にすると `type` で拒否する。
- 14　[check_rows.py](check_rows.py) の固定例34件と無作為な命題3,000件では差なし。[check_collections.py](../design/check_collections.py) の処理系との照合は 14 件とも一致する。
