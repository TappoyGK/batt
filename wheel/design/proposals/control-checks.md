# 順次処理の帰納法と、公開契約からの到達可能性の導出

採否とその理由は [least と fold の設計上の結論](least-and-fold.md) にまとめた。

[反復・最小不動点・局所関数の提案](declarative-control.md)のうち、`fold` と通常関数版の `least` を検討するための実験。言語仕様への追加はしていない。下の wheel のコードを照合スクリプトが直接読む。

**判断案**　`fold` は先頭から処理した個数による帰納法を使い、次の状態を返す各枝で、合流前に保存すべき条件を調べる。`least` は通常関数として残すことを提案する。第2・3節の例では、検査済みの公開契約を前提にすれば、呼び出し先の本体を見ずに二種類の探索方法を選べた。[第4節](#4現行処理系と設計モデルの差)に元の処理系の診断、[第5節](#5通常関数の呼び出し側でどこまで示せたか)に一時コピーでの利用側の検査、[第6節](#6提供側の停止と最小性を検査する)に提供側を含めて検査・実行したコードを記す。

## 1　行分割で何を示すか

[wheel1 の行分割](../../wheel1/host.wh)からバイト列の復号を除いた。行を区切るのは LF だけ。空の入力は空列、連続する改行は空行を作り、最後が改行なら余分な空行を足さない。次は提案中の構文を使った例。

```wheel
fn lines(src: Text): Seq[Text] {
    let (last: Text, done: Seq[Text]) ≔
        fold (line: Text ≔ "", out: Seq[Text] ≔ []) (i ∈ indices(src)) {
            if src[i] = "\n"[0] then ("", out ++ [line])
            else (line ++ [src[i]], out)
        }
    if last = "" then done else done ++ [last]
}
```

### 途中と最後に使う条件

処理済みの文字数を k、入力の文字数を n と置く。k の範囲は 0 以上 n 以下。最後の状態を表す k = n は添字に使えない。次の文字を読む枝でだけ k < n を加え、その枝の `i` に k を束縛する。

以下は検査器が使う数学上の記法。`P(k)` は入力の先頭 k 文字、`R(out)` は完成した行それぞれの直後に LF を足して連結した文字列とする。次の三条件を合わせて `I(k, line, out)` とする。

1. `R(out) ++ line = P(k)`。文字の内容と順序が保存される。
2. `out` の各行と `line` の中には LF がない。
3. `out` の行数は `P(k)` の LF の個数に等しい。1 と 2 からも従うが、行数だけを証明する場合と比較するため独立に調べる。

| 調べる場所 | 根拠 |
| --- | --- |
| 開始 | `R([]) ++ ""` は空で、行数も LF の個数も 0 |
| 次が LF | `R(out ++ [line]) = R(out) ++ line ++ [LF]`。新しい行には古い `line` が入り、両方の個数が 1 増える |
| 次が LF 以外の文字 c | `R(out) ++ (line ++ [c]) = (R(out) ++ line) ++ [c]`。両方の個数が変わらない |
| 完走 | `I(n, last, done)` により入力を復元できる。末尾が LF の場合と空入力では `last` は空。それ以外は最後の行を一つ加える |

[check_fold.py](check_fold.py) はこの例の式を解析し、任意の完成済みの行の列、空または任意の改行なしの文字列、改行かそれ以外の一文字を記号で置く。連結の括弧を外して左右の並びを比較する。列の長さを有限の上限で切らずに各段を調べられる。扱う条件分岐と連結は上記の形に限定し、証明に使う条件自体は実験者が与えた。

この区別は実装の誤りに効く。`out ++ [line]` を `out ++ [""]` に変えると行数は正しい。入力 `"a\n"` に対して `[""]` が返り、条件 1 が壊れる。`[line] ++ out` なら `"a\n\n"` で空行と最初の行が入れ替わる。複数の状態は同じ更新前の値を参照する必要がある。

### 途中で抜ける場合

一回の本体から次の状態を受け取った経路だけで `I(k + 1, 次の状態)` を示す。`ret`、`fail`、`?` で囲む関数や取引へ抜けた経路では、その出口の契約を調べる。完走時の条件をそこに仮定してはいけない。走査回数に上限があっても、本体の停止や契約違反がないことには個別の根拠が要る。

出口だけを分けた別の実験では、[既存の式評価器](../evaluation.py)に `let n: ℕ ≔ read(i)?` 相当の木を渡した。n が 1 なら `ret 1`、2 なら `fail 2`、それ以外は継続し、完走後に 3 を返す。取引の内外で読んだ位置の列、出口、確定した更新を照合した。[受け取りの順序](../spec/07-evaluation.md#4出口を受け取る順序)に従い、例えば `read` の `fail 0` は取引内で即座に取り消しに進む。取引外では 0 が名前に束縛され次へ進む。

**証明を補う方法**　状態の型注釈だけでは、処理済みの長さと複数の状態にまたがる関係を表せない。[通常の proof による帰納](fold-proof.md)では行分割について I を書き、どの結論がどの仮定に依存するかを検査した。入力全体を参照する反復や途中の出口がある場合には同じ展開を一般化できない。

[wheel1 の一時版での実験](fold-proof.md#5wheel1-に二つの等式を使わせる実験)では、同じ初期値と更新式を先頭から進む末尾再帰と、末尾の一段を開く再帰にそれぞれ変換した。後者で場合分けを明記すると、行分割の九つの事後条件を検査できた。二つの再帰の実行結果も125入力で照合した。

[途中で `ret` や `fail` を返す実験](fold-exits.md)では、最初の非ゼロの位置で止まる例を調べた。反復の続行だけを末尾再帰にし、完走後の式は完走した枝に置く。補助関数の契約を与えると、停止と、最初の位置と、正負による出口の違いを静的に検査できた。`?` で不在を渡す場合を含め、出口と読んだ位置を実行でも照合した。

[反復の途中で保つ条件の推論](fold-inference.md)では、この補助関数に手で書いた条件を外した。初期値と続行枝の増分から整数の関係を求め、さらに公開された事後条件を処理済みの部分に当てはめると、最初の非ゼロを探す例と先頭のゼロを数える例を静的に検査できた。

[複数状態の同時更新](fold-states.md)では、状態を並べる形と一つの組を分解する形を同じ反復として検査した。片方しか返さない例では、公開契約から消えた二つの状態の関係を、更新式の合計から復元できた。

[外部操作の順序と途中終了](fold-effects.md)では、全件を読むときに `trace` で数えられる呼び出しと、その内側の外部操作を区別した。途中で返すときは、同じ出口と値を返しても一件余分に読む実装が公開宣言の検査を通る。応答ごとに次の位置へ進むかも検査すると、その違いを検出できた。

[区切りの次を読まないことを公開する案](fold-trace.md)では、`trace` に外部操作一件または `fold` を書き、応答によってどこで止まるかを指定した。利用側はその契約と実引数だけで、次に呼ぶ操作と出口を予測できた。提供側は分岐の順序が異なる実装でも照合できた。

[同じ文書の第4節](fold-trace.md#4途中で返す条件だけを列挙できるか)で、途中の出口を列挙する記法と、公開した `trace fold` から応答ごとの動作を表示する方法を比較した。後者なら読み飛ばしや既定の動作も表示できる。

[取引内の途中終了](fold-tx.md)で、完走時にだけ実行する処理をどこに置くかを調べた。固定版 `d6f6287` は値のある失敗を見落とし、取引を確定してしまう場合がある。[最小の再現例](fold-tx.md#1wheel1-で再現した失敗の見落とし)では `fold` も再帰も使わない。[第5節の検査](fold-tx.md#5再現方法と修正後の合格条件)はこの不一致を失敗として報告する。

## 2　到達集合を通常関数の契約から導く

[第9章の公開宣言](../09-fixed-points.md#最小性をヘッダーに書く)を `sets.spec.wh` として使う。計算する前に値の存在を自動で使う実験では、`leastStops` の第2の結論の左右だけを交換する。理由は[仕様08の自動適用の条件](../spec/08-contracts.md#呼び出しに直接対応する公開証明)で、左辺に対象の呼び出しを要求しているため。

```text
post least(u, rule)↓
post least(u, rule) = rule(least(u, rule))
```

節点を自然数で表す。各節点から出る辺の行き先を写像 `edges` にまとめ、出発点を `roots` で渡す。出発点から辺を0回以上たどって着く地点を返す。

### reach.spec.wh

```wheel
fn closure(edges: ℕ ⇀ Set[ℕ], roots: Set[dom(edges)]): Set[dom(edges)]
    pre ∀x ∈ dom(edges). edges[x] ⊆ dom(edges)
    post result = roots ∪ ⋃(x ∈ result) edges[x]
    post ∀c ⊆ dom(edges). roots ∪ ⋃(x ∈ c) edges[x] ⊆ c ⇒ result ⊆ c

proof closureValue(edges: ℕ ⇀ Set[ℕ], roots: Set[dom(edges)])
    pre ∀x ∈ dom(edges). edges[x] ⊆ dom(edges)
    post closure(edges, roots)↓
    post closure(edges, roots) = roots ∪ ⋃(x ∈ closure(edges, roots)) edges[x]
```

### reach.wh

```wheel
use sets
impl fn closure(edges: ℕ ⇀ Set[ℕ], roots: Set[dom(edges)]): Set[dom(edges)] {
    sets.least(dom(edges), s ↦ roots ∪ ⋃(x ∈ s) edges[x])
}

impl proof closureValue(edges: ℕ ⇀ Set[ℕ], roots: Set[dom(edges)]) {
    assert true
}
```

### どこまでが公開契約から言えるか

1. `reach.wh` の検査では、`sets` の公開証明が検査済みであると仮定する。`F(s) = roots ∪ ⋃(x ∈ s) edges[x]` と置く。任意の `s ⊆ dom(edges)` で添字は有効。出発点の型と `closure` の前提から結果も同じ上界内に入り、有限の和集合は値を渡す。`s ⊆ t` なら s の各行は t でも足されるので `F(s) ⊆ F(t)`。これで `least` と `leastStops` の前提を満たす。
2. 公開された不動点の等式と最小性に F を代入すると `closure` の二つの `post` になる。`leastStops` の停止と値の等式から `closureValue` の結論も得られる。`assert true` は証明の手順を追加しない場合の記述であり、結論を仮定する指示ではない。
3. F の形は[第9章の一要素ずつ進める規則](../09-fixed-points.md#どんな規則を一要素ずつ処理できるか)に一致する。入口から始めて、発見した節点の行だけを各一度開ける。写像の上界を調べる呼び出し前の検査は別に必要。到達しない地点から範囲外への辺が出ていても、その違反を消せない。

[check_reach.py](check_reach.py) は名前解決後の型、前提、結論、呼び出しの木に対してこの導出が適用できる形を照合し、[探索の既存モデル](../check_frontier.py)を選ぶ。対象は上の式と宣言の形に限る。関数名や仮引数名を変えても同じ判定になる。一般の補題探索、任意の単調性の判定、`sets` 提供側の実装の証明は行わない。`↓` 単独は違反による停止も許すため、呼び出しの消去に使わない。

## 3　同じグラフで呼び出しごとに循環を判定する

[wheel1 の再帰判定](../../wheel1/descent.wh)から「戻って来られる辺を選ぶ」という条件を取り出した。グラフを作る過程は対象外とし、`edges` と調べたい呼び出しの列を引数にした。複数箇所から同じ相手を呼べるので `site` と列の順序を保持する。

### client.spec.wh

```wheel
record Call {
    from: ℕ
    to: ℕ
    site: ℕ
}

fn rounds(edges: ℕ ⇀ Set[ℕ], calls: Seq[Call]): Seq[Call]
    pre ∀x ∈ dom(edges). edges[x] ⊆ dom(edges)
    pre ∀i ∈ indices(calls). calls[i].from ∈ dom(edges) ∧ calls[i].to ∈ edges[calls[i].from]
```

### client.wh

```wheel
use reach
impl fn rounds(edges: ℕ ⇀ Set[ℕ], calls: Seq[Call]): Seq[Call] {
    [calls[i] | i ∈ indices(calls) ∧ calls[i].from ∈ reach.closure(edges, {calls[i].to})]
}
```

`client.wh` の検査で依存先から読むのは検査済みと仮定した `reach.spec.wh` だけ。`closure` の第1の条件から入口を含み、辺をたどって着く地点を帰納的にすべて含む。実際に到達できる集合も入口を含み辺で閉じるので、第2の条件から余計な地点を含まない。`closureValue` によって、計算を省くと違反や無限計算を隠す可能性も除ける。

各呼び出し A → B では、前提が A から B への辺を保証する。従って B から A へ戻れる条件は、A と B が互いに到達できる同じ組に入る条件と一致する。強連結成分分解を一度行い、元の列を元の順で絞り込める。結果の列を辺の集合から作り直すと、重複する呼び出しや `site` を失う。

**反例**　辺が 1 → 0 だけのグラフで、0 → 1 という組を問い合わせる。1 から 0 へ戻れるが、同じ強連結成分には入らない。両端が定義域にあるという前提まで弱めると、この変換を使えない。

## 4　現行処理系と設計モデルの差

[probe_control.py](probe_control.py) は一時ディレクトリに試験用のソースを置き、既存の構文で書ける命題を実際の `wheel check` に渡す。手元の実行ファイルでの観察を記す（再検査時の `cksum tmp/wheel/wheel` は `2885358754 2895864`）。未証明という診断だけから、命題が偽であるとは言えない。

| 実際に渡したもの | 結果 |
| --- | --- |
| 改行なら完成行を一つ追加、それ以外なら維持。次の列を `if` で選んでから長さを数える | 未証明 |
| 同じ行数の命題を改行時とそれ以外の二つの含意に分ける | 受理。改行なのに追加しない変更は未証明。空の行を追加する変更は行数を満たすため受理 |
| 文字列連結の結合則、先頭 k 文字の改行数を k + 1 文字へ進める総和の等式 | いずれも未証明 |
| 自動適用の最小例。恒等関数 `id` と通常関数 `f` の提供者も含めて検査 | `post f(x)↓` と `post id(f(x)) = f(x)` の組は利用側で未証明。後者を `post f(x) = id(f(x))` にすると受理 |
| `--root reach.wh` で第2節の実装を検査 | 公開証明の左右どちらの向きでも `sets.spec.wh` 7行33列、単調性の前提の `rule(s)` で所属が未証明 |
| `s ⊆ u` で束縛した集合を `s: Set[u]` を受ける公開恒等関数に渡し、その関数の単調性を示す | 値を渡す証明も提供すると受理 |
| 関数を引数で受け取り、その呼び出しの停止を前提に置く | 下の最小例で未証明。`pre ∀s ⊆ u. rule(s)↓` にしても同じ。`pre ∀s ⊆ u. s ⊆ u` は受理 |
| `--root client.wh` で第3節の利用側だけ検査 | 受理。`closure` の第2引数の所属検査が残る。提供者の検証や探索方法の変更までを確認したことにはならない |

### 関数を引数で受け取る最小例

次の二つを、それぞれ `test.spec.wh` と `test.wh` に置く。単調性の検査、量化、`least` 自身の呼び出しを取り除き、引数の型に `Set[u]` と明記した。

```wheel
proof step(u: Set[ℕ], s: Set[u], rule: fn(Set[u]): Set[u])
    pre rule(s)↓
    post true
```

```wheel
impl proof step(u: Set[ℕ], s: Set[u], rule: fn(Set[u]): Set[u]) { assert true }
```

この証明を使う側には `rule(s)` の停止を示す責任がある。証明を定義する側ではこれを前提にできるはずだが、手元の処理系は前提の位置で `a proof that a call of this function value ends` を要求した。

### 実装で切り分ける三つの判定

[probe_control.py](probe_control.py) が同じ型、同じ前提の `fn` と `proof` を比較する。`fn` は `pre rule(s)↓` を要求する別の関数を呼ぶ。`proof` は `post rule(s)↓` を示す。いずれも `s: Set[u]` とする。

| 前提 | 手元の fn | 手元の proof | 期待する判定 |
| --- | --- | --- | --- |
| `rule(s)↓` | 受理 | 前提で拒否 | 両方受理 |
| `∀x ⊆ u. rule(x)↓` | 呼び出しで拒否 | 前提で拒否 | 両方受理 |
| `true` | 呼び出しで拒否 | 結論で拒否 | 両方拒否 |

1. **前提を受け取るとき**　[proving と premises](../../wheel1/meaning.wh#L8001) は証明するモードのまま前提を評価し、その後に前提を仮定する。[endsIn](../../wheel1/meaning.wh#L8483) では仮定するモードなら呼び出しの停止を記録できる。前提にある停止の命題を取り込む段階で、停止自体を証明し直している。実引数を安全に用意できることや型の照合は引き続き必要。
2. **全称の前提を具体化するとき**　通常の関数では [assumePremises](../../wheel1/meaning.wh#L6240) が全称の前提を保持する。一方、[recalled](../../wheel1/meaning.wh#L8415) は `among = "⊆"` の場合に適用を見送る。証明側でもこの種の前提を保持し、実引数が上界の部分集合だと示せたときだけ使う必要がある。個別の `rule(s)↓` から任意の `rule(t)↓` は導かない。
3. **値が必要なとき**　[関数値の呼び出し](../../wheel1/meaning.wh#L5437)では、停止が分かると `applying` で結果を作る経路がある。`rule(s)↓` は契約違反での停止も含む。`post rule(s) = rule(s)` には正常に値を渡す別の根拠を要求する。単調性を表す式中の `rule(s) ⊆ rule(t)` も値を使う。呼び出し側がこの前提を示す際は左右の値の存在も調べる。

**一時コピーでの比較実験**　同じソース一式から、元の版と、`premises` の `eval` に渡す文脈だけを `inMode(c, Assuming)` に置き換えた版を作った。両方とも手元の処理系で C に変換し、Clang の `-std=c23 -O0 -DWHEEL_HOST` で実行ファイルにした。

変更版では個別の前提で同じ呼び出しの停止を示せた。別の引数への流用は拒否した。一方、停止だけから `rule(s) = rule(s)` まで受理したため、文脈を一括で変更する案は採用できない。全称からの具体化と第2節の `reach.wh` の所属検査も未証明のままだった。この比較は原因を切り分ける試作で、手元の処理系には反映していない。第2節の所属の診断については、これらの変更だけで解決する根拠はない。

## 5　通常関数の呼び出し側でどこまで示せたか

[試作の差分](premises.patch)を wheel1 の一時コピーだけに適用した。第2節の `closure` から `closureValue` の宣言と証明だけを外し、関数の型、前提、二つの事後条件、本体はすべて残した。依存先には第2節の `sets.spec.wh` を渡した。

| 調べたこと | 差分を適用した処理系の判定 |
| --- | --- |
| `closure` の実装だけを `--root reach.wh` で検査 | 受理。`check` と `contract` の出力はともに0件。単調性を調べるために部分集合を実行時に列挙する検査も残らなかった |
| 出発点を `Set[ℕ]` に広げる、または各辺の行き先に関する前提を外す | どちらも、規則が指定の型の値を渡すことを示せず拒否 |
| `closureValue` も含めて同じ入口から検査 | `leastStops` の前提を調べた後、[relying](../../wheel1/meaning.wh#L8231) で提供側の証明手順がないため未対応 |
| `sets.least(u, s ↦ u ∖ s)` を普通の関数から呼ぶ | 単調性の実行時検査が残る。第9章の静的に要求する案をこの試作では満たさない |

この結果のうち、関数の受理は `sets` が公開契約を守ると仮定したときの利用側の判定である。[仕様08の提供側の検査](../spec/08-contracts.md#L168)は別に必要となる。第9章の `drive` を使った実装や `impl proof leastStops` をこの試験には入れていない。

### 前提を渡す側と受け取る側を一緒に検査する

次の四ファイルは、`leastStops` と同じ二つの前提を持つ小さな証明を作り、**提供側の実装を含めて**検査する例。規則がすべての入力で値を渡すことだけを示す。等式 `rule(s) = rule(s)` は、両辺が正常に値を渡すと示せたときに限り使える。

#### rules.spec.wh

```wheel
proof values[T](u: Set[T], rule: fn(Set[u]): Set[u])
    pre ∀s ⊆ u. rule(s)↓
    pre ∀s, t ⊆ u. s ⊆ t ⇒ rule(s) ⊆ rule(t)
    post ∀s ⊆ u. rule(s) = rule(s)
```

#### rules.wh

```wheel
impl proof values[T](u: Set[T], rule: fn(Set[u]): Set[u]) {
    assert true
}
```

#### usecase.spec.wh

```wheel
proof call(edges: ℕ ⇀ Set[ℕ], roots: Set[dom(edges)])
    pre ∀x ∈ dom(edges). edges[x] ⊆ dom(edges)
    post true
```

#### usecase.wh

```wheel
use rules
impl proof call(edges: ℕ ⇀ Set[ℕ], roots: Set[dom(edges)]) {
    let f: fn(Set[dom(edges)]): Set[dom(edges)] ≔ s ↦ roots ∪ ⋃(x ∈ s) edges[x]
    rules.values(dom(edges), f)
}
```

- `call` は `rules.values` を呼べるかだけを調べるため `post true` とした。呼び出すには、どの s でも添字と結果の範囲が正しく、s を広げてもすでに集めた要素が消えないと示す必要がある。右辺を `s ↦ dom(edges) ∖ s` にすると証明の呼び出しで拒否される。例えば上界が `{0}` なら、`∅ ⊆ {0}` に対して結果は `{0}` と `∅` で包含が逆になる。
- `values` の中では、任意の s について t に s 自身を入れる。`s ⊆ s` が真なので、前提の右辺で `rule(s)` が値を渡している。単調性の前提を消すと `↓` しか残らず、この結論は未証明になる。結論を `rule(u) = u` に強めても拒否される。例えば常に空集合を返す規則は単調だが、空でない u は不動点にならない。

### 試作で使った規則と制限

1. `pre rule(s)↓` では引数を検査してから、関数値と順序を含む全引数について停止だけを記録する。`pre ∀x ⊆ u. rule(x)↓` の場合は、任意の x で引数を検査し、その仮の x について得た事実を破棄する。利用時に実引数が u に含まれると示せた場合だけ具体化する。
2. 値を渡す根拠には、引数と右辺が局所名である直接の等式、または上記の形の単調性の前提を使う。後者で `a ⊆ b` から `rule(a) ⊆ rule(b)` を得るには同じ関数であることと両方の範囲を確かめる。任意の論理式から暗黙に値の存在を取り出す処理は設けていない。
3. `s ⊆ u` の直接の事実は、追加推論を打ち切るときも保持する。集合の包含を型と結び、`∪` の両側と `⋃` の範囲を比較する。`⋃` は束縛名を除いて同じ式であることを要求し、外から参照した写像も照合する。各項の上界を示す全称の前提は、上界が局所名かその `dom` の場合を扱う。包含の再帰は深さ4で打ち切る。
4. 証明の入力が占める場所を登録してから、外の変数を参照する匿名関数を検査する。規則の計算が停止しても、結果が宣言した型に入ると示せなければ値を使わない。

この実験で、到達集合の例に必要な単調性と範囲の証明を、通常関数の公開契約を通して扱えた。専用構文を採用するかの判断には、提供側が最小性と反復の停止をどう証明できるか、実行時検査を残せない前提をどう表すかが残る。

## 6　提供側の停止と最小性を検査する

第5節と同じ公開宣言に対して、提供者の実装と証明を加えた。[追加の差分](least.patch)は一時コピー用である。第9章の `drive` に渡す一段を末尾再帰に展開し、中間状態に必要な条件を非公開関数 `advance` の契約に書いた。利用側で必要な宣言は変わらない。

### 試作の sets.spec.wh

```wheel
fn least[T](
    u: Set[T],
    rule: fn(Set[u]): Set[u]
        failed ⇔ false
): Set[u]
    pre ∀s ⊆ u. rule(s)↓
    pre ∀s, t ⊆ u. s ⊆ t ⇒ rule(s) ⊆ rule(t)
    failed ⇔ false
    post rule(result) = result
    post ∀c ⊆ u. rule(c) ⊆ c ⇒ result ⊆ c

proof leastStops[T](
    u: Set[T],
    rule: fn(Set[u]): Set[u]
        failed ⇔ false
)
    pre ∀s ⊆ u. rule(s)↓
    pre ∀s, t ⊆ u. s ⊆ t ⇒ rule(s) ⊆ rule(t)
    post least(u, rule)↓
    post least(u, rule) = rule(least(u, rule))
```

### 試作の sets.wh

```wheel
impl fn least[T](u: Set[T], rule: fn(Set[u]): Set[u]): Set[u] {
    advance(u, rule, ∅)
}

fn advance[T](u: Set[T], rule: fn(Set[u]): Set[u], x: Set[u]): Set[u]
    pre ∀s ⊆ u. rule(s)↓
    pre ∀s, t ⊆ u. s ⊆ t ⇒ rule(s) ⊆ rule(t)
    pre x ⊆ rule(x)
    pre ∀c ⊆ u. rule(c) ⊆ c ⇒ x ⊆ c
    post rule(result) = result
    post ∀c ⊆ u. rule(c) ⊆ c ⇒ result ⊆ c
{
    let y: Set[u] ≔ rule(x)
    if y = x then x else advance(u, rule, y)
}

impl proof leastStops[T](u: Set[T], rule: fn(Set[u]): Set[u]) {
    assert true
}
```

### 何を根拠に通すか

`x` はここまでに見つけた要素の集合、`y` は一段進めた集合。`rule(c) ⊆ c` を満たす c を閉じた集合と呼ぶ。非公開の二つの前提が、空集合から始めた反復に固有の条件である。

| 検査位置 | 根拠 |
| --- | --- |
| 最初の呼び出し | 空集合は `rule(∅)` にもすべての閉じた c にも含まれる |
| 一段の評価 | 第5節の二つの前提により、`rule(x)` は停止し、正常に `Set[u]` の値を渡す |
| 次の呼び出し | `x ⊆ y` なので `y = rule(x) ⊆ rule(y)`。任意の閉じた c について `x ⊆ c` から `y ⊆ rule(c) ⊆ c` |
| 再帰の停止 | 同じ上界 u の中で `x ⊆ y` かつ `x ≠ y`。[第13章の減少判定](../13-proofs.md#有限集合の中で増える場合)で、残りの要素数が必ず減る |
| 返すとき | `y = x` なので x は不動点である。すべての閉じた c に含まれ、特に他のどの不動点にも含まれる |

`assert true` は追加の手順を与えない。処理系は関数本体と呼び出しの減少を調べる。例えば再帰引数を y から x に戻すと、関数の事後条件は戻った場合にしか課されないため関数だけなら通る。`leastStops` を含めると `↓` の違反で拒否される。一方、最初から u を渡す実装は `rule(s) = s` でも誤る。u が空でなければ u と ∅ は両方とも不動点だが、最小なのは ∅ だけである。

### 部分集合の列挙をどこで止めるか

**今回試した案**　契約の検査を残す直前に、その節のために追加された命令を調べる。そこに全部分集合を列挙する反復が残る場合は未証明として拒否する。関数名を見ずに判断し、新しいキーワードは加えない。普通の式で作者が明示した列挙は引き続き実行できる。

- `sets.least(u, s ↦ u ∖ s)` の単調性は実行前に示せないので、呼び出し位置で拒否する。単調性の検査を先送りすると、上界が n 要素なら二つの部分集合の組が最大で 4 の n 乗になる。
- `pre (∀s ⊆ u. s ⊆ u) ∧ (∀x ∈ u. x > 0)` は最初の全称を示せる。初期の試作では後半を実行時に検査した。現在は自由な整数集合を渡せるときに [一要素の反例](../13-proofs.md#一要素の集合による反例) `u = {0}` で拒否する。要素が実際に届くか不明の場合は後半の検査だけが残る。
- 小さい集合についても全部分集合の列挙を検査に残せない。別の通常関数の本体に明示してある列挙や、他の高価な計算まで制限しない。採用した判定規則は[仕様08 第5節](../spec/08-contracts.md#5静的に要求する範囲)に定めた。

### 検証の範囲

提供側と第2節の `reach` を一緒に渡すと、`leastStops` と `closureValue` が受理され、所属と契約の実行時検査の報告は0件だった。`--root reach.wh` だけで依存先の実装を読まない場合は引き続き証明手順が不足する。

第3節の `client` まで加えても、[照合](check_least.py)では実行時検査を0件とする。以前残った `closure` の第2引数は、[全称の具体化](../13-proofs.md#全称の具体化と範囲の分割)を二度使えば示せる。添字 i で第2の前提を使うと、出発点が `dom(edges)` にあり、到着点がその出発点の辺の先にある。出発点で第1の前提を使うと、その辺の先はすべて `dom(edges)` にある。従って到着点だけを含む集合も `dom(edges)` の部分集合である。

[第9章の実装例](../09-fixed-points.md#提供側が選ぶ実装)と[第5章の drive](../05-control.md#終了できる反復) も別に調べた。原文では `(known: Set[u]) ↦` の型注釈で構文エラーになる。`let empty: Set[u] ≔ ∅` を置いて `drive(empty, known ↦ …)` とすると、最小性の事後条件が未証明で止まる。上記の末尾再帰なら、処理系は再帰の前後で減る量と、維持する二つの前提を同じ関数内で照合できる。

規則に関する推論は第5節の形と、`∀c ⊆ u. rule(c) ⊆ c ⇒ x ⊆ c` のような条件を同じ関数・同じ条件の下で具体化する場合に限っている。一般の帰納法や任意の規則の単調性を判定できるとは言えない。探索方法の変更も行っていない。

## 7　再現方法と照合範囲

リポジトリのルートから実行する。日常の照合は最初の三つ。`--full` は4節点の全グラフも扱う。`probe_control.py` は処理系の診断を観察するためのもので、不受理や未対応の出力もそのまま表示する。

```sh
python3.12 -B wheel/design/proposals/check_fold.py
python3.12 -B wheel/design/proposals/check_fold_proof.py
python3.12 -B wheel/design/proposals/check_reach.py
python3.12 -B wheel/design/proposals/check_reach.py --full
python3.12 -B wheel/design/proposals/check_fold_trial.py --wheel tmp/wheel/wheel
python3.12 -B wheel/design/proposals/check_fold_exits.py --wheel tmp/wheel/wheel
python3.12 -B wheel/design/proposals/check_fold_inference.py --wheel tmp/wheel/wheel
python3.12 -B wheel/design/proposals/check_fold_states.py --wheel tmp/wheel/wheel
python3.12 -B wheel/design/proposals/check_fold_effects.py --wheel tmp/wheel/wheel
python3.12 -B wheel/design/proposals/check_fold_trace.py --wheel tmp/wheel/wheel
python3.12 -B wheel/design/proposals/check_fold_prefix.py --show
python3.12 -B wheel/design/proposals/check_fold_prefix.py --wheel tmp/wheel/wheel
python3.12 -B wheel/design/proposals/probe_control.py --wheel tmp/wheel/wheel
python3.12 -B wheel/design/proposals/check_premises.py --trial --wheel tmp/wheel/wheel
python3.12 -B wheel/design/proposals/check_least.py --trial --wheel tmp/wheel/wheel
```

[check_premises.py](check_premises.py) の `--trial` は Git の `df3b955` から wheel1 のソースを一時ディレクトリに取り出す。第4節と同じ実行ファイルと Clang の設定で、元の版と [premises.patch](premises.patch) を適用した版を作る。作業中の wheel1 には触れない。`--trial` を外すと、指定された実行ファイルだけを同じ期待値と照合する。

第5節の試作では、受理すべき14例がすべて実行時検査を残さず受理され、残る30例はすべて `reject unproven` になった。元の版が受理したのは14例のうち1例だった。証明の提示が足りない場合も未証明になるので、拒否から命題の偽を断定できない。減少する規則を普通の関数から使う例と `closureValue` の診断は44例の外に表示する。

[check_least.py](check_least.py) の `--trial` は同じ一時コピーに [premises.patch](premises.patch)、[least.patch](least.patch) の順で差分を適用する。第6節の宣言が第2節で使う宣言と一致することを確認し、実装もこの文書から読む。関数名を変更しても受理し、開始集合、再帰引数、停止条件、戻り値、前提を変えた11例はすべて拒否した。

第6節の処理系の `emit` と `emit --direct` の両方で C に変換し、Clang の `-std=c23 -O0` でビルドした。それぞれについて次を確かめた。

| 実行した入力 | 結果 |
| --- | --- |
| 0〜2節点の全有向グラフと全出発集合の69組 | 閉じた集合を列挙して共通部分を取った答えと一致 |
| 偶数と奇数に分かれた64節点の二閉路。出発点は ∅、{0}、{0, 1} | 結果は ∅、偶数の32節点、全64節点。C に部分集合列挙の回数を求める `wh_subsets` の呼び出しも残らなかった |
| 到達しない節点から定義域外へ向かう辺 | 関数の入口で拒否 |
| `leastStops` と `closureValue` を外し、再帰せず最初の y を返す誤実装。出発点は {0} | 0 → 0 では {0}。0 → 1、1 → 1 では `advance` の不動点の事後条件に違反して停止。実行時に残す検査では実際の `rule(result)` を使う |

| Python で照合した対象 | 今回の結果 |
| --- | --- |
| 行分割 | 第1節の帰納の各段が成立。`a`、`字`、LF の長さ0〜7の全3,280入力でも参照結果と一致。初期状態・更新・最後の行の扱いを変えた6例の各々で不成立の箇所と具体的な反例を確認 |
| 出口 | 6種類の呼び出し結果を長さ0〜3で組み合わせた取引内外の518通りで、出口、読んだ位置、確定内容が一致 |
| 変換の前提 | 関数名と引数名の変更後も変換でき、公開証明の向きの不一致と11種類の宣言・本体の変更では変換を見送った。範囲外の行き先、存在しない辺を検出 |
| 一度の到達集合 | 0〜3節点の全有向グラフと全出発集合の4,165組で、反復計算と探索が一致。事前条件の検査を除き、到達した行を各一度だけ参照 |
| 循環する呼び出しの列 | 自己ループを許す0〜4節点の全66,067グラフ。各辺を別々の位置から順方向・逆順に列挙した計1,053,250箇所について、元の順序と重複を含め結果が一致 |

第3節はグラフごとに一つの列を照合した。任意の列に拡張できる理由は各位置での同値性と元の列を順に絞り込むことにある。実際の wheel1 本体からこの変換を自動で発見したわけではない。実行時間、メモリ使用量、呼び出しごとの探索と一括処理の損益分岐は測っていない。
