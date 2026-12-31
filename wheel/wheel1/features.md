# 仕様 01〜10 の実装の一覧

仕様の規則ごとに小さい例を置き、今の処理系で動かした結果である。例は [features.py](features.py)、動かして表を書くのは [check_features.py](check_features.py)。状態を手で書かない。

```sh
python3 -B wheel/wheel1/check_features.py tmp/wheel/wheel            # 保存した表と比べる。3 秒ほど
python3 -B wheel/wheel1/check_features.py tmp/wheel/wheel --write    # 表を書き直す
```

- **例は通る**は、置いた例が全部通ることだけを表す。完成の根拠にはならない。受理と拒否の細かい照合は `check_types.py` などが行う。
- **未完成**は、仕様では書けるのに通らない例があることを表す。見つけた不足は、直す前に例としてここに加える。
- 値を得る例は、生成した C の結果まで比べる。呼び出しのない例は、C を出力できるところまでを見る。
- 表の後には、処理系が未対応と答える理由のうち、例が触れていないものを並べる。推論で示せないだけのものと、通常は出ないものを含む。

<!-- ここから check_features.py が書く -->
規則 193 件のうち、通らない例がある未完成の規則は 0 件。残る 193 件は置いた例が通るだけで、完成とは限らない。例は 829 個のうち 829 個が通る。

