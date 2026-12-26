# 仕様の文とテスト

[spec.md](spec.md) の各文のうち、振る舞いを定めるもの（できる）と禁止するもの（できない）を一覧にし、対応するテストを示す。仕様を変更する PR ではこの表も更新する。

- 「数」はその文が定める項目数である。すべての項目にテストがある場合のみテスト名を記載し、1 つでも欠けていれば「なし」とする。
- `combo:` で始まる名前は `tests/combo` のテストである。`*` はその位置のすべての選択肢を、`{a,b}` は `a` と `b` を表す。
- `checker.test.bt`・`parser.test.bt`・`loader.test.bt` は `modules/batt_lang/` 配下にある。
- `(#番号)` は、未修正の失敗ケースがあり該当イシューで修正予定であることを示す。

全 385 行のうち「なし」は 2 行である。

| 節 | 文 | 種類 | 数 | テスト |
| --- | --- | --- | --- | --- |
| ソースコードの表現 | ソースコードは UTF-8 で符号化された… | できる・できない | 2 | `combo:rules:text_is_utf8`<br>`combo:whole:source_not_utf8` |
| ソースコードの表現 | 大文字と小文字を区別する | できる | 1 | `combo:rules:case_sensitive` |
| ソースコードの表現 | 改行は LF または CR LF である | できる・できない | 3 | `combo:rules:comments`<br>`combo:rules:crlf`<br>parser.test.bt `parser: string and lexer errors` |
| 字句要素 | トークンは入力の先頭から最長一致で切り出す。例えば… | できる | 4 | `combo:rules:longest_match`<br>`combo:rules:longest_match_arrow` |
| 字句要素 | 文字列リテラル…の外では空白および水平タブを無視する | できる | 2 | `combo:rules:tabs` |
| 字句要素 | 空行と、空白・コメントだけの行は無視する。残る各行の末尾に `newline` を 1 個置く | できる | 1 | `combo:rules:blank_lines` |
| 字句要素 | `//` から行末までは行コメントであり… | できる | 1 | `combo:rules:comments` |
| 字句要素 | コメントのみを含む行は空行として扱う | できる | 1 | `combo:rules:comments` |
| 字句要素 | 入力の最終行に改行文字がない場合も同様とする | できる | 1 | `combo:whole:no_newline_at_the_end` |
| 字句要素 | 次のキーワードは…識別子として使用できない | できない | 41 | `combo:rules:keyword_*` |
| 字句要素 | 整数リテラルは 10 進数の並びである | できる | 1 | `combo:rules:int_max` |
| 字句要素 | バイトリテラルは…1 バイトの ASCII 文字またはエスケープ… | できる・できない | 7 | `combo:rules:byte_escapes`<br>`combo:rules:byte_two_chars`<br>`combo:rules:byte_not_ascii`<br>`combo:rules:byte_bad_escape` |
| 字句要素 | 補間を含まないリテラルは静的領域に配置される定数… | できる | 1 | `combo:rules:literal_outlives_arena`<br>`combo:rules:literal_in_the_static_area` |
| 字句要素 | 補間を含む式は現在のアクティブアリーナ上に… | できる | 1 | checker.test.bt `arena_escape_assign`<br>`combo:rules:template_in_the_arena` |
| 字句要素 | （`"..."`）改行は含められない | できない | 1 | parser.test.bt `parser: string and lexer errors` |
| 字句要素 | （`"..."`）エスケープシーケンスと `#{Expression}` … に対応する | できる | 8 | `combo:rules:text_escapes`<br>`combo:rules:interpolate_values` |
| 字句要素 | （補間）`#{` と `}` のあいだに書けるのは、1 つの式である | できない | 1 | `combo:rules:interpolate_two_expressions` |
| 字句要素 | （`"""`）単一行文字列と同じエスケープシーケンスおよび…に対応する | できる | 8 | `combo:rules:multiline_escapes` |
| 字句要素 | （`"""`）単独の `"` や `""` はエスケープ不要である | できる | 2 | tests/lang/strings.test.bt `strings: multiline template and raw` |
| 字句要素 | 開始の `"""` の直後は改行でなければならない | できない | 1 | parser.test.bt `parser: string and lexer errors` |
| 字句要素 | 終了の `"""` は行頭にスペース・水平タブのみを先行させた行に… | できない | 1 | `combo:rules:multiline_template_end_after_text` |
| 字句要素 | 終了行の直前の改行は文字列に含めない（…空文字列） | できる | 2 | `combo:rules:multiline_template_ends` |
| 字句要素 | すべての本文行はその基準インデントで始まらなければならない | できない | 2 | parser.test.bt `parser: string and lexer errors`<br>`combo:rules:multiline_template_short_indent`<br>`combo:rules:multiline_template_tab_indent` |
| 字句要素 | 各非空行から基準インデントを除き、空白だけの行は空行とする | できる | 2 | tests/lang/strings.test.bt `strings: multiline template and raw` |
| 字句要素 | 埋め込まれた `#{Expression}` の評価結果に対しては…行わない | できる | 1 | `combo:rules:multiline_value_keeps_its_indent` |
| 字句要素 | （`'''`）エスケープシーケンスおよび `#{...}` 埋め込みは一切解釈されず… | できる | 4 | tests/lang/strings.test.bt `strings: multiline template and raw` |
| 字句要素 | （`'''`）開始直後の改行必須・…の規則は `"""..."""` と同一 | できる・できない | 5 | parser.test.bt `parser: string and lexer errors`<br>`combo:rules:multiline_raw_end_after_text`<br>`combo:rules:multiline_raw_short_indent`<br>`combo:rules:multiline_raw_ends`<br>`combo:rules:multiline_raw_tab_indent` |
| 字句要素 | `text`、`i64`、`u8`、`bool`、`u8[]`、`mut u8[]` は…そのまま埋め込める | できる | 6 | `combo:rules:interpolate_values` |
| 字句要素 | 構造体型・列挙型は、`to_text()` が定義されていれば埋め込める | できる・できない | 7 | `combo:rules:interpolate_ptr_values`<br>`combo:rules:interpolate_enum`<br>checker.test.bt `interp_no_to_text`<br>`combo:rules:interpolate_enum_without_to_text`<br>`combo:rules:interpolate_updating_to_text`<br>`combo:rules:interpolate_to_text_with_a_parameter`<br>`combo:rules:interpolate_to_text_of_i64` |
| 字句要素 | ポインタ型（`T*` / `mut T*`）は直接埋め込めない | できない | 2 | checker.test.bt `interp_ptr`<br>`combo:rules:interpolate_mut_ptr_without_to_text` |
| 字句要素 | 契約内では文字列補間を使用できない | できない | 3 | `combo:contracts:*:interpolation` |
| 組み込み型 | `bool` の組み込み操作 | できる | 1 | `combo:rules:bool_to_text` |
| 組み込み型 | `u8`（`0` … `255`）の組み込み操作 | できる | 2 | `combo:rules:u8_operations`<br>`combo:rules:u8_max` |
| 組み込み型 | `i64`（`-2^63` … `2^63 - 1`）の組み込み操作 | できる | 2 | `combo:rules:i64_operations`<br>`combo:rules:int_max`<br>`combo:rules:int_min` |
| 組み込み型 | `i64.to_u8()`: 検証時に `0 <= self && self <= 255` を検査する | できない | 2 | `combo:rules:to_u8_too_large`<br>`combo:rules:to_u8_negative` |
| 組み込み型 | `text` の組み込み操作 | できる | 13 | `combo:rules:text_operations`<br>tests/lang/or_none.test.bt `text built-in methods: is_empty, contains, index_of, last_index_of, index_byte, last_index_byte` |
| 組み込み型 | `text.byte`: `0 <= index < self.len()` でなければならない | できない | 2 | `combo:rules:text_byte_end`<br>`combo:rules:text_byte_negative` |
| 組み込み型 | …を除くすべての型には `inspect() -> text` が自動提供される | できる | 6 | `combo:rules:inspect_values`<br>`combo:rules:slice_operations`<br>`combo:types:*` |
| 組み込み型 | エフェクト型および定義モジュール外からの `opaque` / `sealed` 型を除く | できる・できない | 6 | checker.test.bt `inspect_effect`<br>`combo:hidden:*:inspect`<br>`combo:hidden:*:inspect_of_holder`<br>`combo:hidden:*:inspect_of_{fields,payload,refined}` |
| 組み込み型 | `inspect` は…ユーザー定義メソッドとして…定義することはできない | できない | 1 | checker.test.bt `define_inspect` |
| エフェクト型 | エフェクトは…リストの `;` の左側でだけ受け渡す | できない | 1 | `combo:effect_types:pure_parameter:*`<br>`combo:effect_types:right_parameter:*` |
| エフェクト型 | 型は `cli: cli.Cli` のように名前だけを書き、`mut`・`*`・`[]` を付けない | できない | 3 | `combo:rules:effect_parameter_{mut_pointer,pointer,slice}` |
| エフェクト型 | 渡すときも…`#` を付けない | できない | 1 | parser.test.bt `parser: file kind, platform, header, effect, and syntax errors` |
| エフェクト型 | エフェクトの操作は `e~>name(...)` で呼ぶ | できる・できない | 3 | checker.test.bt `effect_op_needs_tilde`<br>checker.test.bt `effect_op_hash_arrow`<br>tests/e2e `run hello` |
| エフェクト型 | エフェクト型は…束縛、フィールド、ペイロード、要素、戻り値の型にできない | できない | 5 | `combo:effect_types:{local,field,payload,result}:*` |
| 構造体型・列挙型 | フィールドの型にエフェクト型…は指定できない | できない | 2 | `combo:effect_types:field:*` |
| 構造体型・列挙型 | ポインタ型またはスライス型を介した自己参照・相互参照を行える | できる | 8 | `combo:rules:struct_refers_to_itself`<br>`combo:rules:types_refer_to_each_other` |
| 構造体型・列挙型 | ポインタ・スライスを介さない値型の循環定義は… | できない | 2 | `combo:rules:struct_contains_itself`<br>`combo:rules:enum_contains_itself`<br>`combo:rules:cycle_of_struct_and_enum`<br>`combo:rules:cycle_through_refined` |
| 構造体型・列挙型 | すべてのバリアントに 32 ビット符号付き整数（`0` … `2147483647`）… | できる・できない | 3 | `combo:rules:int_enum_max`<br>`combo:rules:int_enum_too_large`<br>`combo:rules:int_enum_negative` |
| 構造体型・列挙型 | 各バリアントが任意で 1 個のペイロード値を持てる | できる・できない | 3 | `combo:types:*:value:*`<br>`combo:rules:two_payloads` |
| 構造体型・列挙型 | ペイロード型にエフェクト型…は指定できない | できない | 2 | `combo:effect_types:payload:*` |
| 構造体型・列挙型 | 整数値指定を持つバリアントと持たないバリアントを混在させることはできない | できない | 2 | `combo:rules:mixed_variants`<br>`combo:rules:mixed_payload_and_value` |
| 精緻型 | 精緻型の値は、その基底型と同じ演算や操作にそのまま使用できる | できる | 3 | `combo:operators:*:refined`<br>`combo:rules:refined_pointer_operations`<br>`combo:patterns:*:*:refined:*` |
| 精緻型 | 値が精緻型を期待する位置へ渡されるとき…検査する | できない | 10 | `combo:checked:*`<br>`combo:whole:operation_unused_refined_parameter`<br>`combo:rules:where_builds_another_refined`<br>`combo:refined:*` |
| 精緻型 | プラットフォームから精緻型の値を受け取るとき（操作の戻り値および入口関数の実引数）も…検査する | できない | 3 | `combo:whole:operation_refined_result`<br>`combo:whole:entry_refined_parameter`<br>`combo:whole:entry_unused_refined_parameter` |
| 精緻型 | 入口関数以外の仮引数として精緻型の値を受け取るとき…仮定する（呼び出し側で検査済みであるため） | できる | 1 | `combo:checked:argument:*` |
| 関数型 | …の間では、構造的互換によって相互に代入・受け渡しできる | できる・できない | 5 | `combo:conversions:fnshape:*`<br>`combo:rules:fnshape_effect_differs`<br>`combo:rules:fnshape_or_none_differs`<br>checker.test.bt `fnshape_sig_mismatch`<br>`combo:rules:fnshape_effect_type_differs`<br>`combo:rules:fnshape_from_module`<br>`combo:rules:anon_fn_in_place` |
| 関数型 | 仮引数名の違いは問わない | できる | 1 | `combo:rules:fnshape_names_differ` |
| 関数型 | エフェクト仮引数を持つ関数型は、プラットフォーム宣言を持つファイルでのみ宣言・名前参照・呼び出しができる。純粋なパラメータ付きモジュールへ型引数として渡すことはできる | できる・できない | 3 | `combo:rules:effect_fnshape_in_pure_header`<br>`combo:rules:effect_fnshape_in_pure_source`<br>`combo:whole:effect_function_in_pure_container` |
| 関数型 | `arena fn` から返すときもコピーしない | できる | 1 | `combo:rules:fn_value_from_arena_fn` |
| 関数型 | （関数値の）`.inspect()` は `"<fn>"` を返す | できる | 1 | `combo:rules:inspect_values` |
| ポインタ型・スライス型 | `T*`: 参照先の更新（`*p = ...` や `p->#op(...)`）はできない | できない | 2 | `combo:writes:ptr:*`<br>`combo:writes:deref:*` |
| ポインタ型・スライス型 | `mut T*`: …その対象を更新できる | できる | 1 | `combo:writes:mut_ptr:*`<br>`combo:writes:mut_deref:*` |
| ポインタ型・スライス型 | `T*` と `mut T*` は異なる型である | できない | 1 | `combo:conversions:ptr:mut_ptr:*` |
| ポインタ型・スライス型 | エフェクト型へのポインタ型は書けない | できない | 2 | `combo:rules:effect_parameter_pointer`<br>`combo:rules:effect_parameter_mut_pointer` |
| ポインタ型・スライス型 | `T[]`: 要素の書き換えや `#push` はできない | できない | 2 | `combo:writes:slice:*` |
| ポインタ型・スライス型 | `mut T[]`: 要素の書き換えおよび固定容量内での追加ができる | できる | 2 | `combo:writes:mut_slice:*` |
| ポインタ型・スライス型 | `mut T[]` から `T[]` への暗黙変換が可能である | できる・できない | 2 | `combo:conversions:mut_slice:slice:*`<br>`combo:conversions:slice:mut_slice:*` |
| ポインタ型・スライス型 | 同じスライスを参照し合い、…`T[]` からも一貫して観測される | できる | 2 | tests/lang/slice_cap.test.bt `slice_cap: pointer semantics across mut and ro aliases and function calls` |
| ポインタ型・スライス型 | エフェクト型をスライスの要素型にすることはできない | できない | 1 | `combo:rules:effect_parameter_slice`<br>`combo:rules:slice_of_effect_fill`<br>`combo:rules:{slice_of_effect_list,slice_of_effect_in_for}`<br>`combo:effect_types:{local,field}:cli.Cli[]` |
| ポインタ型・スライス型 | スライスの組み込み操作 `len`・`cap`・`is_empty`・`first`・`last` | できる | 5 | `combo:rules:slice_operations`<br>tests/lang/or_none.test.bt `slice built-in methods: is_empty, first, last` |
| ポインタ型・スライス型 | （`first`・`last`）読み取り専用スライスに対しては…読み取り専用ビュー規則 | できない | 2 | `combo:rules:first_of_read_only`<br>`combo:rules:last_of_read_only` |
| ポインタ型・スライス型 | `#push(v: T)`: 末尾に要素 `v` を追加して… | できる | 1 | `combo:rules:slice_operations` |
| ポインタ型・スライス型 | （`#push`）契約内では使用できない | できない | 1 | `combo:rules:push_in_contract` |
| ポインタ型・スライス型 | （`#push`）要素型が `mut` 参照を持つ場合は実引数に `#` を付ける | できない | 1 | checker.test.bt `push_needs_hash` |
| ポインタ型・スライス型 | （`#push`）超過した場合は実行時に異常終了する | できない | 1 | `combo:rules:push_past_cap` |
| ポインタ型・スライス型 | `u8[]` および `mut u8[]` は…`to_text() -> text` を持つ | できる・できない | 3 | `combo:rules:bytes_to_text`<br>`combo:rules:to_text_of_i64_slice`<br>`combo:rules:to_text_of_read_only_bytes` |
| 型の同一性 | 2 つの型は、次のいずれかを満たすときに限り同一である | できる・できない | 3 | `combo:conversions:*` |
| 型の同一性 | 式・引数・戻り値において暗黙の型変換は行わない | できない | 5 | `combo:conversions:*`<br>`combo:rules:mixed_operands_{add,eq,lt}`<br>`combo:rules:assign_other_type`<br>`combo:rules:assign_other_type_to_{element,field_element,field,deref,element_field}` |
| 型の同一性 | 整数リテラルは文脈から…その型として扱い、文脈がない場合は `i64` | できる | 4 | `combo:types:{u8,i64,refined_i64}:value:*`<br>`combo:rules:int_max` |
| 型の同一性 | 値はその型の表現範囲内でなければならない | できない | 2 | `combo:rules:int_too_large`<br>`combo:rules:u8_too_large` |
| 型の同一性 | 精緻型とその基底型（および…精緻型どうし）は…相互に受け渡しできる | できる | 2 | `combo:conversions:{i64,refined,refined_2}:*`<br>`combo:checked:refined_to_refined:*` |
| 型の同一性 | `mut T*` は `T*` を期待する位置へ渡すことができる（逆…は不可） | できる・できない | 2 | `combo:conversions:mut_ptr:ptr:*`<br>`combo:conversions:ptr:mut_ptr:*` |
| 型の同一性 | `mut T[]` は `T[]` を期待する位置へ渡すことができる（逆…は不可） | できる・できない | 2 | `combo:conversions:mut_slice:slice:*`<br>`combo:conversions:slice:mut_slice:*` |
| 型の同一性 | 関数型および関数値は、シグネチャが一致する任意の関数型へ… | できる・できない | 2 | `combo:conversions:{fnshape,same_fnshape,other_fnshape}:*` |
| 型の同一性 | 入口関数のシグネチャ照合では…完全一致を要求する | できない | 4 | `combo:rules:entry_other_result`<br>`combo:rules:entry_other_params`<br>`combo:whole:entry_mut_only_in_the_platform`<br>`combo:whole:entry_mut_only_in_the_source` |
| ブロック・宣言とスコープ | `if`・`else`・`while`・`match` の各本体はそれぞれ独立したブロックを作る | できる | 4 | `combo:rules:bodies_are_blocks` |
| ブロック・宣言とスコープ | 同一ブロック内で同じ識別子を重複して宣言することはできない | できない | 17 | `combo:rules:duplicate_{local,param,function,type,field,variant}`<br>`combo:whole:operation_twice`<br>`combo:whole:type_twice_in_an_effect`<br>`combo:whole:entry_twice`<br>`combo:rules:duplicate_enumerator`<br>`combo:rules:duplicate_type_parameter`<br>`combo:rules:duplicate_loop_variable`<br>`combo:rules:local_named_as_parameter`<br>checker.test.bt `header: function twice`<br>`combo:rules:{type_named_as_function,type_named_as_entry,module_type_named_as_function,private_type_named_as_function}`<br>`combo:rules:type_parameter_named_as_*` |
| ブロック・宣言とスコープ | …の宣言は、宣言の順序にかかわらずソースファイル全体で有効である | できる | 3 | `combo:rules:order_does_not_matter` |
| ブロック・宣言とスコープ | 組み込み型が宣言される（ユニバースブロック） | できない | 4 | `combo:rules:type_named_as_builtin`<br>`combo:rules:type_named_as_{bool,u8,i64}` |
| ブロック・宣言とスコープ | 仮引数のスコープはその関数の本体である | できない | 1 | `combo:rules:parameter_outside_its_function` |
| ブロック・宣言とスコープ | ローカル変数のスコープは `let` 文の直後から…末尾までである | できない | 2 | `combo:rules:local_before_let`<br>`combo:rules:local_after_its_block` |
| ブロック・宣言とスコープ | ローカル変数のスコープは `let` 文の直後から…末尾までである | できる | 27 | `combo:rules:hides_{param,local,loop_variable}_*` |
| ブロック・宣言とスコープ | `match` アームおよび `if let` で束縛されたペイロード変数のスコープは… | できない | 2 | `combo:rules:arm_name_in_other_arm`<br>`combo:rules:if_let_name_in_else` |
| ブロック・宣言とスコープ | 列挙子、構造体フィールドおよび操作の識別子は…型の名前空間に属する | できる | 3 | `combo:rules:members_have_their_own_names`<br>`combo:whole:operation_named_as_a_type` |
| ブランク識別子 | 仮引数名、`let _`、`for`、`match` / `if let` / `let ... else` の束縛名として指定できる | できる・できない | 15 | `combo:rules:blank_everywhere`<br>`combo:rules:for_index_blank`<br>`combo:rules:blank_type_name`<br>`combo:rules:blank_field_name`<br>`combo:whole:blank_operation_name`<br>`combo:rules:blank_{function_name,method_name,variant_name,enumerator_name,module_alias,type_parameter_name}` |
| ブランク識別子 | 名前を束縛せず、式の中で参照することはできない | できない | 5 | `combo:rules:blank_is_not_a_value`<br>`combo:rules:blank_assigned`<br>`combo:rules:blank_field_assigned`<br>`combo:rules:blank_element_assigned`<br>`combo:rules:blank_pointer_field_assigned` |
| ブランク識別子 | 同一ブロック内で `_` を複数回使用しても重複宣言にはならない | できる | 1 | `combo:rules:blank_many_times` |
| ブランク識別子 | `let mut _ = ...` および戻り値のない式に対する `let _ = ...` は… | できない | 2 | checker.test.bt `let_mut_blank`<br>checker.test.bt `let_void_blank` |
| エフェクト型・精緻型・関数型の宣言 | `effect E` は…宣言する（`.effect.bt` のみ） | できる・できない | 6 | `combo:file_kinds:effect:*` |
| エフェクト型・精緻型・関数型の宣言 | `type R = Base where Cond` は…（エフェクトファイル・ヘッダファイル・ソースファイル） | できる | 3 | `combo:file_kinds:refined:*` |
| エフェクト型・精緻型・関数型の宣言 | `Base` は組み込み型、構造体型、列挙型または別の精緻型… | できる | 4 | `combo:refined:*` |
| エフェクト型・精緻型・関数型の宣言 | `fnshape` を精緻型のもとにできない | できない | 1 | `combo:rules:refined_fnshape` |
| エフェクト型・精緻型・関数型の宣言 | （`Base` に）エフェクト型および `opaque` 型は不可 | できない | 2 | `combo:rules:refined_effect`<br>`combo:hidden:*:refined` |
| エフェクト型・精緻型・関数型の宣言 | 基底型をたどって自身へ戻る循環定義は… | できない | 1 | checker.test.bt `a refined type is not based on itself` |
| エフェクト型・精緻型・関数型の宣言 | `Cond` は `bool` 型の純粋式であり、…`self` で参照できる | できる・できない | 6 | `combo:contracts:where:*`<br>`combo:rules:where_calls_*` |
| エフェクト型・精緻型・関数型の宣言 | `fnshape` 宣言は…で記述できる | できる | 5 | `combo:file_kinds:fnshape:*` |
| エフェクト型・精緻型・関数型の宣言 | （`fnshape` の）仮引数名は必須であり… | できない | 1 | `combo:rules:fnshape_without_names` |
| エフェクト型・精緻型・関数型の宣言 | （`fnshape` は）パラメータ化モジュールの型パラメータも参照できる | できる | 1 | tests/lang/fnshape.test.bt `fnshape: named/module/anon fns, structural compat, param module, inspect` |
| エフェクト型・精緻型・関数型の宣言 | `.effect.bt` で宣言した `fnshape` は…C 実装から直接呼び出せる | できる | 2 | tests/e2e `emit effect header fnshape typedef`<br>tests/e2e `effect fnshape callback invoked from C impl` |
| 構造体型・列挙型の宣言 | 構造体型の宣言は…で記述できる | できる | 3 | `combo:file_kinds:struct:*` |
| 構造体型・列挙型の宣言 | 同一構造体内でフィールド名を重複させることはできない | できない | 1 | `combo:rules:duplicate_field` |
| 構造体型・列挙型の宣言 | ヘッダファイルでは…`sealed struct` および `opaque struct` を宣言できる | できる | 4 | `combo:file_kinds:{sealed_struct,opaque_struct}:*` |
| 構造体型・列挙型の宣言 | `opaque` / `sealed` のあとに書けるのは `struct` と `enum` だけである | できない | 2 | `combo:rules:opaque_before_fn`<br>`combo:rules:sealed_before_type` |
| 構造体型・列挙型の宣言 | `sealed struct`: 外部から値型・スライス要素・構造体フィールドとして扱える | できる | 3 | `combo:hidden:sealed_struct:{local,slice,field}` |
| 構造体型・列挙型の宣言 | `sealed struct`: 外部からのフィールド読み書き・リテラル構築・`inspect()` は… | できない | 4 | `combo:hidden:sealed_struct:{read_field,write_field,literal,inspect}` |
| 構造体型・列挙型の宣言 | `opaque struct`: 実装側で必ず `impl struct T` として本体を定義する | できない | 5 | `combo:rules:opaque_without_body`<br>`combo:rules:opaque_body_twice`<br>`combo:rules:opaque_body_without_impl`<br>`combo:rules:impl_on_private_struct`<br>`combo:rules:impl_on_struct_with_body` |
| 構造体型・列挙型の宣言 | `opaque struct`: ポインタ越しにのみ扱え… | できる・できない | 15 | `combo:hidden:opaque_struct:*`<br>`combo:rules:opaque_value_in_header`<br>`combo:rules:opaque_{field,inspect,method,deref,literal}_in_header_contract`<br>`combo:rules:other_opaque_in_header_contract`<br>`combo:rules:opaque_field_in_header_where` |
| 構造体型・列挙型の宣言 | 列挙型も…`sealed enum` および `opaque enum` を宣言できる | できる | 2 | `combo:file_kinds:{sealed_enum,opaque_enum}:*` |
| 構造体型・列挙型の宣言 | `opaque enum`: 実装側で必ず `impl enum E` として本体を定義する | できない | 5 | `combo:rules:opaque_enum_without_body`<br>`combo:rules:opaque_enum_body_twice`<br>`combo:rules:opaque_enum_body_without_impl`<br>`combo:rules:impl_on_private_enum`<br>`combo:rules:impl_on_enum_with_body` |
| 構造体型・列挙型の宣言 | 定義モジュール外からのバリアント構築・分解・`inspect()` は… | できない | 5 | `combo:hidden:{sealed_enum,opaque_enum}:*` |
| 構造体型・列挙型の宣言 | 列挙型の宣言は…で記述できる | できる | 3 | `combo:file_kinds:{int_enum,tagged_enum}:*` |
| 構造体型・列挙型の宣言 | …整数値を割り当て、同一列挙型内で値を重複させることはできない | できない | 3 | `combo:rules:int_enum_too_large`<br>`combo:rules:int_enum_negative`<br>`combo:rules:duplicate_int_value` |
| 構造体型・列挙型の宣言 | タグ付き列挙型では…0 個または 1 個のペイロード型を指定する | できない | 1 | `combo:rules:two_payloads` |
| 関数の宣言・欠損あり戻り値 | `-> Type` を省略した関数は値を返さない | できない | 1 | `combo:rules:nothing_as_a_value` |
| 関数の宣言・欠損あり戻り値 | 関数・メソッド・エフェクト操作・`fnshape`・匿名関数では `-> Type or none`… | できる | 5 | `combo:rules:or_none_everywhere`<br>tests/e2e `Proc~>exec_within in time` |
| 関数の宣言・欠損あり戻り値 | 変数型・フィールド型・仮引数型・ポインタ／スライスの要素型としては記述できない | できない | 5 | `combo:rules:or_none_{local,field,param,pointer_target,slice_element}` |
| 関数の宣言・欠損あり戻り値 | 呼び出し側は戻り値をそのまま式として使うことはできず… | できない | 3 | checker.test.bt `opt_bare_let`<br>checker.test.bt `opt_in_arith`<br>checker.test.bt `opt_ignored_call`<br>`combo:rules:or_none_discarded` |
| 関数の宣言・欠損あり戻り値 | `let [mut] x [: T] = expr else { ... }` | できる・できない | 2 | tests/lang/or_none.test.bt `or none: basic return, let-else, if-let, propagation, delegation`<br>checker.test.bt `opt_else_non_diverging` |
| 関数の宣言・欠損あり戻り値 | `let [mut] x [: T] = expr?` | できる・できない | 2 | tests/lang/or_none.test.bt `or none: basic return, let-else, if-let, propagation, delegation`<br>checker.test.bt `opt_question_non_opt_fn` |
| 関数の宣言・欠損あり戻り値 | `if let x = expr { ... } [else ...]` | できる・できない | 2 | tests/lang/or_none.test.bt `or none: basic return, let-else, if-let, propagation, delegation`<br>checker.test.bt `opt_if_let_non_opt` |
| 関数の宣言・欠損あり戻り値 | `expr or default_expr`: …短絡評価する | できる・できない | 2 | tests/lang/or_none.test.bt `or none: or fallback, chaining, short-circuit, while and &&`<br>checker.test.bt `opt_or_non_opt_lhs` |
| 関数の宣言・欠損あり戻り値 | `return expr`: …末尾委譲としてそのまま返却できる | できる | 1 | tests/lang/or_none.test.bt `or none: basic return, let-else, if-let, propagation, delegation` |
| 関数の宣言・欠損あり戻り値 | `ensures` は値を返す `return expr` 時にのみ検査され… | できる | 2 | tests/lang/or_none.test.bt `or none: fnshape, anon fn, arena fn, ensures skipped on none`<br>tests/lang/or_none.test.bt `or none: ensures checked on value return` |
| 関数の宣言・欠損あり戻り値 | `;` の左側にはエフェクト型のみ指定できる | できない | 1 | checker.test.bt `effect_msg_non_effect_param` |
| 関数の宣言・欠損あり戻り値 | `mut`・`*`・`[]` を付けるとコンパイル時エラーである | できない | 3 | `combo:rules:effect_parameter_{mut,pointer,mut_pointer,slice}` |
| 関数の宣言・欠損あり戻り値 | エフェクト型は戻り値の型にできない | できない | 1 | `combo:effect_types:result:*` |
| 関数の宣言・欠損あり戻り値 | `;` の右側および `;` のない仮引数リストにはエフェクト型を指定できない | できない | 2 | `combo:effect_types:right_parameter:*`<br>`combo:effect_types:pure_parameter:*` |
| 関数の宣言・欠損あり戻り値 | エフェクト仮引数は…1 回以上使用されなければならない | できる・できない | 4 | checker.test.bt `unused_effect`<br>tests/e2e `run hello`<br>`combo:rules:effect_passed_on`<br>`combo:rules:effect_unused_in_anonymous_function` |
| 仮引数の `#` | 型が `mut T*` または `mut T[]` の仮引数は `#` を付けて宣言しなければならない | できない | 4 | `combo:rules:parameter_mut_pointer_without_hash`<br>`combo:rules:parameter_mut_slice_without_hash`<br>`combo:rules:blank_mut_pointer_parameter`<br>`combo:rules:blank_mut_slice_parameter` |
| 仮引数の `#` | 型が unmut の仮引数に `#` を付けると… | できない | 1 | checker.test.bt `hash_on_unmut_param` |
| 仮引数の `#` | 型引数に依存する `#` は、型引数が unmut のとき…除かれる | できる | 2 | tests/e2e `hash_dropped_forward`<br>tests/e2e `dropped_pass_value` |
| 仮引数の `#` | `#` のない `v: T` で `T = mut X*` のときは `X*` として扱う | できる | 17 | `combo:rules:mut_type_argument_without_hash`<br>`combo:rules:anonymous_function_*`<br>`combo:rules:function_value_*` |
| 仮引数の `#` | ブランク識別子 `_` およびエフェクト仮引数には `#` を付けられない | できない | 2 | `combo:rules:hash_on_blank`<br>`combo:rules:hash_on_effect_parameter` |
| 仮引数の `#` | 呼び出し側と仮引数の `#` の有無は一致しなければならない | できない | 2 | checker.test.bt `hash_missing_at_call`<br>checker.test.bt `hash_extra_at_call` |
| 仮引数の `#` | フィールドおよび列挙型のペイロードには `#` を付けない | できない | 2 | `combo:rules:hash_in_struct_literal`<br>`combo:rules:hash_in_payload` |
| 仮引数の `#` | 印のない場所から取り出せるのは unmut な値のみである。読み通しはできる | できる・できない | 2 | checker.test.bt `unmarked_return_copy`<br>checker.test.bt `unmarked_read_through` |
| 仮引数の `#` | `#` のない仮引数へは渡せる | できる | 2 | checker.test.bt `unmarked_pass_direct`<br>checker.test.bt `unmarked_pass_elem` |
| 仮引数の `#` | （印のない場所）非更新メソッドの `self` | できない | 1 | `combo:rules:self_copied_in_plain_method` |
| 仮引数の `#` | オペランド、条件、添字、範囲の端、補間は値の読み取りであり… | できる | 5 | `combo:rules:unmarked_reads`<br>`combo:rules:interpolation_reads_through` |
| 仮引数の `#` | `let`・`return`・`new`・`out[i] =`・`for` などによる複製は… | できない | 5 | `combo:rules:copy_by_{let,return,new,new_elements,store,for}` |
| 仮引数の `#` | `for b* in items` は可 | できる | 1 | checker.test.bt `unmarked_ptr_bind` |
| 仮引数の `#` | 未使用の `#` は…（`fnshape` の値として使う匿名関数にも適用する） | できない | 3 | checker.test.bt `unused_hash_read`<br>checker.test.bt `unused_hash_self`<br>checker.test.bt `unused_hash_anon` |
| 仮引数の `#` | 到達できない所での使用は数えない | できない | 3 | checker.test.bt `unused_hash_after_return`<br>checker.test.bt `unused_hash_after_break`<br>checker.test.bt `unused_hash_after_continue` |
| 仮引数の `#` | （使用）それを通して書き込む | できる・できない | 17 | checker.test.bt `unused_hash_write`<br>checker.test.bt `overwrite`<br>`combo:rules:hash_used_by_element_write`<br>`combo:rules:hides_writable_*`<br>`combo:rules:binds_writable_*`<br>`combo:rules:hash_used_by_a_later_arm`<br>`combo:rules:hash_used_through_new_in_let_else` |
| 仮引数の `#` | （使用）`#` を付けて渡す | できる | 3 | checker.test.bt `unused_hash_pass`<br>checker.test.bt `unused_hash_self_relay`<br>checker.test.bt `place_recv`<br>`combo:rules:hash_used_by_push` |
| 仮引数の `#` | （使用）更新可能な参照として `return` または格納する | できる・できない | 5 | checker.test.bt `unused_hash_return_mut`<br>checker.test.bt `unused_hash_store`<br>checker.test.bt `unused_hash_return_ro`<br>checker.test.bt `direct`<br>checker.test.bt `new_cell` |
| 仮引数の `#` | 総称コードで…`#` が除かれる受け渡しは、使用に含まない | できない | 1 | tests/e2e `hash_some_case_push`<br>tests/e2e `hash_some_case_push_elem` |
| 仮引数の `#` | 自身を直接呼び出して `#` を付けて渡すときは… | できる・できない | 2 | checker.test.bt `direct_sum`<br>checker.test.bt `sum`<br>checker.test.bt `sum_write`<br>checker.test.bt `self_arg` |
| 仮引数の `#` | 他の関数を経由する再帰は追跡せず、渡した時点で使用とみなす | できる | 1 | checker.test.bt `mutual` |
| 仮引数の `#` | 束縛・破棄・読み取り・ローカルな複製への書き込みのみでは使用とみなさない | できない | 4 | checker.test.bt `unused_hash_read`<br>checker.test.bt `unused_hash_wild_payload`<br>checker.test.bt `temp`<br>`combo:rules:hash_unused_local_copy` |
| 仮引数の `#` | ローカル変数はフィールドごと・ペイロードごとに由来を持つ… | できる・できない | 3 | checker.test.bt `unused_hash_field`<br>checker.test.bt `unused_hash_payload`<br>checker.test.bt `unused_hash_replaced`<br>checker.test.bt `unused_hash_field_replaced` |
| 仮引数の `#` | スライスの要素とポインタの参照先は…領域にまとめる | できる | 2 | checker.test.bt `local_region`<br>checker.test.bt `slice_of_bags` |
| 仮引数の `#` | 分岐の合流では…ループは不動点に達するまで繰り返す | できる・できない | 5 | checker.test.bt `unused_hash_branch`<br>checker.test.bt `unused_hash_loop_carried`<br>checker.test.bt `loop_break`<br>checker.test.bt `loop_continue`<br>checker.test.bt `match_return`<br>`combo:rules:hash_used_after_many_rounds` |
| 仮引数の `#` | 条件式の値は評価しない | できる | 1 | checker.test.bt `if_false` |
| 呼び出しごとのアリーナ（`arena fn`） | 戻り値に必要なデータのみを…退避し、子アリーナを解放する | できる | 2 | tests/e2e `arena #{kind}: shared data in results`<br>tests/lang/arena_fn.test.bt `arena fn: graph preservation (cycle, DAG, parent, nested)` |
| 呼び出しごとのアリーナ（`arena fn`） | `arena` は関数・メソッド・匿名関数の定義にのみ記述できる | できる | 3 | tests/lang/arena_fn.test.bt `arena fn: methods, 'return' without a value, and one evaluation`<br>tests/lang/fnshape.test.bt `fnshape: edge cases (local requires, param T=FnShape, mut #, anon arena fn/embed, inferred/mut fn)` |
| 呼び出しごとのアリーナ（`arena fn`） | `impl` と併用するときは `impl arena fn` の順に書く | できる・できない | 2 | `combo:whole:arena_entry`<br>`combo:whole:arena_before_impl` |
| 呼び出しごとのアリーナ（`arena fn`） | `arena` はシグネチャに含まれず、呼び出し方と関数値の型は通常の関数と同じである | できる | 2 | tests/lang/arena_fn.test.bt `arena fn: through function values, and stored by the caller` |
| 呼び出しごとのアリーナ（`arena fn`） | ヘッダ、`entry` 宣言、エフェクト操作の宣言および `fnshape` には記述できない | できない | 4 | parser.test.bt `parser: 'arena' is written on the definition of a function`<br>`combo:file_kinds:arena_function:*` |
| 呼び出しごとのアリーナ（`arena fn`） | 実引数は…呼び出し元のアリーナに確保する。内側に新たな子アリーナを設ける | できる | 3 | tests/lang/arena_fn.test.bt `arena fn: graph preservation (cycle, DAG, parent, nested)`<br>checker.test.bt `arena_nested_result`<br>`combo:rules:arena_argument_in_the_caller` |
| 呼び出しごとのアリーナ（`arena fn`） | 戻り式を 1 回評価し、戻り値を確定する | できる | 1 | tests/lang/arena_fn.test.bt `arena fn: methods, 'return' without a value, and one evaluation` |
| 呼び出しごとのアリーナ（`arena fn`） | 退避後の値を `result` として `ensures` を検査する | できる | 1 | tests/lang/arena_fn.test.bt `arena fn: 'ensures' sees the returned value` |
| 呼び出しごとのアリーナ（`arena fn`） | `return none` および `?` による `none` の伝播では… | できる | 2 | tests/lang/arena_fn.test.bt `arena fn: early returns, '?', and 'or none'` |
| 呼び出しごとのアリーナ（`arena fn`） | ループの `break`・`continue` は…子アリーナを解放しない | できる | 2 | `combo:rules:arena_fn_with_loops` |
| 呼び出しごとのアリーナ（`arena fn`） | 親アリーナおよび静的領域のデータは元の参照を維持する | できる | 2 | tests/lang/arena_fn.test.bt `arena fn: graph preservation (cycle, DAG, parent, nested)`<br>tests/lang/embed.test.bt `embed: text, binary bytes, empty, and arena escape` |
| 呼び出しごとのアリーナ（`arena fn`） | 共有参照・循環参照、重複する部分スライス…は、退避後も同一の対象を指す | できる | 4 | tests/lang/arena_fn.test.bt `arena fn: graph preservation (cycle, DAG, parent, nested)`<br>tests/lang/arena_fn.test.bt `arena fn: overlapping sub-slice aliasing`<br>tests/lang/arena_ref.test.bt `arena_fn_returns_addr_of`<br>tests/e2e `arena #{kind}: shared data in results` |
| 呼び出しごとのアリーナ（`arena fn`） | もとの配列のうち、戻り値から届かない部分は退避しない | できる | 1 | tests/e2e `arena fixed: return a part twice` |
| 呼び出しごとのアリーナ（`arena fn`） | スライスは `cap` を維持し、使用済み要素のみをコピーする（…`return xs[:]`） | できる | 2 | tests/lang/slice_cap.test.bt `slice_cap: arena fn preserves cap and returning xs[:] trims cap` |
| 呼び出しごとのアリーナ（`arena fn`） | 子アリーナ上の参照を含む値を…代入または `#push` すること（はエラー） | できない | 3 | checker.test.bt `arena_store`<br>checker.test.bt `arena_store_self`<br>checker.test.bt `arena_sub_slice_index_escape`<br>checker.test.bt `arena_sub_slice_push_escape` |
| 呼び出しごとのアリーナ（`arena fn`） | 参照を含み得る型への外側の `mut` ポインタ…として渡すこと（はエラー） | できない | 6 | checker.test.bt `arena_pass`<br>checker.test.bt `arena_pass_value`<br>checker.test.bt `arena_method`<br>checker.test.bt `arena_pass_arena_fn`<br>checker.test.bt `arena_sub_slice_call_escape`<br>`combo:rules:arena_integer_only_call` |
| 呼び出しごとのアリーナ（`arena fn`） | （例）外側の Cell へ整数を書き込む、Cell は参照を含まない（は可） | できる | 2 | checker.test.bt `arena_update` |
| 契約 | 関数、入口関数および操作の宣言には…`requires` / `ensures` を記述できる | できる・できない | 6 | `combo:rules:contract_calls_later_function`<br>`combo:rules:header_contract_calls_{later,private}_function`<br>tests/lang/trap.test.bt `trap: requires contract violation`<br>`combo:whole:entry_ensures`<br>`combo:whole:operation_requires`<br>`combo:whole:operation_ensures` |
| 契約 | 契約は呼び出し側から参照できる宣言にのみ記述する。…対応する定義に記述すると、宣言と同一の条件であってもコンパイル時エラーである | できない | 16 | `combo:contracts:on_definition:*` |
| 契約 | 各条件式は `bool` 型でなければならず、純粋式のみ記述できる | できる・できない | 10 | `combo:contracts:{requires,ensures}:*`<br>`combo:rules:effectful_method_in_contract`<br>`combo:rules:inspect_in_header_contracts`<br>`combo:whole:operation_requires_inspect`<br>`combo:rules:inspect_in_requires`<br>`combo:rules:inspect_in_ensures`<br>`combo:rules:inspect_in_where` |
| 契約 | 契約を持つ関数を契約内で関数値として渡せる。渡した関数の契約も検査する | できる | 10 | `combo:contracts:function_value:*` |
| 契約 | `ensures` の式ではその宣言の仮引数に加え、…`result`…を参照できる（本体に同名のローカル変数があっても見えない。精緻型の `where` でも同様） | できる | 17 | `combo:contracts:local_names:*` |
| 契約 | `ensures` の式ではその宣言の仮引数…を参照できる（定義側で `_` または別の仮引数名にしてもよい） | できる | 35 | `combo:contracts:unused_params:*` |
| 契約 | `requires` では仮引数を参照できる。`result` は参照できない | できる・できない | 2 | `combo:contracts:requires:*`<br>`combo:rules:result_in_requires` |
| 契約 | `ensures` では仮引数に加え…`result` を参照できる | できる | 2 | `combo:rules:ensures_sees_params` |
| 契約 | 戻り値のない宣言で `result` を参照すると… | できない | 1 | `combo:rules:result_without_value` |
| 契約 | 契約検査は、既定で実行時に評価される（…`abort()` する） | できない | 2 | tests/lang/trap.test.bt `trap: requires contract violation`<br>tests/e2e `runtime default requires`<br>`combo:rules:requires_position`<br>`combo:rules:ensures_position`<br>`combo:contracts:leaving:*`<br>tests/e2e `ways out of a function: unmet checks` |
| 契約 | `--no-contracts`（契約・精緻型のみ無効化）…で無効化でき | できる | 2 | tests/e2e `runtime --no-contracts skips requires`<br>tests/e2e `runtime --no-contracts skips refined types`<br>tests/e2e `runtime --no-contracts keeps bounds`<br>tests/e2e `ways out of a function: * --no-contracts` |
| 契約 | `--unchecked`（境界・オーバーフロー・ゼロ除算を含む全検査を無効化） | できる | 3 | なし |
| 入口関数の宣言 | 同じ名前とシグネチャを持つ関数をちょうど 1 個定義しなければならない | できない | 5 | `combo:rules:entry_missing`<br>`combo:rules:entry_without_impl`<br>`combo:rules:extra_entry`<br>`combo:rules:entry_other_result`<br>checker.test.bt `impl_on_non_entry`<br>`combo:rules:impl_on_method` |
| 入口関数の宣言 | `impl` のあとに書けるのは `fn`・`arena fn`・`struct`・`enum` だけである | できない | 1 | `combo:rules:impl_before_type` |
| 入口関数の宣言 | `impl fn ...` または `impl arena fn ...` | できる | 2 | `combo:whole:arena_entry`<br>`combo:whole:no_newline_at_the_end` |
| 入口関数の宣言 | `entry` 宣言に記述された契約は…入口関数定義に適用される | できない | 1 | `combo:whole:entry_ensures`<br>`combo:whole:entry_called_by_the_program` |
| 入口関数の宣言 | シグネチャの一致に仮引数名は影響しない | できる | 1 | `combo:whole:other_parameter_names` |
| エフェクト操作・メソッドの宣言 | 操作は、`effect` 型に対してのみ定義でき… | できない | 1 | `combo:whole:operation_of_a_struct`<br>`combo:whole:operation_of_an_undefined_type` |
| エフェクト操作・メソッドの宣言 | `fn T.f` / `fn T.#f` の形では宣言できない | できない | 2 | parser.test.bt `parser: file kind, platform, header, effect, and syntax errors` |
| エフェクト操作・メソッドの宣言 | 対象を `const` なしのポインタで受け取る | できる | 1 | tests/e2e `emit effect package header (op)` |
| エフェクト操作・メソッドの宣言 | 同一モジュールで宣言された構造体型・列挙型に対してメソッドを定義・公開できる | できる・できない | 10 | `combo:file_kinds:method:*`<br>`combo:rules:module_types`<br>`combo:rules:method_on_builtin`<br>`combo:rules:module_private_method`<br>`combo:rules:enum_method`<br>`combo:rules:method_of_enum_value`<br>`combo:rules:method_of_enum_value_in_module`<br>`combo:rules:method_on_refined`<br>`combo:rules:method_on_fnshape`<br>`combo:rules:header_method_on_builtin`<br>`combo:rules:module_method_on_undefined` |
| エフェクト操作・メソッドの宣言 | `#` の有無のみが異なる同名のメソッド、フィールド名と同名のメソッドは宣言できない | できない | 2 | `combo:rules:method_with_and_without_hash`<br>`combo:rules:method_named_as_field` |
| エフェクト操作・メソッドの宣言 | メソッド本体および契約内では、レシーバを `self` で参照する | できる・できない | 3 | `combo:rules:self_outside`<br>`combo:rules:interpolate_ptr_values`<br>`combo:rules:self_in_contract`<br>`combo:rules:self_assigned_outside` |
| エフェクト操作・メソッドの宣言 | 非更新メソッドでは `T*`、更新メソッドでは `mut T*` | できる・できない | 2 | checker.test.bt `unused_hash_self_write`<br>`combo:rules:write_in_plain_method` |
| エフェクト操作・メソッドの宣言 | 宣言と呼び出しで `#` の有無は一致しなければならない | できない | 2 | `combo:rules:update_without_hash`<br>`combo:rules:hash_on_plain_method` |
| エフェクト操作・メソッドの宣言 | レシーバの中を指すポインタを…残す可能性のあるメソッドは、アリーナ上にない値をレシーバにして呼び出せない | できる・できない | 2 | `combo:places:method_*:*`<br>`combo:places:methods_in_a_circle`<br>`combo:places:in_*` |
| 式 | 単項演算子は最も優先順位が高く、二項演算子は…左結合 | できる | 8 | `combo:rules:precedence`<br>`combo:rules:precedence_of_or` |
| 式 | 演算子の表の「対象型」 | できる・できない | 15 | `combo:operators:*`<br>`combo:rules:unit_enum_equality_forms`<br>`combo:rules:payload_enum_equality`<br>`combo:rules:mixed_operands_{add,eq,lt}` |
| 式 | 式の各部分は、書いた順に左から 1 回ずつ評価する（実引数・演算子・`new`・構造体リテラル・文字列テンプレート・添字・部分スライス） | できる | 26 | `combo:order:*:*` |
| 式 | 先に評価した部分の値は、後の部分が…書き換えても変わらない | できる | 14 | `combo:order:changed_*` |
| 式 | 代入文は、代入先の場所、値の順に評価する | できる | 5 | `combo:order:set_*:*` |
| 式 | 構造体リテラルは、フィールドの宣言順ではなく、リテラルに書いた順とする | できる | 2 | `combo:order:{fields,checked_fields}_in_another_order:*` |
| 式 | `&&`・`\|\|`（短絡評価） | できる | 2 | `combo:rules:and_or_stop_early` |
| 式 | `or`（右結合、短絡評価） | できる | 2 | tests/lang/or_none.test.bt `or none: or fallback, chaining, short-circuit, while and &&` |
| 式 | `/` および `%` の右辺は 0 であってはならない | できない | 2 | `combo:rules:division_by_zero`<br>`combo:rules:remainder_by_zero` |
| 式 | （全検査）オーバーフローを検査する | できない | 7 | `combo:rules:overflow_{add,sub,mul,neg,div,u8_add,u8_sub}` |
| アリーナ確保（`new`） | `new expr` は…（エフェクト型・ポインタ型・スライス型は不可） | できる・できない | 4 | `combo:types:*:ptr:*`<br>`combo:types:*:mut_ptr:*`<br>`combo:rules:new_of_pointer`<br>`combo:rules:new_of_slice`<br>`combo:rules:new_of_effect` |
| アリーナ確保（`new`） | `new [e1, e2, ...]` は…（`len == cap`） | できる | 2 | `combo:types:*:slice:*`<br>`combo:types:*:mut_slice:*`<br>`combo:rules:new_list_len_and_cap` |
| アリーナ確保（`new`） | `new [init; len]` は…全要素を `init` で初期化したスライスを返す | できる・できない | 3 | `combo:rules:new_fill`<br>`combo:rules:new_fill_negative`<br>`combo:rules:new_fill_length_not_i64` |
| アリーナ確保（`new`） | `new [; cap]` は…`mut T[]` 型が定まる文脈でのみ使用できる | できる・できない | 4 | tests/lang/slice_cap.test.bt `slice_cap: new [; cap], push, len, cap`<br>tests/lang/slice_cap.test.bt `slice_cap: negative cap traps`<br>checker.test.bt `new_cap_no_type`<br>checker.test.bt `new_cap_ro`<br>`combo:rules:read_between_len_and_cap` |
| アリーナ確保（`new`） | `new []` は…要素型が定まる文脈でのみ使用できる | できる・できない | 2 | `combo:rules:new_empty_slice`<br>`combo:rules:new_empty_without_type` |
| アリーナ確保（`new`） | アリーナ容量を超過した場合は実行時に異常終了し… | できない | 1 | tests/e2e `arena fixed: no room to return the whole twice` |
| ファイル埋め込み（`embed`） | パスは補間を含まない定数文字列リテラルでなければならず… | できない | 1 | `combo:rules:embed_path_with_interpolation` |
| ファイル埋め込み（`embed`） | パッケージのルートからの相対パスとして解決する | できる | 1 | tests/lang/embed.test.bt `embed: text, binary bytes, empty, and arena escape`<br>`combo:whole:embed_from_the_package_root` |
| ファイル埋め込み（`embed`） | 先頭の `/`・`\` および `..` による… | できない | 3 | `combo:rules:embed_path_{slash,backslash,parent}` |
| ファイル埋め込み（`embed`） | `as text` では…不正バイト列はコンパイル時エラー。`as u8[]` は任意 | できる・できない | 2 | tests/e2e `embed invalid utf8 error`<br>tests/lang/embed.test.bt `embed: text, binary bytes, empty, and arena escape` |
| ファイル埋め込み（`embed`） | `as` のあとに書けるのは `text` と `u8[]` だけである | できない | 1 | `combo:rules:embed_as_i64` |
| ファイル埋め込み（`embed`） | 静的領域に配置される定数…（`arena fn` から返すときもコピーしない） | できる | 1 | tests/lang/embed.test.bt `embed: text, binary bytes, empty, and arena escape` |
| 構造体リテラル・選択・呼び出し | すべてのフィールドをちょうど 1 回ずつ指定しなければならない | できない | 3 | `combo:rules:literal_missing_field`<br>`combo:rules:literal_field_twice`<br>`combo:rules:literal_unknown_field` |
| 構造体リテラル・選択・呼び出し | （構造体リテラル）`T` は構造体型でなければならない | できない | 1 | `combo:rules:literal_of_an_enum` |
| 構造体リテラル・選択・呼び出し | ペイロードを持たないバリアントは `T.m`、持つバリアントは `T.m(expr)` | できる・できない | 7 | `combo:rules:inspect_values`<br>`combo:rules:variant_without_its_payload`<br>`combo:rules:variant_with_extra_payload`<br>`combo:rules:unknown_variant`<br>`combo:rules:unknown_enumerator`<br>`combo:rules:variant_with_two_arguments`<br>`combo:rules:variant_with_no_arguments` |
| 構造体リテラル・選択・呼び出し | `x.field`、`p->field` は `(*p).field` と等価 | できる・できない | 6 | `combo:types:struct:*`<br>`combo:rules:dot_on_pointer`<br>`combo:rules:arrow_on_value`<br>`combo:rules:unknown_field`<br>`combo:rules:field_of_pointer_to_i64`<br>`combo:rules:field_of_i64` |
| 構造体リテラル・選択・呼び出し | 読み取り専用の…先から読んだ値では、`mut T*` / `mut T[]` は読み取り専用になり… | できない | 4 | `combo:writes:{ptr,deref,slice}:*`<br>checker.test.bt `match_ro_val_bind_mut_ref_err`<br>checker.test.bt `deep_immutability`<br>`combo:rules:copy_of_read_only_element`<br>`combo:rules:copy_of_read_only_field` |
| 構造体リテラル・選択・呼び出し | 構造体自体を値として抜き出さずに…直結する式は許可される | できる | 4 | tests/lang/arena_ref.test.bt `chained_ro_access_on_slice_and_ptr` |
| 構造体リテラル・選択・呼び出し | `x.f` は値、`p->f` はポインタに使う（ポインタのメソッドを `.` では呼べない） | できない | 1 | `combo:rules:method_by_dot_on_pointer` |
| 構造体リテラル・選択・呼び出し | `x.#f` では `x` が更新可能でなければならない | できない | 1 | `combo:rules:update_through_let`<br>`combo:writes:*:method_on_field` |
| 構造体リテラル・選択・呼び出し | `p->#f` は `mut T*` にのみ適用でき… | できない | 1 | `combo:writes:*:method_on_ptr` |
| 構造体リテラル・選択・呼び出し | （`p->#f`・`p->f`）スライスに `->` は使えない | できない | 1 | `combo:rules:arrow_on_slice` |
| 構造体リテラル・選択・呼び出し | `~>` の直後には呼び出しが続かなければならない | できない | 2 | checker.test.bt `tilde_without_call`<br>`combo:rules:assign_to_tilde` |
| 構造体リテラル・選択・呼び出し | 操作を `.` / `->` で呼ぶこと、エフェクト型以外に `~>` を使うことは… | できない | 3 | checker.test.bt `effect_msg_dot_call`<br>checker.test.bt `effect_op_needs_tilde`<br>checker.test.bt `tilde_on_struct` |
| 構造体リテラル・選択・呼び出し | `p->#f()` において…`p` 自身の参照先は変わらない | できる | 1 | `combo:rules:update_keeps_the_pointer` |
| 構造体リテラル・選択・呼び出し | 呼び出しは関数、関数値、選択した操作、またはペイロード付き列挙バリアントに… | できる | 7 | `combo:rules:anon_fn_in_place`<br>tests/lang/fnshape.test.bt `fnshape: named/module/anon fns, structural compat, param module, inspect` |
| 構造体リテラル・選択・呼び出し | `;` の有無、実引数の個数と型は…一致しなければならない | できない | 19 | `combo:rules:too_few_arguments`<br>`combo:rules:too_many_arguments`<br>`combo:rules:effect_argument_missing`<br>`combo:rules:effect_argument_extra`<br>`combo:conversions:*:*:argument`<br>`combo:rules:effect_argument_to_pure_function`<br>`combo:rules:effect_arguments_too_many`<br>`combo:rules:effect_argument_of_another_type`<br>`combo:rules:variant_with_another_payload`<br>`combo:rules:slice_{len,cap,is_empty,first,last}_with_argument`<br>`combo:rules:push_without_argument`<br>`combo:rules:push_two_arguments`<br>`combo:rules:push_another_type`<br>`combo:rules:bytes_to_text_with_argument`<br>`combo:rules:inspect_with_argument`<br>`combo:rules:slice_inspect_with_argument` |
| 構造体リテラル・選択・呼び出し | 戻り値のない呼び出しは値が必要な位置に記述できない | できない | 2 | `combo:rules:nothing_as_a_value`<br>`combo:rules:interpolate_nothing` |
| 匿名関数 | 匿名関数本体は外側のローカル変数や `self` を参照できない | できない | 2 | checker.test.bt `anon_fn_no_capture_var`<br>checker.test.bt `anon_fn_no_capture_self`<br>`combo:rules:anon_fn_sees_parameter` |
| 匿名関数 | すべての実行経路が `return` で終端しなければならない | できない | 1 | `combo:rules:anon_fn_must_return` |
| 匿名関数 | `#` を付けて宣言された仮引数に対応する実引数には `#` を付けなければならない | できない | 1 | checker.test.bt `hash_missing_at_call` |
| 匿名関数 | `#` のない仮引数に対応する実引数に `#` を付けると… | できない | 2 | checker.test.bt `hash_extra_at_call`<br>`combo:rules:push_with_needless_hash` |
| 匿名関数 | エフェクト実引数には `#` を付けない | できない | 1 | parser.test.bt `parser: file kind, platform, header, effect, and syntax errors` |
| 添字アクセスと部分スライス | `a[i]`: 検証時に `0 <= i && i < a.len()` を検査する | できない | 2 | `combo:rules:index_end`<br>`combo:rules:index_negative`<br>`combo:rules:store_end`<br>`combo:rules:store_negative` |
| 添字アクセスと部分スライス | （`a[i]`）スライス型の式 `a` と `i64` 型の式 `i` に対し | できない | 3 | `combo:rules:index_not_i64`<br>`combo:rules:index_i64`<br>`combo:rules:index_text` |
| 添字アクセスと部分スライス | `a[s:e]`・`a[:e]`・`a[s:]`・`a[:]` は… | できる・できない | 9 | `combo:rules:slice_parts`<br>`combo:rules:text_parts`<br>`combo:rules:{slice,text}_part_contents`<br>`combo:rules:part_of_i64` |
| 添字アクセスと部分スライス | `s`・`e` は `i64` 型でなければならず | できない | 2 | `combo:rules:part_start_not_i64`<br>`combo:rules:part_end_not_i64` |
| 添字アクセスと部分スライス | 検証時に `0 <= s && s <= e && e <= a.len()` を検査する | できない | 6 | `combo:rules:{slice,text}_part_{past_end,reversed,negative}` |
| 添字アクセスと部分スライス | 要素領域は元スライスと共有しつつ確保量を `cap == e - s` に固定する | できる・できない | 2 | `combo:rules:sub_slice_shares`<br>tests/lang/slice_cap.test.bt `slice_cap: sub-slice push cannot overwrite parent tail` |
| 添字アクセスと部分スライス | スライスに対する部分スライスは契約内では使用できない（`text` は使用可能） | できる・できない | 6 | `combo:contracts:*:sub_slice`<br>`combo:contracts:*:text_sub` |
| 単項演算子 | `*p`: …ポインタ型以外の式に `*` は適用できない | できる・できない | 2 | `combo:rules:deref_of_value`<br>`combo:writes:{deref,mut_deref}:*` |
| 単項演算子 | `&e`: アリーナ上の参照先にのみ適用でき… | できる | 3 | tests/lang/arena_ref.test.bt `addr_of_arena_places_ro_and_mut`<br>`combo:rules:address_of_deref` |
| 単項演算子 | （`&e`）ローカル変数・仮引数や一時値には適用できず… | できない | 4 | checker.test.bt `addr_of_local_var_err`<br>`combo:rules:address_of_call`<br>`combo:rules:points_into_param_address_*` |
| 単項演算子 | （`&e`）対象が…（ポインタ・スライス・エフェクト型を除く） | できない | 3 | `combo:rules:address_of_pointer`<br>`combo:rules:address_of_slice`<br>`combo:rules:address_of_effect` |
| 単項演算子 | （`&e`）元の参照先のアリーナ深度を引き継ぐ | できない | 1 | checker.test.bt `arena_addr_of_escape_err` |
| 単項演算子 | `-x`: `i64` でなければならない | できない | 1 | `combo:operators:neg:*` |
| 単項演算子 | `!x`: `bool` でなければならない | できない | 1 | `combo:operators:not:*` |
| 単項演算子 | `*p->f()` は `*(p->f())` を意味する | できる | 1 | `combo:rules:deref_binds_last` |
| 文 | ブロック内の文は記述順に実行される | できる | 1 | `combo:rules:break_and_continue_inner` |
| 文 | 型注釈を省略した場合は初期化式の型から推論する | できる | 1 | `combo:rules:let_without_type` |
| 文 | 型注釈がある場合は初期化式の型と互換でなければならない | できない | 1 | `combo:rules:let_type_differs`<br>`combo:conversions:*:*:let` |
| 文 | `mut` を付けた変数は代入文で値を更新できる | できる・できない | 2 | `combo:writes:{let,let_mut}:whole` |
| 文 | エフェクト型はローカル変数に束縛できない | できない | 1 | `combo:effect_types:local:*` |
| 文 | （`let ... else`）一致した場合はペイロード変数を…束縛する | できる・できない | 3 | `combo:patterns:let_else:*`<br>`combo:rules:let_else_on_i64`<br>`combo:rules:let_else_on_pointer` |
| 文 | （`let ... else`）一致しなかったときは `else` 側を実行する | できる | 1 | tests/lang/control_flow.test.bt `control_flow: let else (block & arm) and if let`<br>`combo:patterns:let_else:*` |
| 文 | （ブロック形式）ブロックは必ず発散しなければならない | できない | 1 | checker.test.bt `let_else_no_diverge` |
| 文 | （分岐腕形式）残りすべてのバリアントを網羅的に記述する | できない | 3 | checker.test.bt `let_else_non_exhaustive`<br>checker.test.bt `let_else_dup`<br>`combo:rules:let_else_arm_twice` |
| 文 | （分岐腕形式）すべての腕が発散しなければならない | できない | 1 | checker.test.bt `let_else_arm_no_diverge` |
| 文 | （`?`）残りの全バリアントを…そのまま `return` する | できる | 1 | tests/lang/let_propagate.test.bt `let_propagate: ?, ? else, cross-enum, unit Ok, int enum, arena fn, anon fn` |
| 文 | （`?`）`else` 分岐腕はアーム形式のみ・`_` 不可 | できない | 2 | checker.test.bt `let_prop_wildcard`<br>parser.test.bt `parser: file kind, platform, header, effect, and syntax errors` |
| 文 | （`?`）同名かつ互換なペイロード型で存在しなければならない | できない | 3 | checker.test.bt `let_prop_missing_variant`<br>checker.test.bt `let_prop_payload_mismatch`<br>`combo:rules:question_missing_enumerator` |
| 文 | （`?`）残りが 0 個、`Ret` が列挙型でない・外部の `sealed`…（外部の `opaque` 列挙型は値で返せないので、書けない） | できない | 3 | checker.test.bt `let_prop_unreachable`<br>checker.test.bt `let_prop_non_enum_ret`<br>checker.test.bt `let_prop_sealed_ret`<br>`combo:rules:question_to_pointer_of_an_enum` |
| 文 | （`?`）読み取り専用の場所から `mut` 参照を持つペイロードを伝播する場合は… | できない | 2 | checker.test.bt `prop_from_read_only_place`<br>`combo:rules:question_mut_payload_of_read_only` |
| 文 | （`?`）`ensures` 事後条件および `arena fn` の退避…が適用される | できる | 2 | tests/lang/trap.test.bt `trap: ensures violation on ? early return`<br>tests/lang/let_propagate.test.bt `let_propagate: ?, ? else, cross-enum, unit Ok, int enum, arena fn, anon fn`<br>tests/lang/arena_fn.test.bt `arena fn: early returns, '?', and 'or none'` |
| 文 | （代入文）`AssignTarget` は更新可能な左辺値でなければならない | できる・できない | 18 | `combo:writes:*`<br>`combo:rules:assign_through_parentheses`<br>`combo:rules:hash_used_through_parentheses`<br>`combo:rules:assign_to_{let,blank,sum}_in_parentheses`<br>`combo:rules:assign_field_of_i64`<br>`combo:rules:assign_field_by_dot_on_pointer`<br>`combo:rules:assign_field_of_field_of_i64`<br>`combo:rules:assign_unknown_field`<br>`combo:rules:assign_to_hash_field`<br>`combo:rules:assign_to_call` |
| 文 | 不変変数・仮引数・読み取り専用…・外の `opaque` / `sealed` 型フィールドへの代入は… | できない | 6 | `combo:writes:{let,param,ptr,slice}:*`<br>`combo:hidden:*:write_field`<br>`combo:rules:assign_to_param`<br>`combo:rules:assign_element_of_read_only_field` |
| 文 | （`if` 文）条件式は `bool` 型でなければならない | できない | 1 | `combo:rules:if_not_bool` |
| 文 | （`if` 文）条件が `true` なら直後のブロック、`false` なら `else` を実行する | できる | 2 | `combo:rules:if_runs_one_side` |
| 文 | `if let Pattern = expr`（および `else if let ...`） | できる・できない | 4 | `combo:patterns:if_let:*`<br>tests/lang/control_flow.test.bt `control_flow: let else (block & arm) and if let`<br>`combo:rules:if_let_on_i64`<br>`combo:rules:if_let_on_pointer` |
| 文 | （`while` 文）条件式は `bool` 型でなければならない | できない | 1 | `combo:rules:while_not_bool` |
| 文 | （`while` 文）条件が `true` のあいだ繰り返す | できる | 2 | `combo:rules:while_runs_while_true` |
| `for`・`break`・`continue` | `..<` と `..=`: 両端は `i64` 型でなければならず | できる・できない | 4 | tests/lang/control_flow.test.bt `control_flow: for loop slice range text`<br>`combo:rules:range_not_i64`<br>`combo:rules:range_start_not_i64` |
| `for`・`break`・`continue` | ループ開始前に `start`、`end` の順に 1 回だけ評価される | できる | 4 | `combo:rules:range_ends_once`<br>`combo:rules:range_start_once`<br>`combo:order:{range,closed_range}:*` |
| `for`・`break`・`continue` | `start >= end` または `start > end` の場合は 0 回実行する | できる | 2 | tests/lang/control_flow.test.bt `control_flow: for loop slice range text` |
| `for`・`break`・`continue` | レンジ走査では変数は 1 個のみ…`*` は指定できない | できない | 2 | checker.test.bt `for_range_two_vars`<br>checker.test.bt `for_range_ptr_bind_err` |
| `for`・`break`・`continue` | `for x in xs` または…`for i, x in xs`（`_` を指定可） | できる | 3 | `combo:rules:for_index_blank`<br>tests/lang/control_flow.test.bt `control_flow: for loop slice range text` |
| `for`・`break`・`continue` | 読み取り専用スライスには既存の深い不変性規則が適用される | できない | 1 | checker.test.bt `unmarked_for_copy` |
| `for`・`break`・`continue` | ポインタ束縛（`T*`・`mut T*`・`u8*`） | できる | 3 | tests/lang/arena_ref.test.bt `for_ptr_binding_ro_mut_and_text` |
| `for`・`break`・`continue` | ループ変数は不変であり、本体内で再代入できない | できない | 1 | checker.test.bt `for_immutable_var` |
| `for`・`break`・`continue` | `break` は最も内側の…ループを終了し、`continue` は次の反復へ移る | できる | 17 | `combo:rules:break_and_continue_inner`<br>`combo:rules:break_and_continue_in_while`<br>`combo:rules:break_in_an_arm_*`<br>`combo:rules:break_in_only_wildcard_*` |
| `for`・`break`・`continue` | ループの外側に記述すると… | できない | 2 | `combo:rules:break_outside_loop`<br>`combo:rules:continue_outside_loop` |
| `match`・呼び出し文・`return` | 対象式は列挙型 `E` でなければならない | できない | 4 | `combo:rules:match_on_i64`<br>`combo:rules:match_other_enum`<br>`combo:rules:{if_let,let_else}_other_enum` |
| `match`・呼び出し文・`return` | 一致するアームのブロックを実行する | できる | 9 | `combo:rules:match_runs_the_arm`<br>`combo:rules:one_arm_runs_*`<br>`combo:rules:only_wildcard_without_break` |
| `match`・呼び出し文・`return` | ペイロードを持つバリアントには `(identifier)` を指定しなければならない | できない | 1 | `combo:rules:pattern_without_its_payload` |
| `match`・呼び出し文・`return` | ペイロードを持たないバリアントには `(identifier)` を指定できない | できない | 5 | `combo:rules:pattern_with_extra_payload`<br>`combo:rules:{match,if_let,let_else,let_else_arm}_payload_of_enumerator` |
| `match`・呼び出し文・`return` | ポインタ束縛（`v*`）は `match`・`if let`・`let ... else` で共通である | できる・できない | 9 | `combo:patterns:*` |
| `match`・呼び出し文・`return` | ローカル変数や仮引数などの非アリーナ値に `v*` を指定すると… | できない | 10 | checker.test.bt `match_non_arena_ptr_bind_err`<br>`combo:rules:points_into_param_{match,if_let,let_else,let_else_arm}_{itself,field}`<br>`combo:rules:points_into_param_propagated` |
| `match`・呼び出し文・`return` | OR パターン: 複数のバリアントを 1 つのアームへまとめられる | できる | 1 | tests/lang/control_flow.test.bt `control_flow: match wildcard and OR patterns` |
| `match`・呼び出し文・`return` | OR パターン内ではペイロード変数を束縛できない | できない | 1 | checker.test.bt `match_or_bind` |
| `match`・呼び出し文・`return` | ワイルドカード: 最後のアームにのみ…到達不能になる場合は… | できない | 3 | checker.test.bt `match_wildcard_not_last`<br>checker.test.bt `match_wildcard_unreachable`<br>`combo:rules:let_else_needless_wildcard` |
| `match`・呼び出し文・`return` | ワイルドカードは、残りの未出現バリアントをすべて受ける | できる | 1 | tests/lang/control_flow.test.bt `control_flow: match wildcard and OR patterns` |
| `match`・呼び出し文・`return` | すべてのバリアントをちょうど 1 回ずつカバーしなければならない | できない | 10 | `combo:rules:match_missing_variant`<br>`combo:rules:match_variant_twice`<br>`combo:rules:{match,if_let,let_else,let_else_arm}_unknown_{enumerator,variant}` |
| `match`・呼び出し文・`return` | 呼び出し文の式は、戻り値を持たない…呼び出しでなければならない | できない | 3 | `combo:rules:ignored_function_result`<br>`combo:rules:ignored_update_result`<br>`combo:rules:ignored_operation_result`<br>`combo:rules:value_as_statement` |
| `match`・呼び出し文・`return` | 戻り値を意図的に捨てる場合は `let _ = expr` を用いる | できる | 1 | tests/lang/lvalue_discard.test.bt `lvalue_discard: explicit let _ discard` |
| `match`・呼び出し文・`return` | 戻り値のある関数では…互換な型の式を 1 つ指定しなければならない | できない | 2 | `combo:rules:return_without_value`<br>`combo:conversions:*:*:return` |
| `match`・呼び出し文・`return` | 欠損あり戻り値の関数では、`return none`、値、末尾委譲を指定できる | できる | 3 | tests/lang/or_none.test.bt `or none: basic return, let-else, if-let, propagation, delegation` |
| `match`・呼び出し文・`return` | 戻り値のない関数では、式を省略しなければならない | できない | 1 | `combo:rules:return_value_from_nothing` |
| `match`・呼び出し文・`return` | 終了文（`return`・`if`/`if let`・`match`） | できる | 3 | `combo:rules:terminating_statements` |
| `match`・呼び出し文・`return` | 戻り値のある関数の本体は終了文で終わらなければならない | できない | 5 | `combo:rules:no_return_at_end`<br>`combo:rules:no_return_in_else`<br>`combo:rules:no_return_after_if`<br>`combo:rules:no_return_in_arm`<br>`combo:rules:no_return_after_while` |
| ファイルの種類 | 純粋ファイル: `platform` 節を記述できない | できない | 2 | parser.test.bt `parser: file kind, platform, header, effect, and syntax errors` |
| ファイルの種類 | 純粋ファイル: プラットフォーム・エフェクトの型を一切参照できない | できない | 1 | `combo:rules:platform_type_in_pure_module` |
| ファイルの種類 | 純粋ファイル: `use` できるのは純粋モジュールのみである | できない | 2 | `combo:rules:platform_module_in_pure_{header,source}` |
| ファイルの種類 | プラットフォーム対応ファイル: `platform <name>` 節が必須であり… | できない | 2 | `combo:rules:entry_without_platform`<br>parser.test.bt `parser: file kind, platform, header, effect, and syntax errors` |
| ファイルの種類 | アプリのエントリポイントは `.p.bt` でなければならない | できない | 1 | tests/e2e `the entry file is a .p.bt file` |
| ファイルの種類 | エフェクト定義ファイル: `effect`・補助型・操作・`extern C` | できる | 7 | `combo:file_kinds:*:effect`<br>tests/e2e `emit effect package header (extern C)` |
| ファイルの種類 | `extern C { ... }` のブロックは、対応する `}` で終わる | できる・できない | 6 | `combo:whole:{extern_c_brace_in_char,extern_c_brace_in_comment,extern_c_unterminated}`<br>`combo:whole:{extern_c_digit_separator,extern_c_digit_separators_before_brace,extern_c_numbers_and_chars}` |
| ファイルの種類 | C 実装操作は `effect` 型にのみ宣言できる | できない | 1 | `combo:whole:operation_of_a_struct` |
| ファイルの種類 | プラットフォーム定義ファイル: `use` して `entry fn` のみを宣言する | できない | 1 | `combo:file_kinds:*:platform` |
| パッケージとモジュール | 依存パッケージは `[dependencies.<name>]` で宣言し… | できる・できない | 3 | loader.test.bt `loader: cyclic module, undeclared dep, and param module errors`<br>tests/e2e `external lib pkg use pkg.mod`<br>loader.test.bt `declared_dep_not_loaded` |
| パッケージとモジュール | （`[package]`）`name`・`version`・`kind` は必須であり、`kind` は 4 つのいずれか | できない | 4 | `combo:manifest:package_without_{name,version,kind}`<br>`combo:manifest:package_other_kind` |
| パッケージとモジュール | （`[app]`）`entry`・`platform` は必須である | できない | 2 | `combo:manifest:app_without_{entry,platform}` |
| パッケージとモジュール | （`[platform]`）`def`・`impl`・`mock` の規則 | できない | 4 | `combo:manifest:platform_without_def`<br>`combo:manifest:platform_def_of_another_kind`<br>`combo:manifest:platform_without_impl`<br>`combo:manifest:platform_with_empty_impl`<br>`combo:manifest:platform_mock_not_an_array` |
| パッケージとモジュール | （`[effect]`）`def`・`impl`・`mock` の規則 | できない | 4 | `combo:manifest:effect_without_def`<br>`combo:manifest:effect_def_of_another_kind`<br>`combo:manifest:effect_without_impl`<br>`combo:manifest:effect_mock_not_an_array` |
| パッケージとモジュール | （`[dependencies.<name>]`）`<name>` は空にできない。指定できるキーは `path` のみ | できない | 2 | `combo:manifest:dependency_without_name`<br>`combo:manifest:dependency_unknown_key` |
| パッケージとモジュール | （`[build]`・`[build.<os>]`）値は文字列の配列でなければならない | できない | 1 | `combo:manifest:build_not_an_array` |
| パッケージとモジュール | いずれのセクションでも、未知のキーを記述するとコンパイル時エラーである | できない | 7 | `combo:manifest:{build,build_os,package,app,platform,effect,dependency}_unknown_key` |
| パッケージとモジュール | `a.h.bt` と `a.ph.bt` の両方を置くことはできない | できない | 1 | tests/e2e `conflicting h.bt and ph.bt error` |
| パッケージとモジュール | ヘッダに宣言されたもののみが外部モジュールから参照できる | できない | 6 | `combo:rules:module_private_function`<br>`combo:rules:module_private_type`<br>`combo:rules:module_private_method`<br>`combo:rules:interpolate_private_to_text`<br>`combo:whole:type_argument_private_and_used`<br>`combo:whole:type_argument_private` |
| パッケージとモジュール | ヘッダに宣言された `fn` は…必ず `impl` を前置して定義されなければならない | できない | 5 | `combo:rules:header_impl_missing`<br>`combo:rules:header_signature_differs`<br>`combo:rules:header_impl_twice`<br>checker.test.bt `public method without impl`<br>checker.test.bt `missing_impl_public`<br>`combo:whole:module_without_implementation`<br>`combo:whole:module_directory_without_sources` |
| パッケージとモジュール | `a.bt`、`a.bt/`、`a.p.bt`、`a.p.bt/` | できる | 4 | `combo:whole:module_in_a_directory`<br>`combo:whole:platform_module`<br>`combo:whole:platform_module_in_a_directory`<br>`combo:rules:module_alias`<br>`combo:whole:pure_source_first_in_a_platform_module`<br>`combo:whole:pure_source_last_in_a_platform_module` |
| パッケージとモジュール | 非公開の関数・メソッドには `impl` を付けることはできず | できない | 2 | `combo:file_kinds:impl_function:*`<br>checker.test.bt `private method with impl` |
| パッケージとモジュール | ヘッダファイル内でも `impl` は記述できない | できない | 2 | `combo:file_kinds:impl_function:h`<br>`combo:file_kinds:impl_function:ph` |
| パッケージとモジュール | `use mod`（または `use mod as alias`） | できる・できない | 3 | `combo:rules:module_alias`<br>`combo:rules:module_without_alias`<br>`combo:rules:module_used_twice` |
| パッケージとモジュール | `use` はファイル単位で有効である | できない | 1 | `combo:whole:use_of_another_file`<br>`combo:whole:use_in_each_file` |
| パッケージとモジュール | `use` はファイル単位で有効である（ヘッダの契約内の名前はヘッダの `use` で解決する） | できる | 16 | `combo:contracts:header_uses:*` |
| パッケージとモジュール | `use pkg.mod`（または `use pkg.mod as alias`） | できる | 2 | tests/e2e `external lib pkg use pkg.mod` |
| パッケージとモジュール | 未宣言の外部パッケージ参照およびパッケージ・モジュールの循環依存は… | できない | 3 | loader.test.bt `loader: cyclic module, undeclared dep, and param module errors`<br>tests/e2e `cyclic package dep error` |
| パッケージとモジュール | （`param`）`platform` 節の後、`use` 宣言の前 | できない | 1 | `combo:rules:param_after_use` |
| パッケージとモジュール | （`param`）すべての型パラメータへ具体型を指定して実体化する | できる・できない | 5 | tests/lang/param_mod.test.bt `param_mod: monomorphization with single and multiple type params`<br>`combo:rules:type_argument_undefined`<br>`combo:whole:type_argument_undefined_in_module`<br>`combo:whole:type_argument_undefined_through_a_module` |
| パッケージとモジュール | 型引数の順序は問わない | できる | 1 | `combo:rules:type_arguments_any_order` |
| パッケージとモジュール | 異なる型引数で複数回実体化する場合は `as` で別名を付ける | できる | 1 | `combo:rules:type_arguments_twice` |
| パッケージとモジュール | 型引数には、`use` を記述したファイル内で修飾なしに参照できる型も渡せる。その型は `use` より後に宣言でき… | できる | 30 | `combo:own_types:{struct,integer_enum,enum,refined,refined_struct,fnshape,pointer,holds_the_instance,enum_holds_the_instance,through_another_type}:*`<br>`combo:own_types:nested:*`<br>`combo:own_types:hidden:*`<br>`combo:own_types:module_named_main:*` |
| パッケージとモジュール | 型引数がその `use` 自身へ循環する指定は… | できない | 2 | `combo:own_types:mistake:use_of_itself`<br>`combo:own_types:mistake:uses_of_each_other` |
| パッケージとモジュール | 名前に `_` があっても異なるモジュール・型・関数を区別する | できる | 25 | `combo:joined_names:*` |
| パッケージとモジュール | 値として自身を含む循環定義はコンパイル時エラーである | できない | 1 | `combo:own_types:mistake:holds_itself` |
| パッケージとモジュール | ヘッダの `use` には、実装ファイルのみに定義された型を渡せない | できない | 1 | `combo:own_types:mistake:private_type_in_header` |
| パッケージとモジュール | 実体化先モジュールからは型の公開メソッドを呼び出せる。実装ファイルのみの型はすべてのメソッドを呼び出せる | できる・できない | 3 | `combo:own_types:methods:*` |
| パッケージとモジュール | 型引数の不足・未知のパラメータ名・重複指定は… | できない | 3 | `combo:rules:type_argument_missing`<br>`combo:rules:type_argument_unknown`<br>`combo:rules:type_argument_twice` |
| パッケージとモジュール | 修飾参照（型・列挙バリアント・関数・エフェクトの型） | できる・できない | 9 | `combo:rules:module_types`<br>`combo:rules:module_without_prefix`<br>`combo:rules:module_alias`<br>`combo:rules:effect_variant`<br>`combo:rules:module_type_without_prefix`<br>`combo:rules:type_without_prefix`<br>`combo:rules:effect_without_the_type` |
| パッケージとモジュール | `platform` 節は…プラットフォーム名と一致しなければならない | できない | 3 | `combo:rules:entry_other_platform`<br>`combo:whole:header_of_another_platform`<br>`combo:whole:implementation_of_another_platform` |
| 型引数の条件と、全組み合わせの検査 | `param unmut T`: `mut` 参照を持つ型を渡すと… | できない | 1 | tests/e2e `param_unmut_arg` |
| 型引数の条件と、全組み合わせの検査 | `when unmut T`: 条件を満たさない…呼び出しおよび関数値としての使用は… | できない | 2 | tests/e2e `when_unmut_call`<br>tests/e2e `when_unmut_value` |
| 型引数の条件と、全組み合わせの検査 | その関数の C 宣言と本体は生成しない | できる | 1 | tests/e2e `a function that 'when unmut' rules out is not in the C code` |
| 型引数の条件と、全組み合わせの検査 | `when unmut` に指定できるのはそのモジュールの型パラメータのみ | できない | 1 | tests/e2e `when_unknown_param` |
| 型引数の条件と、全組み合わせの検査 | `when unmut` は、型パラメータのないファイルには書けない | できない | 1 | `combo:rules:when_unmut_without_parameters` |
| 型引数の条件と、全組み合わせの検査 | 実装側では `when` を省略でき、記述する場合はヘッダと一致… | できる・できない | 2 | `combo:rules:when_only_in_header`<br>`combo:rules:when_in_both`<br>`combo:rules:when_differs` |
| 型引数の条件と、全組み合わせの検査 | 反対の条件は記述できない | できない | 1 | parser.test.bt `parser: file kind, platform, header, effect, and syntax errors` |
| 型引数の条件と、全組み合わせの検査 | 宣言が許容するすべての組み合わせで検査する | できない | 3 | tests/e2e `hash_split_when`<br>tests/e2e `two_params_when`<br>tests/e2e `store_needs_hash`<br>`combo:whole:hash_unused_only_when_unmut` |
| 型引数の条件と、全組み合わせの検査 | `T` で使用できる演算子・メソッドは、実際の型引数で判定する | できる・できない | 4 | `combo:rules:operator_of_type_argument`<br>`combo:rules:operator_of_type_argument_i64`<br>tests/e2e `op_real_type`<br>`combo:rules:method_of_type_argument`<br>`combo:rules:method_of_type_argument_text` |
| 型引数の条件と、全組み合わせの検査 | アリーナ値の寿命は、実際の型引数で判定する | できる・できない | 2 | `combo:rules:arena_value_of_type_argument_i64`<br>`combo:rules:arena_value_of_type_argument_text` |
| 型引数の条件と、全組み合わせの検査 | どの組み合わせのエラーかを付記する | できる | 1 | tests/e2e `copy_needs_when` |
| 型引数の条件と、全組み合わせの検査 | すべての組み合わせで `mut` 参照を持たない型の仮引数には `#` を付けられない | できない | 2 | tests/e2e `hash_param_unmut`<br>tests/e2e `hash_when_unmut` |
| 型引数の条件と、全組み合わせの検査 | `#v: T` の `#` は、`T` が unmut のとき…除かれる。`#xs: mut T[]` は残る | できる・できない | 2 | tests/e2e `hash_no_case_when_head`<br>tests/e2e `hash_some_case_push_elem`<br>tests/e2e `hash_dropped_forward`<br>tests/e2e `dropped_pass_value` |
| 型引数の条件と、全組み合わせの検査 | `when unmut T` を持つ関数の本体は、`T` が unmut の場合のみ検査する | できる | 1 | tests/e2e `when_unmut_ok` |
| 単体テスト | `*.test.bt` は…通常の `batt build` / `run` / `check` / `emit` からは読み込まれない | できる | 4 | tests/e2e `batt #{args} does not read test files` |
| 単体テスト | `batt test` は、直下と `tests/` の `*.test.bt` を見つけて実行する | できる | 2 | tests/e2e `batt test runs the files of the package and of 'tests'` |
| 単体テスト | `.test.bt` は純粋ファイルであり `platform` 節は記述できない | できない | 1 | tests/e2e `batt test rejects a platform clause` |
| 単体テスト | ホワイトボックス: 非公開関数・非公開型・`sealed` / `opaque` 型の中身に…アクセスできる | できる | 4 | tests/e2e `batt test sees the inside of its module` |
| 単体テスト | ブラックボックス: それ以外の `*.test.bt` | できる | 4 | tests/e2e `batt test #{path} does not see #{body}`<br>tests/e2e `batt test uses a module with type parameters`<br>tests/e2e `batt test does not see the inside of a module with type parameters` |
| 単体テスト | `test` / `smoke` / `trap` は `.test.bt` ファイル内でのみ宣言できる | できない | 3 | `combo:file_kinds:{test,smoke,trap}:*` |
| 単体テスト | `trap` の期待メッセージは非空の文字列リテラルでなければならない | できない | 1 | parser.test.bt `parser: file kind, platform, header, effect, and syntax errors` |
| 単体テスト | `assert` は `.test.bt` ファイル内でのみ記述できる | できない | 1 | checker.test.bt `assert_outside_test_bt` |
| 単体テスト | `cond` は `bool` 型、`msg` は `text` 型でなければならない | できない | 2 | checker.test.bt `assert_non_bool`<br>checker.test.bt `assert_non_text_msg` |
| 単体テスト | `assert true` は…コンパイル時エラーとなる | できない | 1 | checker.test.bt `assert_true_redundant` |
| 単体テスト | `test` は 1 つ以上の `assert` を含むことが必須である | できない | 1 | checker.test.bt `test_no_assert` |
| 単体テスト | `smoke` および `trap` は `assert` を一切含まないことが必須である | できない | 6 | checker.test.bt `smoke_direct_assert`<br>checker.test.bt `smoke_transitive_assert`<br>checker.test.bt `smoke_fn_value_assert`<br>checker.test.bt `trap_direct_assert`<br>checker.test.bt `trap_transitive_assert`<br>checker.test.bt `trap_fn_value_assert` |
| 単体テスト | `smoke` は落ちずに終わることを、`trap` は `SIGABRT` と文の一致を確かめる | できる・できない | 2 | tests/lang/trap.test.bt `trap: requires contract violation`<br>tests/e2e `batt test failure isolation` |
| 単体テスト | 1 件が…終了しても残りのテストはすべて実行され… | できる | 2 | tests/e2e `batt test failure isolation` |
| 単体テスト | `trap` は正常終了・別シグナル・メッセージ不一致をすべて FAIL として扱う | できない | 3 | なし |
