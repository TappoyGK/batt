# 宣言的な反復・最小不動点・局所関数の提案

提案後の検討結果は [least と fold の設計上の結論](least-and-fold.md) と [局所 fn の規則案と検証結果](local-fn.md) にまとめた。以下は当初の提案である。[fold の再検討](fold-choice.md)では、現行の構文を正式仕様に採用しない方向を推奨している。

[設計草案 01](../README.md)　[草案 05　制御構造](../05-control.md)　[草案 09　最小不動点](../09-fixed-points.md)　[仕様 02　式と末尾式](../spec/02-expressions.md)　[仕様 07　評価と出口](../spec/07-evaluation.md)

## 要旨

`let mut` や `for` / `while`、あるいは汎用的な漸化式 `iterate` のような手続き的・汎用ループ構文は導入せず、**宣言的な構造と最適化の根拠を保ったまま**現在の末尾再帰ヘルパ乱立や高階 `fold` の限界を解くため、次の 3 機能を言語構文として提案する。

1. **最小不動点式 `least`**（集合の到達・飽和計算）
2. **有界順次畳み込み `fold`**（列 `indices(xs)` に限定した順次蓄積と早期脱出）
3. **局所関数（本体内の `fn`）**（木走査・バックトラック・可変幅前進の引数リレー解消）

異常終了の既定禁止（`may fail` の導入）を前提に、既存の [README.md](../README.md) の原則（AI が書き人間がレビューする・コンテキスト効率・最適化は処理系の責務・最小限の言語仕様）に沿って整理した。

---

## 1　背景と解決したい 3 つの壁

セルフホスト処理系（`wheel/wheel1/`）や実用例（[整数式コンパイラ](../compiler.md)、[振込](../database.md)）の記述から、現在の再帰＋高階関数だけでは次の 3 つの壁が生じている。

1. **集合の不動点計算で、証明と最適化の根拠が切れる**
   - [compiler.wh](../examples/compiler/compiler.wh) の `grow` や [descent.wh](../../wheel1/descent.wh) の `grown` では、同じ不動点反復を手書き再帰で書いている。
   - [草案 09](../09-fixed-points.md) の通常関数 `least(u, rule)` では、単調性を高階関数の全称 `pre` で渡す必要があり、停止証明や最小性の公理、ワークリスト化・差分更新といった最適化の根拠を毎回関数境界をまたいで繋ぐことになる。
2. **列の順次処理で `?` / `ret` / `fail` と作用が使えない**
   - `seqs.fold` のような通常の高階関数では、クロージャ内から外側の関数へ `?` や `ret` / `fail` で抜けられず、外部操作や `tx` とも噛み合いにくい。
   - その結果、[host.wh](../../wheel1/host.wh) の `linesFrom` / `filesFrom` や [seqs.wh](../../wheel1/seqs.wh) の `positionFrom` のように、添字と蓄積値を運ぶだけのトップレベル末尾再帰ヘルパが大量に生まれる。
3. **非末尾再帰（木走査・バックトラック・可変幅前進）で、変わらない引数のリレーが膨らむ**
   - [descent.wh](../../wheel1/descent.wh) の `isChosenFrom` / `isPairedFrom` は分岐内で再帰した戻り値を使うため末尾再帰ではなく、ループ構文でも置き換えられない。変わらない引数（`all`, `nodes`, `sizes` 等）を毎回引き回すトップレベルヘルパが散らばり、レビュー時の視線移動が増える。

### 3 機能を加えたときの棲み分け

手続き的な汎用ループへの抜け道を作らず、用途ごとに 4 層へ綺麗に分けられる。

