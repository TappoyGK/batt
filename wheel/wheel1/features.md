# 仕様 01〜10 の実装の一覧

仕様の規則ごとに小さい例を置き、今の処理系で動かした結果である。例は [features.py](features.py)、動かして表を書くのは [check_features.py](check_features.py)。状態を手で書かない。

```sh
python3 -B wheel/wheel1/check_features.py tmp/wheel/wheel            # 保存した表と比べる。3 秒ほど
python3 -B wheel/wheel1/check_features.py tmp/wheel/wheel --write    # 表を書き直す
```

- **済み**は、置いた例が全部通ることを表す。例は規則の全部の使い方を尽くさない。受理と拒否の細かい照合は `check_types.py` などが行う。
- **一部**は、通る例と通らない例があることを表す。
- 値を得る例は、生成した C の結果まで比べる。呼び出しのない例は、C を出力できるところまでを見る。
- 表の後には、処理系が未対応と答える理由のうち、例が触れていないものを並べる。推論で示せないだけのものと、通常は出ないものを含む。

<!-- ここから check_features.py が書く -->
規則 94 件のうち、済み 40、一部 20、未実装 34。例は 168 個のうち 88 個が通る。

| 仕様 | 規則 | 状態 | 通る例 | 足りないもの |
| --- | --- | --- | --- | --- |
| [01§3](../design/spec/01-lexical.md) | 名前、予約語、コメント | 済み | 1/1 |  |
| [01§4](../design/spec/01-lexical.md) | 整数、小数の数 | 一部 | 1/2 | `a rational number` |
| [01§5](../design/spec/01-lexical.md) | 文字列とエスケープ | 済み | 1/1 |  |
| [02§1](../design/spec/02-expressions.md) | 改行をまたぐ式 | 済み | 1/1 |  |
| [02§2](../design/spec/02-expressions.md) | 演算子の優先順位 | 済み | 1/1 |  |
| [02§3](../design/spec/02-expressions.md) | 式の中の if | 済み | 1/1 |  |
| [02§3](../design/spec/02-expressions.md) | 枝の中の let | 一部 | 1/2 | `a branch in an expression with more than a value` |
| [02§3](../design/spec/02-expressions.md) | if let | 一部 | 1/3 | `if let in an expression`、`or whose right side may give no value` |
| [02§3](../design/spec/02-expressions.md) | 匿名関数 | 未実装 | 0/2 | `a function type` |
| [02§3](../design/spec/02-expressions.md) | 組 | 一部 | 1/3 | `a tuple` |
| [02§3](../design/spec/02-expressions.md) | match | 済み | 3/3 |  |
| [02§4](../design/spec/02-expressions.md) | 入れ子のパターン | 未実装 | 0/2 | `a pattern inside another` |
| [02§4](../design/spec/02-expressions.md) | 組に対する match | 未実装 | 0/1 | `match on this type` |
| [02§3](../design/spec/02-expressions.md) | 失敗の詰め替え fail { … } | 未実装 | 0/1 | `a failure conversion` |
| [02§3](../design/spec/02-expressions.md) | or | 未実装 | 0/4 | `or in an expression`、`or whose right side may give no value` |
| [03§2](../design/spec/03-declarations.md) | モジュールの分割 | 済み | 1/1 |  |
| [03§2](../design/spec/03-declarations.md) | use と as | 済み | 1/1 |  |
| [03§4](../design/spec/03-declarations.md) | 関数型の仮引数 | 未実装 | 0/2 | `a function type`、`a function as a value` |
| [03§1](../design/spec/03-declarations.md) | 関数を返す関数 | 未実装 | 0/1 | `a function type` |
| [03§4](../design/spec/03-declarations.md) | 部分型 { x ∈ T \| P } | 一部 | 1/2 | `deciding whether this index is one of the sequence` |
| [03§5](../design/spec/03-declarations.md) | 型引数を持つ部分型 | 未実装 | 0/1 | `a condition on a type with parameters` |
| [03§5](../design/spec/03-declarations.md) | 直和型、再帰する直和型 | 済み | 1/1 |  |
| [03§5](../design/spec/03-declarations.md) | 型引数を持つデータ | 一部 | 2/3 | `passing on a case with other type arguments` |
| [03§5](../design/spec/03-declarations.md) | レコードの計算で決まる項目 | 一部 | 1/3 | `this computed field`、`a computed field of a record with type parameters` |
| [03§5](../design/spec/03-declarations.md) | 計算で決まる項目を型に使う | 未実装 | 0/2 | `a computed field of this kind as a type` |
| [03§5](../design/spec/03-declarations.md) | 項目の型が前の項目に依存するレコード | 済み | 1/1 |  |
| [03§5](../design/spec/03-declarations.md) | 項目の条件が前の項目を使うレコード | 未実装 | 0/1 | `a record with a condition` |
| [03§2](../design/spec/03-declarations.md) | entry[…] と impl[…] | 済み | 1/1 |  |
| [04§4](../design/spec/04-names.md) | 引数の型で選ぶ同名の関数 | 済み | 1/1 |  |
| [04§4](../design/spec/04-names.md) | 同名の証明 | 済み | 1/1 |  |
| [04§4](../design/spec/04-names.md) | 同名の関数を値として選ぶ | 未実装 | 0/1 | `a function type` |
| [04§4](../design/spec/04-names.md) | 同名の入口 | 未実装 | 0/1 | `two functions with one name shared with C`（C の出力） |
| [05§2](../design/spec/05-types.md) | 期待型から決まる型引数 | 一部 | 1/2 | `or in an expression` |
| [05§2](../design/spec/05-types.md) | 決まらない型引数を拒否する | 済み | 1/1 |  |
| [05§3](../design/spec/05-types.md) | 引数や演算の中で直接使う呼び出し | 一部 | 1/2 | `a call in an expression, of a function not declared with failed ⇔ false` |
| [05§2](../design/spec/05-types.md) | Eq を要求する型引数 | 済み | 1/1 |  |
| [05§4](../design/spec/05-types.md) | ℕ の所属 | 済み | 1/1 |  |
| [05§4](../design/spec/05-types.md) | 刻み d × ℤ の所属 | 未実装 | 0/4 | `a condition of this type`、`a rational number`、`ℚ in a generated program`（C の出力） |
| [05§4](../design/spec/05-types.md) | 集合を型に使う位置 | 済み | 2/2 |  |
| [05§4](../design/spec/05-types.md) | 写像の所属 S → B、S ⇀ B | 済み | 4/4 |  |
| [05§4](../design/spec/05-types.md) | 組、列、集合の要素の所属 | 一部 | 2/3 | `deciding whether this value belongs to the type` |
| [05§4](../design/spec/05-types.md) | 自分自身を含む型の所属 | 未実装 | 0/1 | `a check of this type` |
| [05§4](../design/spec/05-types.md) | 関数の代入 | 未実装 | 0/1 | `a function type` |
| [05§4](../design/spec/05-types.md) | 型への所属を問う式 | 一部 | 3/5 | `a condition of this type`、`a question about this type` |
| [05§5](../design/spec/05-types.md) | 示せない所属に検査を残す | 一部 | 1/4 | `deciding whether this index is one of the sequence`、`deciding whether this key is in the map`、`deciding whether this is the number of a Char` |
| [05§5](../design/spec/05-types.md) | 到達する反例で拒否する | 一部 | 1/3 | `deciding whether this value belongs to the type`、`deciding whether this index is one of the sequence` |
| [06§2](../design/spec/06-operations.md) | ℤ の四則と比較 | 済み | 1/1 |  |
| [06§2](../design/spec/06-operations.md) | ℚ の計算 | 未実装 | 0/5 | `a rational number` |
| [06§2](../design/spec/06-operations.md) | 値の等値 | 済み | 4/4 |  |
| [06§3](../design/spec/06-operations.md) | 真偽の演算 | 済み | 1/1 |  |
| [06§3](../design/spec/06-operations.md) | 量化 ∀ ∃ | 一部 | 2/4 | `this quantifier` |
| [06§3](../design/spec/06-operations.md) | 契約に書く無限の範囲の量化 | 未実装 | 0/1 | `this quantifier` |
| [06§4](../design/spec/06-operations.md) | 列と文字 | 済み | 3/3 |  |
| [06§4](../design/spec/06-operations.md) | 集合の演算 | 済み | 3/3 |  |
| [06§4](../design/spec/06-operations.md) | 写像の演算 | 一部 | 1/2 | `an operation on maps` |
| [06§4](../design/spec/06-operations.md) | 集合と写像の内包 | 一部 | 3/5 | `a map whose keys are computed` |
| [06§4](../design/spec/06-operations.md) | キーを計算する写像のリテラル | 一部 | 1/2 | `deciding whether these keys are different` |
| [06§4](../design/spec/06-operations.md) | 列の内包 | 済み | 2/2 |  |
| [06§5](../design/spec/06-operations.md) | ∑ と ∏ | 一部 | 2/3 | `∑` |
| [06§5](../design/spec/06-operations.md) | ⋃ と ⋂ | 未実装 | 0/2 | `⋃`、`⋂` |
| [06§6](../design/spec/06-operations.md) | 利用者の + と − | 済み | 1/1 |  |
| [07§2](../design/spec/07-evaluation.md) | ret、fail、none の四つの出口 | 済み | 1/1 |  |
| [07§2](../design/spec/07-evaluation.md) | 束縛の枝から関数を出る | 未実装 | 0/2 | `a branch in an expression with more than a value` |
| [07§4](../design/spec/07-evaluation.md) | ? による返却 | 済み | 2/2 |  |
| [07§4](../design/spec/07-evaluation.md) | 失敗した値を let で受ける | 済み | 1/1 |  |
| [07§5](../design/spec/07-evaluation.md) | with による同時更新 | 済み | 3/3 |  |
| [07§5](../design/spec/07-evaluation.md) | with で一つの項目に二つの定義を書けば拒否する | 未実装 | 0/1 | `two updates of one field` |
| [07§4](../design/spec/07-evaluation.md) | 呼び出し以外を受ける if let | 未実装 | 0/1 | `if let of anything but a call` |
| [08§2](../design/spec/08-contracts.md) | pre | 済み | 2/2 |  |
| [08§2](../design/spec/08-contracts.md) | defined ⇔ と failed ⇔ | 済み | 1/1 |  |
| [08§2](../design/spec/08-contracts.md) | 契約の中の呼び出し | 済み | 2/2 |  |
| [08§2](../design/spec/08-contracts.md) | 型の条件の中の呼び出し | 未実装 | 0/1 | `a call in a condition of a type` |
| [08§5](../design/spec/08-contracts.md) | pre に書く停止の命題 | 未実装 | 0/1 | `↓` |
| [08§3](../design/spec/08-contracts.md) | 証明 proof と assert | 済み | 1/1 |  |
| [08§3](../design/spec/08-contracts.md) | 証明の let、if、match | 済み | 1/1 |  |
| [08§3](../design/spec/08-contracts.md) | 停止の命題 f(x)↓ | 一部 | 1/2 | `a call in a proof of a recursive function` |
| [08§3](../design/spec/08-contracts.md) | 帰納法による証明 | 未実装 | 0/1 | `a proof by induction` |
| [08§4](../design/spec/08-contracts.md) | ほかのモジュールの証明を使う | 済み | 1/1 |  |
| [08§4](../design/spec/08-contracts.md) | by で証明を渡す | 未実装 | 0/1 | `by` |
| [08§5](../design/spec/08-contracts.md) | 関数の trace | 未実装 | 0/1 | `this limit of effects` |
| [09§2](../design/spec/09-effects.md) | 実体の受け渡しと操作 | 済み | 1/1 |  |
| [09§3](../design/spec/09-effects.md) | 許可の上限の検査 | 済み | 1/1 |  |
| [09§2](../design/spec/09-effects.md) | 作用を伴う or、if let、fail { … } | 一部 | 1/3 | `or in an expression`、`a failure conversion` |
| [09§3](../design/spec/09-effects.md) | 個体の生成 fresh | 済み | 2/2 |  |
| [09§3](../design/spec/09-effects.md) | 作用変数 !E | 未実装 | 0/1 | `this limit of effects` |
| [09§3](../design/spec/09-effects.md) | 実体を受け取る関数値 | 未実装 | 0/1 | `a function type` |
| [09§4](../design/spec/09-effects.md) | 外部状態の契約 before、after | 未実装 | 0/1 | `the state of an effect` |
| [09§5](../design/spec/09-effects.md) | 取引 tx（保留） | 未実装 | 0/1 | `tx` |
| [10§1](../design/spec/10-tests.md) | 純粋な関数の探索 | 済み | 1/1 |  |
| [10§1](../design/spec/10-tests.md) | 依存する引数の探索 | 済み | 1/1 |  |
| [10§1](../design/spec/10-tests.md) | 型引数を持つ関数の探索 | 未実装 | 0/1 | `a search of a function with type parameters` |
| [10§1](../design/spec/10-tests.md) | 同名の関数の探索 | 未実装 | 0/1 | `a search of one of several functions with the same name` |
| [10§3](../design/spec/10-tests.md) | 作用を持つ関数の探索 | 未実装 | 0/1 | `a search of a function with effects` |
| [10§3](../design/spec/10-tests.md) | 個体を受け取る関数の探索 | 未実装 | 0/1 | `trying every value of Set[m.P]` |

