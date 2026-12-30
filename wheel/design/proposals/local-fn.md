# 局所 fn　再帰の各段で何が変わるか

[元の提案の第4節](declarative-control.md)の局所関数は[仕様03](../spec/03-declarations.md#局所関数)と[仕様04](../spec/04-names.md#3式の中の名前)に規定した。以下は設計理由と当時の試作の検証結果である。

[wheel1 の isPaired](../../wheel1/descent.wh) は、呼び出し元と呼び出し先の引数を一対一に対応づけられるか調べる。候補を一つ選んで先へ進み、残りを組にできなければ、その候補を飛ばしてやり直す。この探索にだけ使う再帰関数を、探索を始める場所に置きたい。

## 1　書き手が決めること

`x.sizes` は対応の候補を並べた列。各候補の `from` と `param` は元と先の引数番号、`less` はその対応で引数が厳密に小さくなるかを表す。`chosen` は組にしたい引数の集合。外側の引数 `less` が真なら、選んだ組の少なくとも一つで厳密に小さくなることを要求する。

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

`matchFrom` の引数を見れば、探索の途中で変わるのは位置、まだ組にしていない二つの集合、厳密な減少がまだ必要かの四つと読める。候補の列はどの枝でも同じで、再帰のたびに別の列を渡す余地もない。代わりに、使う値の型を知るには外側の宣言まで読む必要がある。この例なら `x: Call` と `Call.sizes` の宣言までで済む。複数の関数から共用する場合や、依存を引数にすべて示したい場合は、従来の非公開関数を使える。

[fold](least-and-fold.md) は列を順に処理する途中で囲む関数を抜けられる。ここでは候補を選んだ枝の `false` を呼び出し側が受け取り、別の枝を試す。そのため `matchFrom` 自身に戻り先が必要になる。

## 2　名前と契約の規則

| 項目 | 規則 |
| --- | --- |
| 宣言位置 | 関数の実装中で、本体の `let` と同じ位置に置ける。契約や証明の中には置けない。連続した `fn` を一組として名前を同時に導入する。組の中では自己再帰と相互再帰ができ、後続の式からも呼べる。直前の式からは見えない。`let` を挟んだ後の組を前の組からは参照できない |
| 名前 | [仕様04 第3節](../spec/04-names.md) に従い、内側の束縛を優先する。合わない引数を渡しても外側の同名関数を探し直さない。同じ組での同名宣言とオーバーロードは禁止する |
| 外側の値 | 宣言位置で見える不変の値と外側の型パラメータを使える。これを捕捉と呼ぶ。呼び出した位置で同じ名前を探し直さない。局所関数独自の型パラメータは設けない |
| 証明 | [宣言時に分かっている事実](local-facts.md)を同じ束縛について使える。捕捉した値の出所も保つ。各呼び出しで追加で要求する条件は局所関数の `pre` に書く |
| 呼び出し | 局所関数名は直接呼び出しにだけ使える。引数として渡す、格納する、返すことはできない。通常の匿名関数を介した場合はその匿名関数の規則も適用する |
| 出口・契約 | 通常の関数と同様に独自の戻り型、`pre`、`post`、`may fail` を持つ。`result` はその関数の結果を指す。`ret`、`fail`、`?` の行き先は[仕様07](../spec/07-evaluation.md)に従う |
| 作用 | [仕様09](../spec/09-effects.md)の実体引数と作用上限を使う。エフェクト実体、開始前の取引実体、借りた取引を暗黙に捕捉できない。局所関数のために作用の許可を広げない |

## 3　処理系が引き継ぐ情報

### 候補の列と停止の証明

処理系は `matchFrom` を通常の非公開関数に移せる。外側の値は処理系が引数として補い、最初の呼び出しとすべての再帰呼び出しに渡す。次の証明を検証用に追加し、展開の違いを調べた。`↓` は呼び出しが停止することを表す。

```wheel
proof ends(x: Call, chosen: Set[Choice], less: Bool)
    post isPaired(x, chosen, less)↓
{
    assert true
}
```

| 比較対象 | 再帰で渡すもの | `descent.wh` 全体の検査 | 追加した停止の証明 |
| --- | --- | --- | --- |
| 元の `isPairedFrom` | `sizes: Seq[Shrink]` | 受理 | 通る |
| 局所関数を展開し、`x` 全体を渡す | `x: Call` | 受理 | `↓` で拒否 |
| 同じソースから、参照する項目だけを渡す | `sizes: Seq[Shrink]` | 受理 | 通る |

固定版では、列が仮引数として見える形にすると `i ∈ indices(sizes)` の枝で `i + 1` に進むことを使えた。二か所の `i + 1` を `i` に変えると証明は通らない。`x` 全体を渡した版でも、各枝で調べる候補は一つずつ減る。表の差は処理系がそれを示せるかにある。

[停止判定の規則](../13-proofs.md#自然数を減らす場合と添字を進める場合)では、`x.sizes` と書いたまま再帰を通じて同じ列を使うことを示せる。試作では不変のレコードの項目 `x.sizes` だけを外で取り出す。`x.sizes[i]` の評価は範囲を確かめた枝に残す。任意の計算を先に実行すると、元は通らない枝の契約違反や非停止を引き起こしうる。

### 検証用の小例

以下はそれぞれ独立した例で、見出しの英名は照合用の識別子。`impl fn visit` の公開宣言は各例とも `fn visit(xs: Seq[ℤ]): ℤ` である。

### `alternate`　相互再帰

```wheel
impl fn visit(xs: Seq[ℤ]): ℤ {
    let fallback: ℤ ≔ 17
    fn even(i: ℕ): ℤ {
        if i ∈ indices(xs) then odd(i + 1)
        else fallback
    }
    fn odd(i: ℕ): ℤ {
        if i ∈ indices(xs) then even(i + 1)
        else 0
    }
    even(0)
}
```

`odd` は `fallback` を直接読まないが、`even` を呼ぶために必要とする。処理系は各関数が必要とする値に呼び出し先が必要とする値を加え、変化がなくなるまで繰り返す。両方が `xs` と `fallback` を受け取る。空列では 17、長さ 1 では 0、長さ 2 では 17 を返す。

### `shadow`　同名の値を区別する

```wheel
impl fn visit(xs: Seq[ℤ]): ℤ {
    let base: ℤ ≔ if 0 ∈ indices(xs) then xs[0] else 0
    fn saved(): ℤ {
        base
    }
    fn delta(base: ℤ): ℤ {
        saved() − base
    }
    let base: ℤ ≔ 1
    delta(base)
}
```

`[5]` なら、`saved()` が読むのは宣言時の 5、`delta` の引数は後から束縛した 1。結果は 4 になる。呼び出す場所の名前をそのまま渡すと 0 になってしまう。

### `dependent`　外側の型パラメータ

```wheel
fn pick[T](xs: Seq[T], i: indices(xs)): T {
    fn saved(): T {
        xs[i]
    }
    saved()
}
```

### `typed`　値の型が参照する列

```wheel
fn count(xs: Seq[ℤ], i: indices(xs)): ℕ {
    fn position(): ℕ {
        i
    }
    position()
}
```

`position` の式に現れるのは `i` だけだが、`i` の型に `xs` が現れる。処理系は `xs` を先に渡し、続いて同じ列の `indices(xs)` として `i` を渡す。`pick` ではさらに外側の `T` が必要になる。

### `post`　契約だけで参照する値

```wheel
impl fn visit(xs: Seq[ℤ]): ℤ {
    let bound: ℤ ≔ 7
    fn seven(): ℤ
        pre bound = 7
        post result = bound
    {
        7
    }
    seven()
}
```

`bound` は契約だけで使う。値だけを渡す最初の試作では `pre` を外すと、展開後に `bound: ℤ` が任意の整数に見え、`post` を証明できない。[宣言位置で条件を確認する試作](local-facts.md)では `let` から `bound = 7` を引き継げたため、作者がこの `pre` を書き直す必要はない。

### `closure`　匿名関数を介した呼び出し

```wheel
impl fn visit(xs: Seq[ℤ]): ℤ {
    let base: ℤ ≔ if 0 ∈ indices(xs) then xs[0] else 0
    fn add(n: ℤ): ℤ {
        base + n
    }
    apply(n ↦ add(n))
}
```

この例の `apply` は `fn apply(f: fn(ℤ): ℤ): ℤ { f(3) }`。`apply(add)` は拒否する。上の匿名関数は `add` を直接呼び、展開後は `base` を渡す必要がある。局所関数名を値として渡せなくても、匿名関数が外側の値を保持する可能性は残る。ヒープ確保の有無はこの規則だけでは決まらない。

### `exit`　ret と不在の伝播

```wheel
impl fn visit(xs: Seq[ℤ]): ℤ {
    fn head(): ℤ or none {
        if 0 ∈ indices(xs) then ret xs[0] else ret none
    }
    fn first(): ℤ or none {
        let n: ℤ ≔ head()?
        n + 2
    }
    let value: ℤ ≔ first() or 10
    value + 1
}
```

空列なら `head` の `ret none` を受けて `?` が `first` を不在で終える。`visit` は `or 10` から続けて 11 を返す。`[5]` なら 8 を返す。

### `failure`　取引外での失敗

```wheel
impl fn visit(xs: Seq[ℤ]): ℤ {
    fn read(): ℤ
        may fail
    {
        if 0 ∈ indices(xs) then ret xs[0] else fail 8
    }
    let value: ℤ ≔ read()
    value + 1
}
```

空列なら `read` が `fail 8` で終わる。取引外の `let` は届いた値 8 を受け取り、`visit` は正常に 9 を返す。`read` の `may fail` を外すと契約違反になる。取引参加中は値の束縛より先に失敗を伝播する。

### 作用と借りた取引

`book.Book` は `lookup(key: Text): Text` を持つ取引で、`host` はその取引を使えるプラットフォーム。次は、別の関数が開始した取引 `s` を借りて検索する例である。

```wheel
on host

impl fn work(s: tx book.Book; key: Text): Text !{s!lookup} {
    fn again(t: tx book.Book;): Text !{t!lookup} {
        t!lookup(key)
    }
    again!(s;)
}
```

`key` は通常の値なので捕捉できる。`s` は `again!(s;)` で明示的に渡す。`t` は同じ取引を借りる引数で、`!{t!lookup}` が許可する操作を示す。この呼び出しが取引を開始・確定することはない。通常のエフェクトの場合も `tx` を外した実体引数を使う。どちらも、暗黙に `s` を使う形は試作が拒否し、局所関数の作用上限を削った形は展開後の wheel1 が拒否した。

## 4　再現方法と検証範囲

```sh
python3.12 -B wheel/design/proposals/check_local_fn.py --wheel tmp/wheel/wheel
```

[照合スクリプト](check_local_fn.py)は Git の `d6f6287` から wheel1 を一時ディレクトリに取り出し、指定した処理系と Clang でビルドする。Python の試作が局所関数を読み、展開後の通常の wheel コードを固定版が検査する。実行比較は `emit` と `emit --direct` の両方で C に変換し、Clang の C23、`-O0` で行う。

**実行結果**　両方の出力方法で、`isPaired` の三つの実装は各 18,720 入力すべてで独立に計算した答えと一致した。`visit` 六例も各 1,093 入力すべてで期待した出口と値に一致した。固定版の `descent.wh` 全体を検査したときに残る検査と証明の一覧も三つの実装で一致した。第3節の停止の証明は、元のモジュールに含まれない追加の検査である。

- 第1節は[元の提案](declarative-control.md)のコードを使用。元の関数と展開した二つの関数を、すべての一対一の対応を列挙する独立の計算と照合する。両端の引数番号を 0 と 1 に限り、候補の列は長さ 0〜3、順番と重複を含める。候補は両端の番号と厳密な減少の有無で 8 種。選択する引数の組が 16 通り、厳密な減少の要求が 2 通りで、計 `(1 + 8 + 64 + 512) × 16 × 2 = 18,720` 入力。実行するのは該当する関数を取り出した検証用プログラム。モジュール全体では検査結果も照合する。
- 第3節の `visit` 六例は、要素が `−2`、`0`、`3` で長さ 0〜6 の全 1,093 列を各例に与える。型パラメータ、添字型、作用、取引の例は静的検査まで。
- 試作の範囲は一つの関数直下の連続した一組、単純な名前への束縛、例に必要な型と式に限る。複数組、局所関数内の局所関数、全構文の名前解決、一般の再帰の停止、性能やメモリ使用量は検証していない。