| やりたいこと | 使う構文 | 言語が守るガードレール |
| --- | --- | --- |
| 順序のない集計・変換・同時更新 | `∑`, `∏`, `⋃`, `⋂`, 内包表記, `with` | 順序なし・最も宣言的（既存） |
| 集合の到達・飽和・最小不動点 | **`least`** | 順序なし・単調性＋有限上界で停止と最小性を保証 |
| 列を先頭から 1 要素ずつ処理＋状態蓄積＋早期脱出・作用 | **有界順次 `fold`** | 列（`indices(xs)`）限定・停止が構造上自明・集合を汚染しない |
| 可変幅前進（字句・構文解析）、木走査、バックトラック、相互再帰 | **局所 `fn`** | 外側不変引数のリレーを解消しつつ、一般の再帰であることを明示 |

---

## 2　提案 1：最小不動点式 `least`

[草案 09](../09-fixed-points.md) で通常関数 `least(u, rule)` として設計された最小不動点を、添字付き演算（`∑`, `⋃`）や量化（`∀s ⊆ u.`）と揃う式の構文として導入する。

### 構文案

```ebnf
leastExpr = "least" "(" name "⊆" expr ")" unary .
```

既存の記号 `⊆` と `(` `)` を使うため、追加する予約語は `least` の 1 語のみで済む（`from` 等は既存ソースの項目名・変数名と衝突するため使わない）。

### 記述例（現在との比較）

[descent.wh](../../wheel1/descent.wh) の `reached`（現在は `grown` と `impl proof reaches` の計 15 行）：

```wheel
impl fn reached(all: Seq[Call], xs: Set[names.Place]): Set[names.Place] {
    let nodes: Set[names.Place] ≔ xs ∪ { all[i].to | i ∈ indices(all) }
    least(s ⊆ nodes) (xs ∪ { x ∈ nodes | ∃i ∈ indices(all). all[i].to = x ∧ all[i].from ∈ s })
}
```

[compiler.wh](../examples/compiler/compiler.wh) の `reachable`（`grow` ヘルパが不要になる）：

```wheel
impl fn reachable(r: Report): Set[dom(r.decls)] {
    let edges: dom(r.decls) → Set[dom(r.decls)] ≔
        { p ↦ { q ∈ dom(r.decls) |
            ∃u ∈ syntax.uses(r.decls[p].body). r.bound[u] = Local(q) } | p ∈ dom(r.decls) }
    least(s ⊆ dom(r.decls)) (r.sites["main"] ∪ ⋃(p ∈ s) edges[p])
}
```

[草案 09](../09-fixed-points.md) のレシピ到達（複数素材）：

```wheel
least(known ⊆ items) (supplies ∪ { r.output | r ∈ recipes ∧ r.needs ⊆ known })
```

### 型・意味・証明規則

