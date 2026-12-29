# fold で外部操作を呼ぶ順序と、途中で返す場合の契約

**設計の検証用。** [反復の提案](declarative-control.md)を外部操作に使ったら、呼び出し側はどこまで公開宣言を信用できるかを調べた。ここでは取引の外で、指定されたキーの順に同じ入力元から文字列を読む。

- 全件を読む `gather` は、各位置で引数の関数 `read` を一回ずつ呼ぶと [`trace`](../03-higher-order.md#呼び出しの順序と回数を契約にする) で公開できる。その関数が内部で何回外部操作を呼ぶかは別の約束になる。
- 途中で返す `until` で利用者が知りたいのは、例えば「区切りの直後の一件を次の処理で読めるか」。`!{src!next}` は呼んでよい操作の上限を示す。これだけでは一件余計に読んでも検査を通る。現行の `trace` にもこの約束は書けない。

## 1　同じ入力元を使う二つの入口

プラットフォーム作者が `port.effect.wh` で入力操作を、`host.platform.wh` でアプリの入口を宣言し、C で操作を実装して入口を呼ぶ。アプリ作者は残る三つを書く。`all` は全件、`until` は最初の区切りか異常までを読む。二つの `fold` は提案中の構文で、検証スクリプトが通常の wheel の再帰に変換する。

### port.effect.wh

```wheel
effect Feed

fn Feed!get(key: Text): Text
    may fail

fn Feed!next(key: Text): Text or none
    may fail
```

### host.platform.wh

```wheel
use port

entry fn all(src: port.Feed; keys: Seq[Text]): Seq[Text] !{src!get}

entry fn until(src: port.Feed; keys: Seq[Text]): Seq[Text] or none !{src!next}
    may fail
```

### main.entry.wh

```wheel
on host
use scan

impl fn all(src: port.Feed; keys: Seq[Text]): Seq[Text] !{src!get} {
    scan.gather!(src; keys, scan.fetch)
}

impl fn until(src: port.Feed; keys: Seq[Text]): Seq[Text] or none !{src!next} {
    scan.until!(src; keys)
}
```

### scan.spec.wh

```wheel
on host

fn fetch(src: port.Feed; key: Text): Text !{src!get}
    may fail

fn gather(
    src: port.Feed;
    keys: Seq[Text],
    read: fn(f: port.Feed; key: Text): Text !{f!get}
        may fail
): Seq[Text] !{src!get}
    trace result = [ read!(src; keys[i]) | i ∈ indices(keys) ]

fn until(src: port.Feed; keys: Seq[Text]): Seq[Text] or none !{src!next}
    may fail
```

### scan.wh

```wheel
on host

impl fn fetch(src: port.Feed; key: Text): Text !{src!get} {
    src!get(key)
}

impl fn gather(
    src: port.Feed;
    keys: Seq[Text],
    read: fn(f: port.Feed; key: Text): Text !{f!get}
        may fail
): Seq[Text] !{src!get} {
    fold (out: Seq[Text] ≔ []) (i ∈ indices(keys)) {
        let value: Text ≔ read!(src; keys[i])
        out ++ [value]
    }
}

impl fn until(src: port.Feed; keys: Seq[Text]): Seq[Text] or none !{src!next} {
    fold (out: Seq[Text] ≔ []) (i ∈ indices(keys)) {
        let value: Text ≔ src!next(keys[i])?
        if value = "end" then ret out
        else if value = "bad" then fail out
        else out ++ [value]
    }
}
```

## 2　呼び出し側に何を約束できるか

### 全件を読む場合

`scan.spec.wh` の `gather` にある `trace` は、各位置で応答を受け取ってから次の位置に進み、集めた値をその順に返す契約である。キーが `["A", "A", "B"]` でも、位置が違えば別の呼び出しになる。最初と二番目の値が異なってよい。契約を確かめるための再呼び出しはしない。

キーを `["A", "B"]` とし、プラットフォームが呼び出された順に `"r0"`、`"r1"`、… と返すようにした。次の二つの `fetch` を渡すと、**同じ `gather` の契約を守ったまま**次の違いが出る。

| `fetch` の実装 | `gather` が呼ぶ `read` | C 側で観測した `get` | アプリの出口 |
| --- | --- | --- | --- |
| 第1節 | A, B | A, B | `ret ["r0", "r1"]` |
| 一回余分に読み捨てる下の実装 | A, B | A, A, B, B | `ret ["r1", "r3"]` |

```wheel
impl fn fetch(src: port.Feed; key: Text): Text !{src!get} {
    let _: Text ≔ src!get(key)
    src!get(key)
}
```

`gather` の利用者が `scan.spec.wh` だけで数えられるのは `read` の呼び出しである。`fetch` には `get` の回数についての約束がない。逆に、`gather` 自身が余分に `get` を呼ぶ変更は `trace` の検査が拒否した。なお、プラットフォームが見る `host.platform.wh` の `all` にも回数の約束は書かれていない。

### 最初の区切りで返す場合

`until` で検査したい動作を、読んだ位置と出口の両方で書く。ここで `out` はそれまでに集めた文字列の列。キーが尽きたら、もう呼ばず `ret out` で終わる。位置が残るときは、そのキーで一度だけ `next` を呼んで応答を待つ。

| `next` の応答 | `until` の動作 | 次の位置を読むか |
| --- | --- | --- |
| `ret "end"` または `fail "end"` | `ret out` | 読まない |
| `ret "bad"` または `fail "bad"` | `fail out` | 読まない |
| それ以外の文字列 v を渡す `ret` または `fail` | `out ++ [v]` に更新 | 残っていれば読む |
| `ret none` | `ret none` | 読まない |
| `fail none` | `fail none` | 読まない |

この例は取引外で、呼び出しに失敗の詰め替えもない。[仕様07の出口を受け取る順序](../spec/07-evaluation.md#4出口を受け取る順序)に従い、値があれば `let` はその値を受け取る。例えば `fail "end"` でも `value` は `"end"` になり、`until` 自身が `ret out` を選ぶ。`?` はこの例では不在のときだけ元の出口をそのまま渡す。`gather` の方は不在を許さず、`"end"` も `"bad"` も列の要素にする。

**戻り値が同じでも違いが出る例**　キーを `["A", "B"]` とし、両方とも `ret "end"` を返すようにした。

| `until` の一行 | C 側で観測した `next` | アプリの出口 |
| --- | --- | --- |
| `if value = "end" then ret out` | A | `ret []` |
| `if value = "end" then out` | A, B | `ret []` |

下の枝の末尾式は、同じ状態で続行する指示になる。どちらも今の公開宣言に適合する。入力元が一件ずつ消費する仕組みなら、後者では次の処理が読むはずの一件まで消費したことになる。ここで調べたのは、この関数自身が次を呼ばないという保証までである。[仕様09の外部状態の規則](../spec/09-effects.md#4外部状態について使える保証)により、他の利用者が入力元を変更しないとは仮定できない。

## 3　どこで検査できたか

### 固定した wheel1 での公開契約の検査

[検証スクリプト](check_fold_effects.py)が第1節の五つのソースを読み、`fold` の構文木がこの例の形をしていることを確認する。`gather` について、次の二通りの再帰に展開してから同じ `trace` を調べた。

| 展開 | wheel1 の判定 |
| --- | --- |
| 先頭で `read` を呼んでから、先頭を除いた列に対して再帰し、`[value] ++ rest` を返す | 受理 |
| 非公開関数に添字と出力列を渡し、`i + 1` と `out ++ [value]` で末尾再帰する | `contract: trace` で拒否 |

上の実装について、応答の逆順、脱落、重複、最後の呼び出しの省略、余計な呼び出し、応答の並びを保ったまま呼び出し順を逆転、キーを定数に変更、残りのキーを先頭に置換、`read` を直接の `get` で代替、直接の `get` を追加、の十通りをすべて `contract: trace` で拒否した。

下の実装は比較実験に限り `trace` を外して実行した。出力の一致から静的な証明が通ったとは扱わない。**提案**　`fold` のまま、i 番目の直前には「先頭から i 回の応答が順番どおり `out` に入り、それ以外の呼び出しはない」を帰納法の仮定にする。初期値、呼び出す関数と引数、一度受け取った応答を末尾に加える更新、完走時の返却を検査してから、実行には添字で前進する形を使う。今回の wheel1 にこの検査は実装していない。

### 設計側のモデルでの途中終了の検査

`until` では外部操作を直接呼び、応答に不在があり、全件を読む前に帰る場合もある。今の `trace` は関数引数を呼び、値をすべて列に集めて正常終了する形に限られる。

そこで第2節の表を実験用の判定基準とし、[仕様07の評価器](../evaluation.py)で一段を調べた。`out` は分解できない任意の列として置く。この例で応答の文字列を調べる式は二つのリテラルとの等値比較だけなので、表の八通りで分岐を尽くせる。各場合に、現在のキーへの呼び出しが一つであること、続行時の次の状態、途中終了時の出口を照合した。

開始時は空列で、続行時だけ次の位置に進む。従って各段でこの表が成り立てば、どの長さでも区切りを越えて呼ばない。応答が来ない場合の停止は導けない。また、この表は検証者が用意したもので、`scan.spec.wh` から得た情報には含まれない。

`next` を二度呼ぶ、`"end"` で続行する、`"bad"` で正常終了する、という三つの変更は、すべて wheel1 の検査を通り、一段の照合ではすべて不一致になった。展開したプログラムの実行でも違いを確認した。

**設計上の判断案**　`fold` に独自の出口を設けず、現在の `ret`、`fail`、`?` を使う。昇順に一回ずつ評価する対象は反復本体であり、そこに書かれた操作の回数は別に示す必要がある。途中終了までを公開したい場合には、どの呼び出しを数えるか、応答ごとの続行条件、終了時の出口を公開宣言から読めるようにする必要がある。今回の表を新たな言語構文として採用する判断はしていない。

この表を公開宣言から導く検証を[区切りの次を読まないことを公開する案](fold-trace.md)に記す。そちらで試した追加の契約は、第1節には入っていない。

## 4　実行と再現方法

```sh
python3.12 -B wheel/design/proposals/check_fold_effects.py --wheel tmp/wheel/wheel
```

Git の `df3b955` から wheel1 を一時ディレクトリに取り出し、指定した処理系でビルドする。パッチは適用しない。`until` は次の位置に進む枝だけを末尾再帰に展開する。どちらの反復も関数の末尾にあり、途中で抜けた後に飛ばすべき後続の式はこの例にはない。

- wheel1 の `header` で二つの C ヘッダーを作り、`app` と `app --direct` でそれぞれアプリを C に変換する。[プラットフォームのテスト実装](fold-feed.c)と同じ版のアロケーターを Clang の `-std=c23 -O0` でリンクする。C 側は入口を呼ぶたびにアロケーターを用意し、呼び出された操作とキーを記録してから、指定された応答を一つ返す。
- キーは `["B", "A", "A", "C"]` の先頭から 0〜4 件。各位置で応答の種類をすべて組み合わせた。完走版は六種類で 1,555 通り、途中終了版は八種類で 4,681 通り。停止後に読まない応答の違いも入力数に含む。最初の停止位置から算出した呼び出し列・出口・値と両展開、両変換方法で一致した。
- 各組み合わせで別途、キー A, B の五例と、最初の呼び出しの記録を受け取るまで応答を保留する三例を照合した。保留後に文字列を返すと次を読み、途中終了版に `"end"` を返すと B を読まずに終了した。無期限の待機やあらゆる並行実行を調べたものではない。
- 誤りを入れた実装の実行は先頭と残りに分ける展開と `app` で行った。取引内の失敗伝播、一般の `fold` の変換、性能はこの実験の対象外。
