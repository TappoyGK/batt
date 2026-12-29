# fold を囲む取引の出口

**設計側の実験。** [反復の提案](declarative-control.md)で `fold` 自身は出口の区切りを作らない。更新を伴う例で次の二つを分けて確かめる。

1. 反復中の `ret` と `?` が囲む `tx` 本体を抜けること。完走時にだけ行う処理まで実行してはならない。
2. 取引参加中の呼び出しから届いた `fail` が、値を束縛する前に伝播すること。こちらは `fold` を使わなくても成立すべき[仕様07の規則](../spec/07-evaluation.md#4出口を受け取る順序)である。

## 1　wheel1 で再現した失敗の見落とし

第2節のパッケージで `scan.wh` だけを次に置き換える。**提案中の構文も再帰も使わない。** `mark` は作業中の台帳に A を記録してから、ここでは `fail "A"` を返す。`seal` は完了印を記録する。

```wheel
on host

impl fn batch(db: book.Book; keys: Seq[Text]): Text or none !{tx(db!mark, db!seal)} {
    tx db as s {
        let _: Text ≔ s!mark("A")?
        s!seal()
    }
}
```

| 処理 | C 側で観測する呼び出し | 入口の出口 | 取引後に公開された記録 |
| --- | --- | --- | --- |
| 仕様が要求する処理 | 開始、A、取り消し | `fail "A"` | なし |
| 固定版 `d6f6287` の実行 | 開始、A、完了印、確定 | `ret "sealed"` | A と完了印 |

`?` は不在を受け取る前に、取引に伴う失敗の伝播を通過する。上の例では値があっても失敗なので、捨てる位置の束縛にも到達しない。固定版がこの例を C に変換した結果では、値の有無を判定しているが、値がある経路では失敗を判定せず次へ進む。その後に成功した `seal` の出口で取引を終えてしまう。`fail none` を与えた場合は取り消された。

## 2　一括記録の例

取引の提供者が `book.tx.wh` と [C の台帳](fold-book.c)を用意する。実験では一件呼ぶたびに対象のキーを作業中の列に追加し、テストで指定した応答を返す。正常な不在でも追加は済んでいる。`seal` は完走を示す `#` を追加して `ret "sealed"` を返す。作業中の列を公開するのは確定時だけである。この記録の意味はテスト用の C 実装に持たせたもので、メソッドの型からは導けない。

プラットフォームは入口を宣言して台帳を渡す。アプリ側の `batch` は `"end"` で正常終了、`"bad"` で異常終了し、どちらも直前の通常の応答を渡す。まだ一件も受け取っていない場合は `"empty"` を渡す。最後まで進んだ場合だけ完了印を書き込む。

### book.tx.wh

```wheel
tx Book {
    fn mark(key: Text): Text or none
        may fail
    fn seal(): Text
}
```

### host.platform.wh

```wheel
use book

entry fn batch(db: book.Book; keys: Seq[Text]): Text or none !{tx(db!mark, db!seal)}
    may fail
```

### main.entry.wh

```wheel
on host
use scan

impl fn batch(db: book.Book; keys: Seq[Text]): Text or none !{tx(db!mark, db!seal)} {
    scan.batch!(db; keys)
}
```

### scan.spec.wh

```wheel
on host

fn batch(db: book.Book; keys: Seq[Text]): Text or none !{tx(db!mark, db!seal)}
    may fail
```

### scan.wh

```wheel
on host

impl fn batch(db: book.Book; keys: Seq[Text]): Text or none !{tx(db!mark, db!seal)} {
    tx db as s {
        let last: Text ≔ fold (prev: Text ≔ "empty") (i ∈ indices(keys)) {
            let value: Text ≔ s!mark(keys[i])?
            if value = "end" then ret prev
            else if value = "bad" then fail prev
            else value
        }
        let _: Text ≔ s!seal()
        last
    }
}
```

## 3　完走時の処理をどこに置くか

`fold` を読めない wheel1 には、設計側のスクリプトが次の `scan.wh` を渡す。この例のための展開である。`run` は開始中の取引を借り、同じ実体を再帰先に渡す。取引の最後の式が `run` なので、どの出口もそのまま取引の出口になる。完了印は入力を使い切った枝に置く。

```wheel
on host

impl fn batch(db: book.Book; keys: Seq[Text]): Text or none !{tx(db!mark, db!seal)} {
    tx db as s { run!(s; keys, 0, "empty") }
}

fn run(s: tx book.Book; keys: Seq[Text], i: ℕ, prev: Text): Text or none !{s!mark, s!seal}
    may fail
{
    if i ∉ indices(keys) then
        let _: Text ≔ s!seal()
        prev
    else
        let value: Text ≔ s!mark(keys[i])?
        if value = "end" then ret prev
        else if value = "bad" then fail prev
        else run!(s; keys, i + 1, value)
}
```

### 反復だけを関数に取り出すと何が変わるか

仮に `run` の空の枝で `prev` だけを返し、`tx` 本体を次のようにする。

```wheel
tx db as s {
    let last: Text ≔ run!(s; keys, 0, "empty")?
    let _: Text ≔ s!seal()
    last
}
```

A に `ret "A"`、B に `ret "end"` が届くと、`run` は `ret "A"` で終わる。この呼び出し側には完走して同じ値を得た場合との区別がつかない。そこで完了印まで書いてしまう。第一の不具合を切り離すため、実際の比較では関数呼び出しとメソッド呼び出しの両方に、失敗の値を変えない詰め替えを明示した。それでもこの差は残る。

**展開時の判断案**　続行なら同じ取引で次の位置へ進む。完走なら `fold` の後の式に進む。それ以外は囲む関数または `tx` 本体の出口へ直接渡す。これを中間表現で別々の行き先として保つ。補助関数への展開では、この例のように完走後の式も一緒に移せる場合がある。開始、確定、取り消しを反復の内側に移してはならない。

### どの更新が残るか

A が `ret "A"` で、まだ B、C が残っている場合を示す。下の表は仕様からの期待値。C の台帳ではキーを追加してから応答する。

| B の応答 | C を呼ぶか | 一括処理の出口 | 確定した記録 |
| --- | --- | --- | --- |
| `ret "B"`（C も正常に文字列を返す） | 呼ぶ | `ret "C"` | `ABC#` |
| `ret "end"` | 呼ばない | `ret "A"` | `AB` |
| `ret "bad"` | 呼ばない | `fail "A"` | なし |
| `ret none` | 呼ばない | `ret none` | `AB` |
| `fail none` | 呼ばない | `fail none` | なし |
| `fail "B"` または `fail "end"` | 呼ばない | その失敗をそのまま渡す | なし |

`ret none` は正常終了である。直前までの記録も取り消したいアプリでは、不在をそのまま `?` で渡すと要求を満たさない。例えば `if let` で値の有無を分け、不在側を `fail none` にする。

一方、一件ずつ `let value: Text ≔ tx db as s { s!mark(keys[i]) }?` で受け、完了印も別の取引で書くと、B の `fail "B"` は B の取引だけを取り消す。取り消し確認後の `?` は取引外にある。文字列を受け取って C に進み、最後に `ret "C"` と `AC#` が残る。これは別のプログラムとして正しい。`!{tx(db!mark, db!seal)}` の上限は両方を許すので、上限から一括処理かどうかを推定できない。

## 4　振込例で必要な型の確認

[提案第3節](declarative-control.md#3提案-2有界順次畳み込み-fold)の `done` の型は `ℕ`。これは反復状態の型である。`fees.transfer` が失敗を渡す先の型は、[囲む関数または取引の出口](../18-transactions.md#呼び出しごとの検査)で決まる。

[公開宣言](../examples/transfer/fees.spec.wh)にある `post failed ⇔ result ≠ ledger.Ok` により、正常時は `ledger.Ok`、失敗時は `ledger.Err(e)` だけが届く。`ledger.Reply` を渡す取引であれば、提案の `let ledger.Ok ≔ fees.transfer!(s; requests[i])?` を使える。失敗はケースの不一致を調べる前に伝播する。この例の `?` が取り消しを決めるわけではない。

一方、完走時に件数を返し、失敗時には失敗した位置を返すという **別の例** では、次のように変換を指定できる。i は 0 始まりで、取り消された後に確定件数としては使えない。ここでは拒否理由を捨てる設計を選んでいる。

```wheel
tx db as s {
    fold (done: ℕ ≔ 0) (i ∈ indices(requests)) {
        let _: ledger.Reply ≔ fees.transfer!(s; requests[i]) fail {
            ledger.Err(_) ↦ i
        }
        done + 1
    }
}
```

`fees.wh` をパッケージに置かず、公開宣言だけを使って上の変形を再帰に展開し、呼び出し側を `check --root many.wh` で調べた。

| 伝播先 | 受け方 | 仕様 | 固定版の判定 |
| --- | --- | --- | --- |
| `ledger.Reply` | `let ledger.Ok ≔ …?` | 受理 | 受理 |
| `ℕ` | `let ledger.Ok ≔ …?` | 拒否 | `type` で拒否 |
| `ℕ` | `let _: ledger.Reply ≔ … fail { ledger.Err(_) ↦ i }` | 受理 | 受理 |
| `ℕ` | `let _: ledger.Reply ≔ …` | 拒否 | **誤って受理** |

最後の行で捨ててよいのは正常時の値だけ。失敗の変換が必要な点は変わらない。ここでは静的判定だけを確認した。銀行の C 実装で振込を実行した結果は含まない。

## 5　再現方法と修正後の合格条件

[検査スクリプト](check_fold_tx.py)は、仕様との食い違いがあれば終了コード 1 を返す。既知の誤確定も検査失敗のまま残す。リポジトリのルートで実行する。

```sh
python3.12 -B wheel/design/proposals/check_fold_tx.py --wheel tmp/wheel/wheel --minimal
python3.12 -B wheel/design/proposals/check_fold_tx.py --wheel tmp/wheel/wheel
python3.12 -B wheel/design/proposals/check_fold_tx.py --wheel tmp/wheel/wheel --snapshot
```

最初は第1節の四つの出口だけを、二番目は全例を指定された処理系と作業ツリーの C ヘッダー・アロケーターで試す。三番目は指定された処理系を使って Git の `d6f6287` を一時ビルドし、同じ版の C ヘッダーとアロケーターで比較する。修正を判定する場合は二番目を使う。

設計側の [評価器](../evaluation.py)と[取引モデル](../check_transactions.py)が第2節の構文木から期待値を求める。wheel1 には第3節の再帰とその変形を渡す。`header` で取引と入口の C ヘッダーを作り、`app` と `app --direct` のそれぞれでアプリを C に変換し、Clang の `-std=c23 -O0` で台帳とリンクする。

入力は A から順に 0〜4 件。各位置で、キー自身、`"end"`、`"bad"`、不在の四種類をそれぞれ正常・異常で渡す。各入力で開始・操作・確定・取り消しの全順序、入口の出口と値、公開された台帳を照合した。早く止まった後の未使用の応答の違いも入力数に含む。

| 変形 | 各変形に期待される動作と C の不一致 | 一括処理の仕様と C の不一致 |
| --- | --- | --- |
| `batch` 第3節の展開 | 2,004 / 4,681 | 2,004 件。うち 1,015 件で取り消すべき取引を確定 |
| `explicit` 応答を同じ値の失敗に詰め替える | 0 / 4,681 | 0 件 |
| `helper` 反復だけを補助関数に移した例 | 0 / 4,681 | 668 件。途中の正常終了後に完了印を記録 |
| `each` 一件ずつ別の取引にした例 | 0 / 4,681 | 2,925 件。取引の区切りが異なる |

上の結果は両変換方法で同じ。件数は入力を均等に列挙したときの値で、実アプリでの発生率ではない。`explicit` は `s!mark(keys[i]) fail { x ↦ x }?` と明示した対照例である。仕様上、この明示は不要。実行時には `fail none` のときもそのまま伝播する。

### 処理系側で確認すること

固定版 `d6f6287` で経路の違いを確認できる箇所を挙げる。行番号はこの版のもの。

| 箇所 | 確認した処理 |
| --- | --- |
| [wheel/wheel1/meaning.wh](../../wheel1/meaning.wh) 3124 行の `converted` | 明示した詰め替えでは、失敗を除外できなければ `code.ExitFailed` で判定して `code.Leave` で分岐する |
| [wheel/wheel1/meaning.wh](../../wheel1/meaning.wh) 5878 行の `take` と 5889 行の `taking` | 不在の経路では失敗の区別を保つ。値を受け取る経路は `code.Take` に進む |
| [wheel/wheel1/emit.wh](../../wheel1/emit.wh) 635 行の `code.Take` | 不在時の処理を出した後、出口の `.value` を取り出す。第1節の実行用 C にはその前に値のある失敗を伝播する分岐がない |

取引外では値のある失敗を受け取って続行できるため、すべての `code.Take` に無条件で失敗伝播を足すと、今度は一件ずつ取引を終える `each` の挙動を壊す。調べる対象は、取引に参加している呼び出しの出口を通常の受け取りへ渡す前の処理である。

- 取引に参加する呼び出しで、呼び出し先の出口を検査した後、通常の値の束縛・捨て位置・不在判定より先に失敗を扱う。失敗時にはその区切りの出口を検査し、外側の取引に届くまで伝播する。取り消し要求を出すのは取引の境界で一回だけとする。終了した取引を外で受け取る場合とは分ける。
- 値のある失敗を伝播先の型で渡せないときは、捨て位置でも明示した変換が必要。第4節の最終行を静的に拒否する。
- 第1節と `batch` がすべて期待と一致し、ほかの三変形はそれぞれ自分の期待値を保つこと。誤変換の対照例まで一括処理と同じ結果にそろえてはならない。

今回は設計検証と回帰例の作成まで。wheel1 で失敗の検査がどの段階で欠落したかの特定、修正、一般の `fold` の実装、外部資源の排他や障害復旧、取引内で使える `trace` の拡張は含めていない。
