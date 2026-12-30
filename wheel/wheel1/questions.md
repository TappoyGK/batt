# 設計側に確認してほしいこと

仕様か設計側の例だけでは決められなかったことを並べる。決まったものは仕様に入れてから質問を消す。

## 回答待ち

現在、設計側の回答待ちはない。質問 10 の処理系との違いは[照合結果](#wheel1-との照合)に残す。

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

この写しは [compiler.spec.wh の84行目](../design/examples/compiler/compiler.spec.wh#L84)の `r.bound[u]` で `unproven` になる。戻り型から `p ∈ result ⇒ p ∈ dom(r.decls)`。その p の本文の参照 u は、p を証拠として `r.uses` の和集合に入る。`pre` の `r.uses = dom(r.bound)` でキーの存在が分かる。この判定には `grow` の最小性を使わない。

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
```

- 2・9　`syntax` の公開証明3件を受理し、実行時検査は0件。全称の肯定13件、否定11件も一致する。
- 6　3 件とも一致する。
- 8　14 件とも一致する。
- 10　単独の照合は8件中5件が一致。`arbitrary`、`witness`、`grow` の3件は受理すべきところで `unproven` になる。整数式コンパイラ全体では [compiler.wh](../design/examples/compiler/compiler.wh) の `grow` の第3の事後条件で止まる。`reachable` を切り離した場合の結果は上記のとおり。
- 11　元の前提と、前提を弱めた対照例の両方が一致する。
- 12　長い照合に wheel1 自身を含め、3,137件中モデルの停止による除外は0件。後の段階で扱う8件、複数の誤りのうち先に報告する理由が異なる20件がある。
- 13　仕様05の `ok` と関数版 `total` は受理する。計算項目版 `total` は `cycle`、`ok` の左辺を整数にすると `type` で拒否する。