例が触れていない未対応の理由は 42 種類ある。

- ` in a function shared with C`
- `? in a call in a proof`
- `a call in a contract that is not known to end`
- `a call in a contract, of a function not declared with failed ⇔ false`
- `a call in a proof of a function whose body is not given`
- `a call in a proof of a function whose contract is not shown`
- `a call in a proof of a function with pre`
- `a call in a proof that does not give a value`
- `a call in a proof that no public proof of its module gives a value`
- `a call in a proof that no public proof of its module shows to end`
- `a call that does not determine a type parameter`
- `a call that may fail in a branch before ?`
- `a call without a value in a branch of an expression`
- `a check of a type that contains itself`
- `a computed field that uses a later one`
- `a condition inside a type`
- `a map defined on a whole type`
- `a proof that needs more than this to show the next condition`
- `a proof used without determining a type parameter`
- `a proof whose steps are not given`
- `a proof without steps`
- `a search of a function that calls one whose body is not given`
- `an update of a sequence`
- `created`
- `deciding whether a call keeps the pre of the function`
- `deciding whether the function keeps this`
- `if let of a function that always gives a value`
- `result`
- `so many types for one function`
- `this body`
- `this body in a proof`
- `this call`
- `this comprehension`
- `this expression`
- `this field`
- `this name`
- `this pattern`
- `this proof`
- `this step of a proof`
- `this update`
- `trace`
- `↓ of anything but a call`
