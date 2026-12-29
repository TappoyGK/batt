# 仕様と wheel1 の照合

[言語の仕様と計画](roadmap.md)　[処理系の例と結果](../wheel1/features.md)　[実装の記録](../wheel1/implementation.md)

## 実装に反映する差分

`4f3f7ac` を基点とする作業ツリーで調べた。ここでいう一致は、次のコマンドの入力で観測した結果に限る。

| 判定 | 仕様と実装の差 |
| --- | --- |
| 実装者が決めていた形を仕様に採用 | [C 境界仕様](spec/c-interface.md)に `Wheel_Int`、範囲付き整数の型の選び方、列、位置による写像、アプリが選ぶ不透明な型、違反時の標準エラーと `abort` を明記 |
| 整数の例外を訂正 | `uint8_t` などに収まる部分型を直接書くと `Wheel_Int` になる。型名の有無で変えない。符号付き 64 ビットの下限は `−9223372036854775808`。処理系内部の下限 `−9223090561878065152` を C の幅の判定に使わない。変更時はヘッダーを作り直し、利用側と提供側を一緒に再ビルドする |
| C での形を追加 | `Char`、集合、一般の写像、組、個体、再帰型は[第3〜6節](spec/c-interface.md#3数と文字)の形にする。ヘッダーだけでなく、両方向の変換、違反、寿命も実装する |
| 停止の自動判定を追加 | [第13章](13-proofs.md#自然数を減らす場合と添字を進める場合)の自然数と添字を処理系の候補に加える。作者が帰納法を書いた証明が通るだけではこの二例を満たさない |
| 初版の対象外 | C と直接共有する関数値、有限個の具体化で配置できない公開型、`.tx.wh` の接続。Wheel 内部の関数値や、通常のエフェクトの実装は対象に含む |

### 再現方法

```sh
python3 -B wheel/design/check_c_interface.py --compiler tmp/wheel/wheel
python3 -B wheel/design/check_termination.py --compiler tmp/wheel/wheel
python3 -B wheel/design/check_coverage.py
```

- C の比較では、実装ファイルのない公開宣言から作ったヘッダーを使う。ファイルの読み取り例は入口と外部操作の宣言が一致。型ごとの比較では、期待する関数ポインタ型への代入を C コンパイラで照合する。33 件中 16 件が一致。未対応は文字 1、集合 2、写像 2、組 1、個体 1、再帰型 2。幅の不一致は直接書いた整数 7 と、別名を付けた 64 ビットの全区間 1。関数値の 2 件は C 接続の制限として断ったことを診断で確かめる。
- 停止の比較は `proof` の手順を `assert true` だけにして、処理系自身が結論を示せるかを調べる。自然数の減少・添字の前進は受理、同じ引数・伸びる列は根拠不足で拒否する。確認した版は 4 件とも `unsupported` を返した。拒否と未対応は区別する。
- 引数なしで前二つを実行すると設計側だけを照合する。C の型宣言例のコンパイルと値のモデルは、処理系による受け渡しの実行試験を代替しない。
- `with` による列の項目 `data[0] ≔ 1` の更新と `(n + 1)↓` も実物の `check` が未対応を返した。[列の更新](spec/07-evaluation.md#列の項目を添字で更新する場合)と[停止を問える式](spec/08-contracts.md#停止を問える式)で判定を定めた。

## 診断から引く判定根拠

照合時の [wheel/wheel1/features.md](../wheel1/features.md) は 103 行の規則に 302 例を置き、301 例が通過、残りは `tx`。例に現れない診断は保存済みの 79 種類に、取引と `after` に関する 3 種類が加わった。下表は再集計した 82 種類と、基点の版にだけあった 2 種類を扱う。`check_coverage.py` は追加した語句の分類漏れと重複を検出する。語句の消滅は検査の成功を意味しない。

- **既定** は既存の仕様に判断基準がある。**明文化** は従来の実装や草案の規則を仕様に移した。**追補** は今回不足していた判断基準を追加した。**範囲外** は接続を要求しない型を含む。
- `unsupported` は処理系がその入力を判定できなかったという結果。根拠が足りずソースを拒否すべき場合、実装を追加すれば通る場合、通常の入力では通らない内部の分岐がある。特に `this type` のような語句は複数の位置で使う。語句から受理・拒否や未実装の件数を逆算しない。
- 必須の証明計算で資源を使い切ったら検査未完了。例えば部分集合を列挙する際の 62 要素という実装上の上限も言語の上限にならない。型の未確認、契約違反、反例、全数検査の完了と区別する。

[01 字句](spec/01-lexical.md)　[02 式](spec/02-expressions.md)　[03 宣言](spec/03-declarations.md)　[04 名前](spec/04-names.md)　[05 型](spec/05-types.md)　[06 演算](spec/06-operations.md)　[07 評価](spec/07-evaluation.md)　[08 契約](spec/08-contracts.md)　[09 作用](spec/09-effects.md)　[10 探索](spec/10-tests.md)　[13 証明](13-proofs.md)　[C 境界](spec/c-interface.md)

### C との接続

| 診断の語句 | 区分 | 仕様 | 判定 |
| --- | --- | --- | --- |
| ` in a function shared with C` | 追補・範囲外 | C 第3–6節 | 前に付く型で判断する。個体や集合を含む表の型は接続する。関数値は接続を拒否する。 |

### 型と式

| 診断の語句 | 区分 | 仕様 | 判定 |
| --- | --- | --- | --- |
| `a call that does not determine a type parameter`<br>`a function that does not determine a type parameter`<br>`a proof used without determining a type parameter`<br>`by with a call whose types are not yet determined` | 既定 | 05 第2節 | 入力から候補を選んだ後で期待型を使える。型引数が最後まで決まらなければ位置を示して拒否。証明の結論から逆算しない。 |
| `so each types for one function` | 追補 | 05 第2節 | 実装が作った具体化の数で拒否しない。際限なく具体化する方式では実装できない場合をソースの型誤りと区別する。 |
| `a check of this type`<br>`a condition of this type`<br>`a condition on a type with parameters`<br>`deciding whether this value belongs to the type`<br>`this type` | 既定 | 05 第4–5節 | 集合への所属、型引数を代入した条件、複合型を成分ごとに調べる。未確認なら安全に実行できる検査だけを残す。 |
| `a computed field of this kind as a type`<br>`a computed field that uses itself in another value`<br>`this computed field`<br>`this field` | 追補 | 05 第4節 | 計算項目の型、参照先、完成のための循環を区別する。同一の綴りだけで別の値の項目を拒否しない。 |
| `a map defined on a whole type` | 追補 | 05 第4節 | 型全体を定義域に取る場合の有限性と網羅を検査する。部分写像と同じ検査だけでは足りない。 |
| `deciding whether these keys are different` | 既定 | 06 写像 | 重複キーは対応する値が等しくても違反。静的に決まらなければ全キーを検査し、順序で一件を選ばない。 |
| `an update of a sequence`<br>`this update` | 追補 | 07 第5節 | 写像には定義域、列には位置の集合で対象を確かめ、全右辺で更新前の値を読む。 |
| `match on this type`<br>`this pattern` | 既定 | 02 第4節・04 第3節・05 第3節 | 枝の中まで対象の型を伝え、大文字のケース、小文字の変数、`_` を区別。誤ったケースや引数の数、不足する枝は拒否。 |
| `this body`<br>`this expression`<br>`this name` | 既定 | 01 第3節・02 第3–4節・04 第3節・07 第3–4節 | 予約語、式の構文、解決した束縛、値を受ける位置を順に検査する。この語句だけでは失敗した規則は特定できない。 |
| `this comprehension` | 既定 | 06 内包・07 第5節 | 列では添字順を保つ。集合、写像、条件と項に外へ出る失敗や作用を許さない。 |

### 関数値と作用

| 診断の語句 | 区分 | 仕様 | 判定 |
| --- | --- | --- | --- |
| `a function as a value here`<br>`a function chosen by this expression`<br>`calling a function from this expression`<br>`calling this function`<br>`this call`<br>`this function type` | 既定 | 05 第2–4節・07 第3節 | 式から得た関数値は到達する各枝で受け手の関数型に照合し、呼ぶ側はその型で引数を調べる。 |
| `a function that keeps this value`<br>`the effects of a function from this expression`<br>`this limit of effects` | 既定 | 09 第2–3節 | 通常の値を捕捉できる。実体の捕捉は拒否。実体を引数として受ける関数型では呼び出しごとに作用上限を置換する。 |
| `deciding whether this function fits the type that receives it`<br>`the trace of a function that is passed` | 既定 | 05 第4節・08 第5節 | 関数の代入は入力の広さ、結果・作用・契約・要求される呼び出し列を静的に照合する。試行で代用しない。 |
| `created` | 明文化 | 08 第2節 | `created` は今の呼び出しに属する生成を問う。ほかのスレッドで同時に生まれた個体を含めない。 |
| `a proof that this is not a failure` | 既定 | 09 第4節 | `after` を読む経路で正常終了が必要。`¬failed ⇒ …` の右辺など、そこへ進む条件を使っても確認できなければ拒否。 |
| `a limit variable in tx` | 追補・範囲外 | 09 第3節 | 取引内で関数値を呼ぶなら、作用上限を具体化して同じ取引に収まることを示す。 |
| `tx here` | 範囲外 | 09 第2–3節 | 純粋な位置、別の取引内、開始に必要な実体のない位置での開始は拒否する。 |
| `a proof about the state of an effect`<br>`the state of an effect here` | 既定 | 09 第4節 | 外部状態は契約内でのみ扱う。失敗時に `after` を使えない。実装を読み返す必要がある仮定を置かない。 |
| `result` | 既定 | 08 第2–3節 | 値を渡す出口の `post` でその値を使える。不在の出口や証明自身の結果を仮定しない。 |

### 契約、停止、証明

| 診断の語句 | 区分 | 仕様 | 判定 |
| --- | --- | --- | --- |
| `a call in a contract that is not known to end`<br>`a call in a contract, of a function not declared with failed ⇔ false`<br>`a call in a proof of a function whose contract is not shown`<br>`a call in a proof that does not give a value`<br>`a value that may be absent in a contract`<br>`deciding whether a call keeps the pre of the function` | 既定 | 08 第2–5節 | 契約で値が要る経路に停止、正常、値の存在、安全性の根拠を要求する。`failed ⇔ false` だけで停止は示せず、同じ保証を他の根拠から示すこともできる。 |
| `a call in a proof of a function whose body is not given`<br>`a call in a proof that no public proof of its module gives a value`<br>`a call in a proof that no public proof of its module shows to end`<br>`a proof whose steps are not given`<br>`a proof without steps` | 既定 | 03 第6節・08 第3–4,6節 | 別モジュールでは検査済みの公開結論を使う。提供側で必要な本体や手順が欠けていれば確定できない。 |
| `a call in a proof of a recursive function`<br>`a proof that this recursive call ends` | 追補 | 08 第5節・13 第6節 | 通常の再帰は書ける。停止が必要な箇所では自然数と残りの位置数も自動で試す。値まで要る場合は出口も調べる。 |
| `a proof that a call of this function value ends`<br>`a proof that the call in this pre ends`<br>`↓`<br>`↓ of anything but a call` | 追補 | 08 第3–5節 | 純粋な式と関数値の停止を評価順に調べる。`pre` にあれば呼び出し側で示す。実行時に試せばよいとはしない。 |
| `? in a call in a proof`<br>`leaving a function in a proof`<br>`this body in a proof` | 追補 | 03 第6節・07 第4節・08 第3節 | 証明手順自体に出口はない。証明から呼ぶ関数の本体では `?` や途中の返却も実際の出口に従って扱う。 |
| `a proof given with by that uses the function it is given in`<br>`a proof that uses itself for a case not shown to be smaller` | 既定 | 08 第3節 | 同じ結論の循環を拒否。同一モジュールで整礎な減少を示せる場合だけ帰納に使える。 |
| `by in a proof`<br>`by with a call of a function value`<br>`by with this call`<br>`comparing this pre with the conclusion of a proof`<br>`this proof given with by` | 追補 | 08 第4節 | 証明の中や関数値でも `by` の結論と選択後の `pre` を照合する。一致しなければ必要な命題と得た結論を示す。 |
| `a proof about every value of a type`<br>`a proof that needs more than this to show the next condition`<br>`this proof`<br>`this step of a proof` | 既定 | 03 第6節・08 第3,5節 | 任意の値について前提から示すか、許される全域を覆う。証明の手順や結論に残った未確認は拒否。資源不足は検査未完了。 |
| `a proof that the calls of this trace end`<br>`a proof that this function makes the calls of its trace`<br>`a proof that this is the sequence of the results of the trace`<br>`a trace of a function that calls another function`<br>`a trace of a function that does more than its calls`<br>`this trace` | 既定 | 03 第4節・13 第6節 | `trace` の順、回数、応答、結果との対応を調べる。補助関数の呼び出しも保証から同じ列を示す。無関係な純粋計算の有無を判定基準にしない。 |

### 探索

| 診断の語句 | 区分 | 仕様 | 判定 |
| --- | --- | --- | --- |
| `a search of a function that calls one whose body is not given` | 既定 | 10 第1–3節 | 通常関数の本体が欠ければ実行を完了扱いにしない。外部操作は契約が許す応答ごとに分ける。 |
| `a search with an operation that has type parameters` | 既定 | 03 第3節・10 第1節 | 操作自身には型引数の宣言構文がない。型を具体化した通常関数を探索することとは別。 |

### 以前の一覧にだけある理由

| 診断の語句 | 区分 | 仕様 | 判定 |
| --- | --- | --- | --- |
| `a call in a proof of a function with pre`<br>`a function written in a contract` | 既定 | 08 第3–4節 | `pre` のある関数も、契約に書いた匿名関数も、適用条件と値を得る条件を満たせば使える。 |