- **型と純粋性**：上界 `u` は `Set[T]`（`T: Eq`）。本体 `e` は `s: Set[u]` のもとで純粋・正常に値を渡す `Set[u]` の式とする（[仕様 07 第 3 節](../spec/07-evaluation.md)の直接使える式）。結果の型は `Set[u]`。
- **単調性の静的検査**：[草案 09 第 3 節](../09-fixed-points.md#式ごとに必要な包含の向き) の順方向／逆方向の構文規則と、[一要素の所属による包含判定](../13-proofs.md#一要素の所属で決められる包含と等式)を適用し、静的に単調性を示す。反単調・未確認は拒否する（実行時の部分集合列挙には回さない）。
- **停止性と公開契約への直結**：
  - 本体 `e` が任意の `s: Set[u]` で停止し契約違反しないなら、`u` の有限性から `(least(s ⊆ u) e)↓` が自動で成り立つ。
  - 結果 `r` に対し、**不動点性** `e[s ≔ r] = r` と **最小性** `∀c ⊆ u. e[s ≔ c] ⊆ c ⇒ r ⊆ c` を証明の公理として使える。これにより、[compiler.spec.wh](../examples/compiler/compiler.spec.wh) の `reachable` が宣言する 3 つの `post`（入口を含む・辺で閉じている・最小である）が、`grow` に対する手書き帰納法なしで直接証明できる。

### 最適化（IR2〜IR5）への効果

生の再帰から不動点を逆算する必要がなくなり、構文から直接 [草案 09 第 5〜6 節](../09-fixed-points.md) の最適化へ接続できる。

- `F(s) = seed ∪ ⋃(x ∈ s) add(x)` に分解できる式 → **ワークリスト法**（新しく見つけた節点だけを 1 回ずつ処理）。
- `F(s) = D ∪ ⋃(i ∈ I | N(i) ⊆ s) O(i)` の形 → **逆引き＋不足数カウンタ**。
- 変更前後の比較がある文脈 → **循環除去込みの差分更新**。

### 設計担当と詰めたい論点

1. **上界 `u` の構築コストと最適化**：`nodes` を先に全件構築する式と、到達した節点だけを読むワークリスト最適化の関係（事前条件検査を含めた扱い）をどう整理するか。
2. **対象の範囲**：まず単一集合 `Set[T]` に絞るか、組や写像の不動点（相互不動点）まで視野に入れるか（多くは `Set[(K, V)]` で表せる）。
3. **単調性検査で示せない場合の補完**：構文検査で足りないケースに `by` で補題を渡せる形にするか。

---

## 3　提案 2：有界順次畳み込み `fold`

列内包 `[e(i) | i ∈ indices(xs)]` と対をなす、**有限列の添字昇順に限定した順次状態遷移の式**を導入する。

### 構文案

予約語の追加を `fold` の 1 語に抑え、既存の `≔` と `∈` を使う形を基本案とする。

```ebnf
foldExpr  = "fold" "(" stateInit { "," stateInit } ")" "(" name "∈" expr ")" "{" body "}" .
stateInit = (name | "_") ":" annotation "≔" expr .
```

- 範囲の式は列内包と同じく `indices(式)` に限る（任意の集合 `Set[T]` を許さない）。
- 状態が 1 個なら結果の型はその状態型、複数なら状態の型の組とする。

※構文の別案として `fold (line: Text ≔ "", out: Seq[Text] ≔ []) | i ∈ indices(src) { … }` のように `|` で区切る案や、状態変数を 1 個に限定する案（複数状態は組・レコード 1 つにまとめる）も比較対象となる。

### 記述例（現在との比較）

[host.wh](../../wheel1/host.wh) の `lines`（`linesFrom` が不要になる）：

```wheel
fn lines(bytes: Seq[source.Byte]): Seq[Text] or none {
    match source.decode(bytes) {
        source.Valid(src) ↦
            let (last: Text, out: Seq[Text]) ≔
                fold (line: Text ≔ "", out: Seq[Text] ≔ []) (i ∈ indices(src)) {
                    if src[i] = "\n"[0] then ("", out ++ [line])
                    else (line ++ [src[i]], out)
                }
            if last = "" then out else out ++ [last]
        source.Broken(_) ↦ none
    }
}
```

[host.wh](../../wheel1/host.wh) の `filesOf`（早期の `ret none` をそのまま書ける）：

```wheel
fn filesOf(paths: Seq[source.Byte], contents: Seq[Seq[source.Byte]]): Seq[package.File] or none {
    let all: Seq[Text] ≔ lines(paths)?
    if (∑(i ∈ indices(all)) 1) ≠ (∑(i ∈ indices(contents)) 1) then ret none
    else
        fold (out: Seq[package.File] ≔ []) (i ∈ indices(all)) {
            out ++ [package.File { path ≔ all[i], bytes ≔ contents[i] }]
        }
}
```

[seqs.wh](../../wheel1/seqs.wh) の `position`（見つかった位置で即 `ret i`）：

```wheel
impl fn position[A](xs: Seq[A], test: fn(x: A): Bool): ℕ {
    let _: Bool ≔ fold (_: Bool ≔ false) (i ∈ indices(xs)) {
        if test(xs[i]) then ret i else false
    }
    ∑(i ∈ indices(xs)) 1
}
```

取引内での順次処理（途中で `fail` や `?` がそのまま取引を終了する）：

```wheel
fold (done: ℕ ≔ 0) (i ∈ indices(requests)) {
    let ledger.Ok ≔ fees.transfer!(s; requests[i])?
    done + 1
}
```

### 評価・出口・作用・証明規則

- **評価順**：初期状態と範囲の列を記述順に 1 度ずつ評価した後、`i` を `0` から昇順に 1 回ずつ本体を評価し、本体の末尾式の値で次の反復の状態を束縛する。列が空なら本体を評価せず初期状態をそのまま返す。
- **区切りと出口**（[仕様 07 第 2 節](../spec/07-evaluation.md)）：`fold` の本体は新しい区切り（関数・匿名関数・`tx`）を**作らない**（`if` や `match` の枝と同じ）。本体の末尾式が次の状態になり、`ret` / `fail` / `?` / 取引内の失敗伝播は囲む関数または `tx` から抜ける。
- **作用と `trace`**：本体内で外部操作・`fresh`・取引メソッドを直接呼べる。各位置を昇順に 1 回ずつ処理する構造が構文に出るため、`trace` の証明とも自然に整合する。
- **型・不変条件・停止性**：
  - 状態変数の型注釈（部分型・所属条件を含む）を初期値と各反復の末尾式の両方で検査する。これにより、状態型がそのままループ不変条件として機能し、`fold` 終了後の値にも引き継がれる。
  - 有限列の 1 パス走査なので、本体が各反復で停止するなら **`fold` 全体の停止性は構造上自明**となる。

### 最適化への効果

- `seqs.fold` と異なりクロージャ環境の確保・関数ポインタ経由の間接呼び出しが発生しない。
- 各反復の終了時点で直前の状態変数が確実に最終使用になるため、インプレース更新（`owned`）や反復単位の一時アリーナ解放、配列走査のループ融合を安全に判定しやすい。

### 設計担当と詰めたい論点

1. **単一状態に絞るか、複数状態を許すか**
   - 複数状態 `(line: Text ≔ "", out: Seq[Text] ≔ [])` は読み書きしやすいが、末尾式が組になる規則が加わる。
   - 単一状態 `fold (acc: T ≔ init)` に絞れば規則が単純だが、複数状態では都度組の分解 `let (line: Text, out: Seq[Text]) ≔ acc` が必要になる。
2. **状態を更新しない順次実行の扱い**：上の `position` の例や「列の各要素に作用を順に実行し、すべて成功したら次へ進む」用途ではダミーの `_: Bool ≔ false` が冗長になる。状態なしの形（または別の表現）を設けるか。
3. **構文の形と優先順位**：`fold (状態) (i ∈ indices(xs)) { … }` と `|` 区切りなどの比較、改行規則（[仕様 02 第 1 節](../spec/02-expressions.md)）。
4. **`fold` を予約語にする影響**：既存の `seqs.fold` は構文に置き換わるか改名が必要になる。

---

## 4　提案 3：局所関数（本体内の `fn`）

可変幅前進（字句解析・パーサ）、木構造の再帰走査、バックトラック探索、相互再帰において、外側の不変変数の仮引数リレーとトップレベルの 1 回限りヘルパ乱立を解消するため、関数本体（`body`）の中で非公開の `fn` を宣言できるようにする。

### 構文案

新しい予約語は追加せず、既存の `fn` を `body` の先頭（`let` と並ぶ位置）に許す。

```ebnf
body    = { ("let" binding "≔" expr [ "?" ] | localFn) NL } exit .
localFn = "fn" name parameters returns { NL clause } fnBody .
```

### 記述例（現在との比較）

[descent.wh](../../wheel1/descent.wh) の `isPaired`（`isPairedFrom` がトップレベルから消え、`x.sizes` の引き回しがなくなる）：

```wheel
fn isPaired(x: Call, chosen: Set[Choice], less: Bool): Bool {
    let to: Set[ℕ] ≔ { y.param | y ∈ chosen ∧ y.node = x.to }
    let from: Set[ℕ] ≔ { y.param | y ∈ chosen ∧ y.node = x.from }
    fn matchFrom(i: ℕ, leftTo: Set[ℕ], leftFrom: Set[ℕ], needLess: Bool): Bool {
        if leftTo = ∅ then leftFrom = ∅ ∧ ¬needLess
        else if i ∉ indices(x.sizes) then false
        else
            let s: Shrink ≔ x.sizes[i]
            if s.param ∈ leftTo ∧ s.from ∈ leftFrom
                ∧ matchFrom(i + 1, leftTo ∖ {s.param}, leftFrom ∖ {s.from}, needLess ∧ ¬s.less) then true
            else matchFrom(i + 1, leftTo, leftFrom, needLess)
    }
    matchFrom(0, to, from, less)
}
```

### 意味・スコープ・制約

以下は当初の見通し。[局所関数の検証](local-fn.md)で、停止の証明には外側の値の渡し方が影響し、匿名関数を介した呼び出しでは外側の値を保持する必要が残ると分かった。

- **スコープ**：宣言より前に束縛された外側の値と型パラメータを参照できる。連続して並べた局所 `fn` 同士は相互再帰できる（または同じブロック内の局所 `fn` を先に登録する）。
- **出口と契約**：通常の非公開 `fn` と同じく独自の区切り（出口）を持ち、`pre` / `post` / `may fail` 等の契約と作用上限を書ける。外側の関数へ直接 `ret` / `?` で抜けることはできない。
- **停止性と再帰**：既存の [descent.wh](../../wheel1/descent.wh) の停止性判定と自己末尾再帰のループ化がそのまま適用できる。
- **直接呼び出し専用とする案（推奨）**：
  - 局所 `fn` はそのスコープ内で直接呼び出すことだけを許し、第一級の関数値として渡したり返したりできない（渡したい場合は既存の匿名関数 `a ↦ go(a)` を使う）。
  - 値としてエスケープしないことが構文上保証されるため、クロージャ環境のヒープ確保が一切不要になり、C 出力では外側の参照変数を自動で引き渡す通常の静的関数へ変換できる。
  - さらに、[仕様 09](../spec/09-effects.md) で「クロージャへの捕捉禁止」となっているエフェクト実体や借りた取引 `s: tx T` についても、直接呼び出し専用であれば安全に扱える設計余地が生まれる。

### 設計担当と詰めたい論点

1. **直接呼び出し専用 vs 関数値としても使用可**：エスケープを禁止する単純さと、高階関数へ直接渡せる利便性のどちらを採るか。
2. **エフェクト実体・借りた取引の参照**：外側の実体を局所 `fn` 内で直接参照してよいか、通常の `fn` と同じく `;` の左で明示的に受け取るか。また作用上限 `!{…}` を局所 `fn` に明記させるか。
3. **型パラメータとオーバーロード**：局所 `fn` に独自の型パラメータや同名オーバーロードを許すか（外側の型パラメータ参照のみ・同名重複禁止の方が単純でレビューしやすい）。
4. **連続宣言による相互再帰とシャドーイング**：外側の変数名・関数名と同じ名前を局所 `fn` やその仮引数に使ったときの規則（[仕様 04](../spec/04-names.md) との整合）。

---

## 5　本提案で採用しない案とその理由

| 不採用案 | 採用しない理由 |
| --- | --- |
| `let mut`（局所再代入） | 同じ名前が位置によって別の値を指すようになり、依存型（`i: indices(xs)`）の読解負荷が上がる。手続き的な逐次上書きを誘発しやすい。 |
| `for` / `while` | 汎用手続きループは、集合・写像・`with`・`∑` で宣言的に書くべき処理まで手続き化する抜け道になり、最適化の根拠を損なう。 |
| `iterate`（漸化式・Named `let`） | `mut` こそないが表現力が汎用ループと同等で、有界な列走査や集合処理まで `iterate` に流れる濫用リスクが高い。可変幅前進は局所 `fn` で十分カバーでき、「一般の再帰である」事実も読み手に明確に伝わる。 |

---

## 6　既存仕様・識別子・IR1〜IR5 への影響

### 予約語への影響（[仕様 01](../spec/01-lexical.md)）

最小構成では **`least` と `fold` の 2 語のみ** を予約語に追加する（局所 `fn` は既存の `fn` を再利用）。既存の `wheel/wheel1/*.wh` と `wheel/design/examples/` での衝突を調べた結果は以下のとおり。

| 候補語 | 既存ソースでの使用状況 |
| --- | --- |
| `least` | `wheel/design/examples/` に 0 件、`wheel/wheel1/` に 2 箇所（[emit.wh](../../wheel1/emit.wh) と [source.wh](../../wheel1/source.wh) の局所名・仮引数）のみ |
| `fold` | [seqs.wh](../../wheel1/seqs.wh) の関数 `seqs.fold` として広く使用中（構文へ移行・または別名化で整理可能） |
| `from`（不採用） | [descent.spec.wh](../../wheel1/descent.spec.wh) の項目名をはじめ多数で使用されているため予約語にしない |

### 各仕様・処理系層への影響範囲

| 対象 | 主な変更点 |
| --- | --- |
| [01 字句](../spec/01-lexical.md) | 予約語に `least`, `fold` を追加（記号の追加なし） |
| [02 式と末尾式](../spec/02-expressions.md) | `leastExpr`, `foldExpr`, `body` 内の `localFn`、改行規則 |
| [04 名前解決](../spec/04-names.md) | `least` / `fold` の束縛スコープ、局所 `fn` の可視範囲と相互再帰・重複規則 |
| [05 型と所属](../spec/05-types.md) | `least` の `Set[u]` 型付け、`fold` の状態型チェック、`indices(式)` 制約 |
| [07 評価と出口](../spec/07-evaluation.md) | `fold` が区切りを作らない規則と昇順評価、局所 `fn` の区切り規則 |
| [08 契約と証明](../spec/08-contracts.md) | `least` の単調性検査・停止性・不動点＆最小性公理、`fold` の停止性自明と状態型不変条件 |
| [09 作用と取引](../spec/09-effects.md) | `fold` 内の作用・`tx` 伝播、局所 `fn` の実体参照・作用上限 |
| [IR1〜IR5](../ir.md#全体構成) | `least` → ワークリスト・逆引き・差分更新、`fold` → 所有権（`owned`）・反復アリーナ解放・ループ融合 |

---

## 7　設計担当との確認事項（相談ポイント）

1. **採否と優先順**：3 機能（`least`・有界順次 `fold`・局所 `fn`）をまとめて仕様に入れるか、段階導入（例：`least` → `fold` → 局所 `fn`）にするか。
2. **`least` の仕様細部**：構文 `least(s ⊆ u) e` の可否、単一 `Set[T]` 限定の是非、上界 `u` の構築とワークリスト最適化の整合。
3. **`fold` の仕様細部**：単一状態限定 vs 複数状態（組返却）、状態を持たない順次実行（早期 `ret` や作用列）の書き方、区切り構文の形、予約語 `fold` の採用可否。
4. **局所 `fn` の仕様細部**：直接呼び出し専用にするか、外側のエフェクト実体・`tx` の参照可否、連続宣言での相互再帰、シャドーイング規則。
5. **既存の `drive` や `seqs.fold` との位置づけ**：[草案 05](../05-control.md) の `drive` や [草案 09](../09-fixed-points.md) の関数版 `least` の記述を本提案で置き換えるか、参考として残すか。