| 仕様 | 規則 | 状態 | 通る例 | 足りないもの |
| --- | --- | --- | --- | --- |
| [01§3](../design/spec/01-lexical.md) | 名前、予約語、コメント | 例は通る | 1/1 |  |
| [01§4](../design/spec/01-lexical.md) | 整数、小数の数 | 例は通る | 2/2 |  |
| [01§5](../design/spec/01-lexical.md) | 文字列とエスケープ | 例は通る | 1/1 |  |
| [02§1](../design/spec/02-expressions.md) | 改行をまたぐ式 | 例は通る | 1/1 |  |
| [02§2](../design/spec/02-expressions.md) | 演算子の優先順位 | 例は通る | 1/1 |  |
| [02§3](../design/spec/02-expressions.md) | 式の中の if | 例は通る | 1/1 |  |
| [02§3](../design/spec/02-expressions.md) | 枝の中の let | 例は通る | 2/2 |  |
| [02§3](../design/spec/02-expressions.md) | if let | 例は通る | 3/3 |  |
| [02§3](../design/spec/02-expressions.md) | 匿名関数 | 例は通る | 3/3 |  |
| [02§3](../design/spec/02-expressions.md) | 組 | 例は通る | 5/5 |  |
| [02§3](../design/spec/02-expressions.md) | match | 例は通る | 3/3 |  |
| [02§4](../design/spec/02-expressions.md) | 入れ子のパターン | 例は通る | 2/2 |  |
| [02§4](../design/spec/02-expressions.md) | パターンのケース名と変数 | 例は通る | 11/11 |  |
| [03§5](../design/spec/03-declarations.md) | ケース名は大文字で始める | 例は通る | 2/2 |  |
| [04§4](../design/spec/04-names.md) | パターンの変数の使用と重複 | 例は通る | 8/8 |  |
| [02§4](../design/spec/02-expressions.md) | 組に対する match | 例は通る | 1/1 |  |
| [02§3](../design/spec/02-expressions.md) | 失敗の詰め替え fail { … } | 例は通る | 7/7 |  |
| [02§3](../design/spec/02-expressions.md) | or | 例は通る | 6/6 |  |
| [03§2](../design/spec/03-declarations.md) | モジュールの分割 | 例は通る | 1/1 |  |
| [03§2](../design/spec/03-declarations.md) | use と as | 例は通る | 1/1 |  |
| [03§4](../design/spec/03-declarations.md) | 関数型の仮引数 | 例は通る | 2/2 |  |
| [03§1](../design/spec/03-declarations.md) | 関数を返す関数 | 例は通る | 2/2 |  |
| [03§4](../design/spec/03-declarations.md) | 部分型 { x ∈ T \| P } | 例は通る | 13/13 |  |
| [03§5](../design/spec/03-declarations.md) | 型引数を持つ部分型 | 例は通る | 2/2 |  |
| [03§5](../design/spec/03-declarations.md) | 直和型、再帰する直和型 | 例は通る | 1/1 |  |
| [03§5](../design/spec/03-declarations.md) | 型引数を持つデータ | 例は通る | 5/5 |  |
| [08§5](../design/spec/08-contracts.md) | 必ず終わる呼び出しの後の反例 | 例は通る | 9/9 |  |
| [05§3](../design/spec/05-types.md) | 名前の関数を、組み立てた値や選んだ値から取り出して呼ぶ | 例は通る | 5/5 |  |
| [09§3](../design/spec/09-effects.md) | 選んだ関数から作用の上限を決める | 例は通る | 4/4 |  |
| [05§3](../design/spec/05-types.md) | 型の位置に書いた、集合に決まらない式の拒否 | 例は通る | 8/8 |  |
| [08§3](../design/spec/08-contracts.md) | 計算している途中の節を持つ型での関数の受け取りの拒否 | 例は通る | 2/2 |  |
| [08§3](../design/spec/08-contracts.md) | 契約の検査が自分に戻って終わらない関数の拒否 | 例は通る | 8/8 |  |
| [06§3](../design/spec/06-operations.md) | 型から選んだ値についての量化 | 例は通る | 9/9 |  |
| [08§3](../design/spec/08-contracts.md) | 属さない、等しくない、含まれるという結論の証明 | 例は通る | 4/4 |  |
| [03§2](../design/spec/03-declarations.md) | 量化の中で、外側の値を使う匿名関数を渡す | 例は通る | 2/2 |  |
| [05§5](../design/spec/05-types.md) | 型から選んだ値と、組の型への所属 | 例は通る | 6/6 |  |
| [09§2](../design/spec/09-effects.md) | 呼び出しの結果から取り出した関数の呼び出し | 例は通る | 5/5 |  |
| [09§2](../design/spec/09-effects.md) | 値から取り出した関数の、値を渡さないことがあるという約束を見落とさない | 例は通る | 5/5 |  |
| [09§2](../design/spec/09-effects.md) | 外側の値を使う契約の付いた関数を、型引数のある関数へ渡す | 例は通る | 4/4 |  |
| [08§5](../design/spec/08-contracts.md) | 受理した後で、補助関数の本体から成り立つと分かった検査を省くこと。受理するかどうかは変えない | 例は通る | 6/6 |  |
| [05§5](../design/spec/05-types.md) | 型引数へ渡す関数の型が一致しなければ、契約を外した共通の型を作らずに拒否すること | 例は通る | 7/7 |  |
| [08§5](../design/spec/08-contracts.md) | 反復の post の ∀ が、読み終えた要素から示せること | 例は通る | 1/1 |  |
| [08§5](../design/spec/08-contracts.md) | 反復で求めた総和、総乗、個数 | 例は通る | 5/5 |  |
| [08§5](../design/spec/08-contracts.md) | 総和の範囲を一つ広げること | 例は通る | 6/6 |  |
| [02§4](../design/spec/02-expressions.md) | 前の post を、後の post で使うこと | 例は通る | 2/2 |  |
| [08§5](../design/spec/08-contracts.md) | つないだ列を、どちらの列の位置か決まらない番号で読むこと | 例は通る | 4/4 |  |
| [08§5](../design/spec/08-contracts.md) | 途中で抜ける反復が、∀ と ∃ の真偽を返すこと | 例は通る | 3/3 |  |
| [08§5](../design/spec/08-contracts.md) | 最初に見つけた位置を返す反復で、それより前には無いこと | 例は通る | 3/3 |  |
| [05§3](../design/spec/05-types.md) | 型の位置に書いた、総称レコードの値の項目 | 例は通る | 4/4 |  |
| [09§2](../design/spec/09-effects.md) | 値の中の関数型の契約が、型を書いた場所の値を使うこと | 例は通る | 8/8 |  |
| [08§3](../design/spec/08-contracts.md) | 契約が自分の関数を呼ぶ匿名関数の受け取りの拒否 | 例は通る | 1/1 |  |
| [03§5](../design/spec/03-declarations.md) | 集合でない型引数を集合として使う宣言の拒否 | 例は通る | 1/1 |  |
| [03§5](../design/spec/03-declarations.md) | レコードの計算で決まる項目 | 例は通る | 7/7 |  |
| [03§4](../design/spec/03-declarations.md) | 関数型の部分型 | 例は通る | 4/4 |  |
| [03§4](../design/spec/03-declarations.md) | 型引数のある関数を、宣言した関数型の値にする | 例は通る | 3/3 |  |
| [03§5](../design/spec/03-declarations.md) | 枝で選ぶ計算項目の型 | 例は通る | 4/4 |  |
| [03§5](../design/spec/03-declarations.md) | 依存する項目を持つレコードの型引数を狭める | 例は通る | 2/2 |  |
| [03§5](../design/spec/03-declarations.md) | 計算で決まる項目を型に使う | 例は通る | 2/2 |  |
| [03§5](../design/spec/03-declarations.md) | 項目の型が前の項目に依存するレコード | 例は通る | 1/1 |  |
| [03§5](../design/spec/03-declarations.md) | 項目の条件が前の項目を使うレコード | 例は通る | 10/10 |  |
| [03§2](../design/spec/03-declarations.md) | entry[…] と impl[…] | 例は通る | 1/1 |  |
| [04§4](../design/spec/04-names.md) | 引数の型で選ぶ同名の関数 | 例は通る | 1/1 |  |
| [04§3](../design/spec/04-names.md) | 型引数と同じ名前のケースと関数 | 例は通る | 2/2 |  |
| [04§4](../design/spec/04-names.md) | 同名の証明 | 例は通る | 1/1 |  |
| [04§4](../design/spec/04-names.md) | 同名の関数を値として選ぶ | 例は通る | 1/1 |  |
| [03§2](../design/spec/03-declarations.md) | 選んだ関数と、枝の値を使う匿名関数 | 例は通る | 5/5 |  |
| [08§3](../design/spec/08-contracts.md) | 契約の中の匿名関数と、その停止 | 例は通る | 4/4 |  |
| [04§4](../design/spec/04-names.md) | 同名の入口の拒否 | 例は通る | 1/1 |  |
| [05§2](../design/spec/05-types.md) | 期待型から決まる型引数 | 例は通る | 2/2 |  |
| [05§2](../design/spec/05-types.md) | 型引数に残す条件 | 例は通る | 2/2 |  |
| [05§2](../design/spec/05-types.md) | 決まらない型引数を拒否する | 例は通る | 1/1 |  |
| [05§3](../design/spec/05-types.md) | 引数や演算の中で直接使う呼び出し | 例は通る | 5/5 |  |
| [05§2](../design/spec/05-types.md) | Eq を要求する型引数 | 例は通る | 1/1 |  |
| [05§4](../design/spec/05-types.md) | ℕ の所属 | 例は通る | 1/1 |  |
| [05§4](../design/spec/05-types.md) | 型の位置に書いた集合の式 | 例は通る | 16/16 |  |
| [05§4](../design/spec/05-types.md) | 式の中の型に書いた集合 | 例は通る | 18/18 |  |
| [03§2](../design/spec/03-declarations.md) | 契約を検査して受け取る関数の値 | 例は通る | 5/5 |  |
| [03§2](../design/spec/03-declarations.md) | 関数を中に持つ値を、契約を検査して受け取る | 例は通る | 16/16 |  |
| [05§4](../design/spec/05-types.md) | ほかの項目を使う契約を持つ関数の項目 | 例は通る | 9/9 |  |
| [05§4](../design/spec/05-types.md) | 元の型を名前なしで書いた部分型 | 例は通る | 2/2 |  |
| [05§4](../design/spec/05-types.md) | 刻み d × ℤ の所属 | 例は通る | 14/14 |  |
| [06§2](../design/spec/06-operations.md) | 分解能の型 | 例は通る | 11/11 |  |
| [05§4](../design/spec/05-types.md) | 集合を型に使う位置 | 例は通る | 2/2 |  |
| [05§4](../design/spec/05-types.md) | 写像の所属 S → B、S ⇀ B | 例は通る | 4/4 |  |
| [05§4](../design/spec/05-types.md) | 組、列、集合の要素の所属 | 例は通る | 3/3 |  |
| [05§4](../design/spec/05-types.md) | 自分自身を含む型の所属 | 例は通る | 2/2 |  |
| [05§4](../design/spec/05-types.md) | 関数の代入 | 例は通る | 1/1 |  |
| [05§4](../design/spec/05-types.md) | 型への所属を問う式 | 例は通る | 8/8 |  |
| [05§5](../design/spec/05-types.md) | 示せない所属に検査を残す | 例は通る | 5/5 |  |
| [05§5](../design/spec/05-types.md) | 到達する反例で拒否する | 例は通る | 7/7 |  |
| [06§2](../design/spec/06-operations.md) | ℤ の四則と比較 | 例は通る | 1/1 |  |
| [06§2](../design/spec/06-operations.md) | ℚ の計算 | 例は通る | 15/15 |  |
| [06§2](../design/spec/06-operations.md) | 値の等値 | 例は通る | 11/11 |  |
| [06§3](../design/spec/06-operations.md) | 値を挙げられる型の全部についての量化 | 例は通る | 4/4 |  |
| [06§3](../design/spec/06-operations.md) | 真偽の演算 | 例は通る | 1/1 |  |
| [06§3](../design/spec/06-operations.md) | 量化 ∀ ∃ | 例は通る | 7/7 |  |
| [06§3](../design/spec/06-operations.md) | 契約に書く無限の範囲の量化 | 例は通る | 3/3 |  |
| [06§4](../design/spec/06-operations.md) | 列と文字 | 例は通る | 3/3 |  |
| [06§4](../design/spec/06-operations.md) | 集合の演算 | 例は通る | 3/3 |  |
| [06§4](../design/spec/06-operations.md) | 写像の演算 | 例は通る | 6/6 |  |
| [06§4](../design/spec/06-operations.md) | 集合と写像の内包 | 例は通る | 6/6 |  |
| [06§4](../design/spec/06-operations.md) | キーを計算する写像のリテラル | 例は通る | 2/2 |  |
| [06§4](../design/spec/06-operations.md) | 重なるキーの拒否 | 例は通る | 3/3 |  |
| [06§4](../design/spec/06-operations.md) | 列の内包 | 例は通る | 2/2 |  |
| [06§5](../design/spec/06-operations.md) | ∑ と ∏ | 例は通る | 4/4 |  |
| [06§5](../design/spec/06-operations.md) | ⋃ と ⋂ | 例は通る | 5/5 |  |
| [06§6](../design/spec/06-operations.md) | 利用者の + と − | 例は通る | 1/1 |  |
| [07§2](../design/spec/07-evaluation.md) | ret、fail、none の四つの出口 | 例は通る | 1/1 |  |
| [07§2](../design/spec/07-evaluation.md) | 束縛の枝から関数を出る | 例は通る | 2/2 |  |
| [07§4](../design/spec/07-evaluation.md) | ? による返却 | 例は通る | 2/2 |  |
| [07§4](../design/spec/07-evaluation.md) | 失敗した値を let で受ける | 例は通る | 1/1 |  |
| [07§5](../design/spec/07-evaluation.md) | with による同時更新 | 例は通る | 3/3 |  |
| [07§5](../design/spec/07-evaluation.md) | with で一つの項目に二つの定義を書けば拒否する | 例は通る | 1/1 |  |
| [07§4](../design/spec/07-evaluation.md) | 呼び出し以外を受ける if let | 例は通る | 1/1 |  |
| [08§2](../design/spec/08-contracts.md) | pre | 例は通る | 2/2 |  |
| [08§2](../design/spec/08-contracts.md) | defined ⇔ と failed ⇔ | 例は通る | 1/1 |  |
| [08§2](../design/spec/08-contracts.md) | ∧ の右で呼んだ関数の契約から分かることを、後の条件で使う | 例は通る | 4/4 |  |
| [08§2](../design/spec/08-contracts.md) | 契約の中の呼び出し | 例は通る | 2/2 |  |
| [08§2](../design/spec/08-contracts.md) | 型の条件の中の呼び出し | 例は通る | 2/2 |  |
| [08§5](../design/spec/08-contracts.md) | pre に書く停止の命題 | 例は通る | 1/1 |  |
| [08§3](../design/spec/08-contracts.md) | 証明 proof と assert | 例は通る | 1/1 |  |
| [03§6](../design/spec/03-declarations.md) | 手順のない証明 { auto } | 例は通る | 3/3 |  |
| [08§5](../design/spec/08-contracts.md) | 存在、和集合、部分集合の全称から分かること | 例は通る | 7/7 |  |
| [08§5](../design/spec/08-contracts.md) | 一要素の所属で決まる集合の包含と等式 | 例は通る | 2/2 |  |
| [08§3](../design/spec/08-contracts.md) | 証明の let、if、match | 例は通る | 1/1 |  |
| [08§3](../design/spec/08-contracts.md) | 存在を示した値を取る take と、証拠を渡す show | 例は通る | 10/10 |  |
| [08§3](../design/spec/08-contracts.md) | 多項式の恒等式 | 例は通る | 6/6 |  |
| [08§3](../design/spec/08-contracts.md) | ∑ と ∏ の範囲の分割 | 例は通る | 4/4 |  |
| [08§3](../design/spec/08-contracts.md) | 列を順に読む再帰の、書いた列と末尾に足した列 | 例は通る | 3/3 |  |
| [08§3](../design/spec/08-contracts.md) | 型のすべての値についての前提 | 例は通る | 4/4 |  |
| [02§3](../design/spec/02-expressions.md) | 列を順にたどる再帰（提案） | 例は通る | 10/10 |  |
| [03§3](../design/spec/03-declarations.md) | 契約と証明の中の局所 fn の拒否 | 例は通る | 2/2 |  |
| [03§3](../design/spec/03-declarations.md) | 局所 fn | 例は通る | 10/10 |  |
| [08§2](../design/spec/08-contracts.md) | 列を順にたどる再帰の途中で保つ条件（提案） | 例は通る | 4/4 |  |
| [08§3](../design/spec/08-contracts.md) | 列を順にたどる再帰の値についての証明（提案） | 例は通る | 2/2 |  |
| [05§4](../design/spec/05-types.md) | 別の値の同じ計算項目を使う計算項目 | 例は通る | 12/12 |  |
| [08§4](../design/spec/08-contracts.md) | 項目、要素、組をたどる再帰の停止 | 例は通る | 4/4 |  |
| [08§5](../design/spec/08-contracts.md) | 再帰関数の値についての等式の証明 | 例は通る | 2/2 |  |
| [08§5](../design/spec/08-contracts.md) | 別の関数を通して呼び出す関数の trace | 例は通る | 7/7 |  |
| [08§5](../design/spec/08-contracts.md) | 同じ作り方の値が等しければ、部分も等しい | 例は通る | 4/4 |  |
| [08§5](../design/spec/08-contracts.md) | 反復で書いた trace の、引数の式 | 例は通る | 12/12 |  |
| [08§5](../design/spec/08-contracts.md) | trace を持つ関数型への代入 | 例は通る | 2/2 |  |
| [05§2](../design/spec/05-types.md) | 型引数が伸び続ける関数と型の C 出力 | 例は通る | 9/9 |  |
| [08§3](../design/spec/08-contracts.md) | 停止の命題 f(x)↓ | 例は通る | 5/5 |  |
| [07§5](../design/spec/07-evaluation.md) | 列の項目を添字で更新する | 例は通る | 9/9 |  |
| [08§3](../design/spec/08-contracts.md) | 呼び出し以外の式の停止 (n + 1)↓ | 例は通る | 3/3 |  |
| [08§3](../design/spec/08-contracts.md) | 減る自然数と進む添字による停止 | 例は通る | 4/4 |  |
| [05§3](../design/spec/05-types.md) | 型全体を定義域に取る写像 | 例は通る | 5/5 |  |
| [08§3](../design/spec/08-contracts.md) | 帰納法による証明 | 例は通る | 5/5 |  |
| [08§5](../design/spec/08-contracts.md) | 型のすべての値についての全称と、存在の証人 | 例は通る | 9/9 |  |
| [08§3](../design/spec/08-contracts.md) | 証明の中の、失敗や不在のあり得る呼び出し | 例は通る | 6/6 |  |
| [08§5](../design/spec/08-contracts.md) | 書いた列、集合、写像の要素についての量化 | 例は通る | 6/6 |  |
| [08§2](../design/spec/08-contracts.md) | created で、返す個体がどれも新しいと約束する | 例は通る | 2/2 |  |
| [08§5](../design/spec/08-contracts.md) | 自動証明の規則の外にある根拠 | 例は通る | 4/4 |  |
| [08§5](../design/spec/08-contracts.md) | つないだ列の等しさ | 例は通る | 7/7 |  |
| [08§5](../design/spec/08-contracts.md) | 末尾に一つ加えた列の反復 | 例は通る | 8/8 |  |
| [08§4](../design/spec/08-contracts.md) | ほかのモジュールの証明を使う | 例は通る | 1/1 |  |
| [08§4](../design/spec/08-contracts.md) | 関数を受け取る証明を使う | 例は通る | 4/4 |  |
| [08§4](../design/spec/08-contracts.md) | by で証明を渡す | 例は通る | 2/2 |  |
| [08§5](../design/spec/08-contracts.md) | 関数の trace | 例は通る | 1/1 |  |
| [09§2](../design/spec/09-effects.md) | 実体の受け渡しと操作 | 例は通る | 1/1 |  |
| [09§3](../design/spec/09-effects.md) | 許可の上限の検査 | 例は通る | 1/1 |  |
| [09§2](../design/spec/09-effects.md) | 作用を伴う or、if let、fail { … } | 例は通る | 3/3 |  |
| [09§3](../design/spec/09-effects.md) | 個体の生成 fresh | 例は通る | 2/2 |  |
| [09§3](../design/spec/09-effects.md) | 作用変数 !E | 例は通る | 1/1 |  |
| [09§3](../design/spec/09-effects.md) | 実体を受け取る関数値 | 例は通る | 1/1 |  |
| [09§3](../design/spec/09-effects.md) | 列、写像、項目、選ぶ式から取り出した、作用のある関数を呼ぶ | 例は通る | 10/10 |  |
| [09§4](../design/spec/09-effects.md) | 外部状態の契約 before、after | 例は通る | 1/1 |  |
| [09§3](../design/spec/09-effects.md) | 取引を始める関数を値として渡す | 例は通る | 1/1 |  |
| [09§5](../design/spec/09-effects.md) | 取引 tx | 例は通る | 5/5 |  |
| [08§1](../design/spec/08-contracts.md) | 契約の中の、値がないことのある呼び出し | 例は通る | 10/10 |  |
| [08§3](../design/spec/08-contracts.md) | 契約の中の、異常終了しないと示せる呼び出し | 例は通る | 2/2 |  |
| [03§2](../design/spec/03-declarations.md) | 契約に書いた匿名関数の中の failed と defined | 例は通る | 3/3 |  |
| [02§3](../design/spec/02-expressions.md) | 選んだ関数の呼び出し | 例は通る | 2/2 |  |
| [05§3](../design/spec/05-types.md) | 値の中に入れた関数 | 例は通る | 13/13 |  |
| [05§3](../design/spec/05-types.md) | その場で作った関数の集まりを、返す、渡す、項目に入れる | 例は通る | 4/4 |  |
| [03§2](../design/spec/03-declarations.md) | 別の契約の型で受け取る関数の値 | 例は通る | 5/5 |  |
| [08§4](../design/spec/08-contracts.md) | 関数の値の呼び出しに付ける by | 例は通る | 5/5 |  |
| [08§2](../design/spec/08-contracts.md) | 契約で値が決まる関数を、条件や別の契約で使っても、示せることが変わらない | 例は通る | 7/7 |  |
| [08§1](../design/spec/08-contracts.md) | 値がなかった枝では、値について約束したことを使わない | 例は通る | 1/1 |  |
| [05§3](../design/spec/05-types.md) | 読んだ項目の条件は、枝の中で一度使った後も、枝の外と後の枝で使える | 例は通る | 3/3 |  |
| [05§3](../design/spec/05-types.md) | if let と or の左辺の型引数も、受け取る場所に書いた関数型から決める | 例は通る | 8/8 |  |
| [05§2](../design/spec/05-types.md) | 契約の等式は、同じ値だと示せれば比較を求めない。示せなければ、Eq のない型では拒否する | 例は通る | 11/11 |  |
| [05§5](../design/spec/05-types.md) | 反復の後の計算は、どの種類の式の中でも、完走した後の添字を読む | 例は通る | 8/8 |  |
| [05§5](../design/spec/05-types.md) | 途中で終わる反復の先の違反は、そこまで続く入力でだけ反例にする | 例は通る | 6/6 |  |
| [08§1](../design/spec/08-contracts.md) | 異常終了の既定と may fail | 例は通る | 11/11 |  |
| [10§1](../design/spec/10-tests.md) | 純粋な関数の探索 | 例は通る | 1/1 |  |
| [10§1](../design/spec/10-tests.md) | 有理数と刻みの探索 | 例は通る | 2/2 |  |
| [10§1](../design/spec/10-tests.md) | 依存する引数の探索 | 例は通る | 1/1 |  |
| [10§1](../design/spec/10-tests.md) | 型引数を持つ関数の探索 | 例は通る | 1/1 |  |
| [10§1](../design/spec/10-tests.md) | 同名の関数の探索 | 例は通る | 1/1 |  |
| [10§3](../design/spec/10-tests.md) | 作用を持つ関数の探索 | 例は通る | 1/1 |  |
| [10§3](../design/spec/10-tests.md) | 個体を受け取る関数の探索 | 例は通る | 2/2 |  |

例が触れていない未対応の理由は 58 種類ある。

- `) ++ `
- `a call in a contract that is not known to end`
- `a call in a proof of a function whose body is not given`
- `a call in a proof of a function whose contract is not shown`
- `a call in a proof of a recursive function`
- `a call in a proof that does not give a value`
- `a call in a proof that no public proof of its module gives a value`
- `a call in a proof that no public proof of its module shows to end`
- `a call that does not determine a type parameter`
- `a check of this type`
- `a condition of this type`
- `a function as a value here`
- `a function chosen by this expression`
- `a function declared here`
- `a function that does not determine a type parameter`
- `a function that keeps this value`
- `a map from every value of a type whose values cannot be counted`
- `a proof about the state of an effect`
- `a proof given with by that uses the function it is given in`
- `a proof that a call of this function value ends`
- `a proof that needs more than this to show the next condition`
- `a proof that the call in this pre ends`
- `a proof that this is not a failure`
- `a proof that this recursive call ends`
- `a proof that uses itself for a case not shown to be smaller`
- `a proof used without determining a type parameter`
- `a proof without steps`
- `a search of a function that calls one whose body is not given`
- `calling this function`
- `comparing this pre with the conclusion of a proof`
- `created`
- `deciding whether a call keeps the pre of the function`
- `deciding whether these keys are different`
- `deciding whether this value belongs to the type`
- `leaving a function in a proof`
- `match on this type`
- `result`
- `so each types for one function`
- `that this call in a contract does not fail`
- `that this call in a contract gives a value`
- `the state of an effect here`
- `this body`
- `this body in a proof`
- `this call`
- `this computed field`
- `this expression`
- `this field`
- `this function type`
- `this limit of effects`
- `this name`
- `this pattern`
- `this proof`
- `this proof given with by`
- `this step of a proof`
- `this type`
- `this update`
- `tx here`
- `↓`
