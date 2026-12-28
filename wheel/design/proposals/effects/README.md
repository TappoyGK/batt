# 初版の通常の effect を C に接続する案

[wheel/design/spec/09-effects.md](../../spec/09-effects.md)の通常の `effect` を、[既存のファイル読み取り例](../../examples/platform/)で試した。ここでの提案は、**実体の初期化と破棄をプラットフォームが管理し、操作結果をいつまで保持するかは呼び出し側が決める**ことである。取引の開始や終了は要らない。

このディレクトリの生成器は設計の検査用である。wheel1 への実装は別途必要になる。以下の C の表現は初版の同一ビルド内で使う案であり、処理系の版をまたぐバイナリ互換性は要求しない。

## 開くファイルと担当者

| 担当 | 自分が書くもの | 必要な定義 |
| --- | --- | --- |
| エフェクトの作者 | [fs.effect.wh](../../examples/platform/fs.effect.wh) と [disk.c](disk.c)、実体を作る [disk.h](disk.h) | 自分の操作の生成ヘッダー `fs.effect.h` と [wheel.h](wheel.h) |
| プラットフォームの作者 | [viewer.platform.wh](../../examples/platform/viewer.platform.wh) と [viewer.c](viewer.c) | 入口の生成ヘッダー `viewer.platform.h`、選んだ提供者の `disk.h`、[platform.h](platform.h) |
| アプリの作者 | [main.entry.wh](../../examples/platform/main.entry.wh)、[source.spec.wh](../../examples/platform/source.spec.wh) と [source.wh](../../examples/platform/source.wh) | 選んだ入口、操作、呼び出す関数の公開宣言と契約 |
| 処理系 | 宣言ごとの C ヘッダー、各本体の C、[アロケーターの実装](wheel.c) | ヘッダーを作るときは対象の公開宣言とその公開依存先だけ |

### Wheel 側の全体

次の五つが試作の実際の入力である。コメントにファイル名を示す。

```wheel
// fs.effect.wh
effect Fs

type Path ≔ File(Text)
type ReadResult ≔ Data(Text) | NotFound | ReadError(Text)
type WriteResult ≔ Saved | WriteError(Text)

fn Fs!readFile(path: Path): ReadResult
fn Fs!writeFile(path: Path, data: Text): WriteResult
```

```wheel
// viewer.platform.wh
use fs

entry fn openFile(input: fs.Fs; path: fs.Path): fs.ReadResult !{input!readFile}
```

```wheel
// main.entry.wh
on viewer
use source

impl fn openFile(disk: fs.Fs; path: fs.Path): fs.ReadResult !{disk!readFile} {
    source.load!(disk; path)
}
```

```wheel
// source.spec.wh
on viewer

fn load(src: fs.Fs; path: fs.Path): fs.ReadResult !{src!readFile}
```

```wheel
// source.wh
on viewer

impl fn load(f: fs.Fs; path: fs.Path): fs.ReadResult !{f!readFile} {
    f!readFile(path)
}
```

`fs.effect.wh` 単独で `fs.effect.h` を作る。読み取り専用のアプリでも `writeFile` の宣言を含む。どの関数が何を呼んだかを集約する工程はない。`viewer.platform.wh` が `use fs` で選んだ宣言と入口の型から `viewer.platform.h` を作る。`!{input!readFile}` はアプリ側の検査に使う。C 側に許可の一覧を渡したり、呼ぶたびに照会したりしない。

`main.entry.wh` では `source.spec.wh` の `src` を `disk` に置き換えれば、必要な許可が分かる。`source.wh` は別に検査する。例えばその本体が `f!writeFile(path, "")` を使えば、`load` の宣言した上限を超える。C に書き込み関数が存在してもこの実装を拒否する。

### 誰が誰を呼ぶか

```c
// fs.effect.h から抜粋。実体の中身は disk.c だけが知る。
typedef struct Wheel_fs_Fs Wheel_fs_Fs;
typedef struct { bool failed, defined; Wheel_fs_ReadResult value; } Wheel_fs_ReadResult_Exit;

Wheel_fs_ReadResult_Exit Wheel_fs_Fs_readFile(
    Wheel_Allocator *allocator, Wheel_fs_Fs *self, Wheel_fs_Path v0);
Wheel_fs_WriteResult_Exit Wheel_fs_Fs_writeFile(
    Wheel_Allocator *allocator, Wheel_fs_Fs *self, Wheel_fs_Path v0, Wheel_Text v1);

// viewer.platform.h から抜粋
Wheel_fs_ReadResult_Exit Wheel_viewer_Entry_openFile(
    Wheel_Allocator *allocator, Wheel_fs_Fs *e0, Wheel_fs_Path v0);
```

プラットフォームが次の順で呼ぶ。[viewer.c](viewer.c) は終了コードの決定と本文の出力までを含む。

```c
Wheel_fs_Fs *disk = Disk_create(argv[1]);
Wheel_Allocator *allocator = Wheel_Allocator_create();
Wheel_fs_Path path = {Wheel_fs_Path_Case_File,
    .as_File = {strlen(argv[2]), (const unsigned char *)argv[2]}};
Wheel_fs_ReadResult_Exit result = Wheel_viewer_Entry_openFile(allocator, disk, path);
Disk_destroy(disk);

// result の出口を調べ、値を使い終える。ここで disk は既に存在しない。
Wheel_Allocator_destroy(allocator);
```

入口の呼び出しの中で実行される、二つのファイルから生成した関数を示す。

```c
Wheel_fs_ReadResult_Exit Wheel_viewer_Entry_openFile(Wheel_Allocator *allocator, Wheel_fs_Fs *e0, Wheel_fs_Path v0) {
    return Wheel_source_Fn_load(allocator, e0, v0);
}

Wheel_fs_ReadResult_Exit Wheel_source_Fn_load(Wheel_Allocator *allocator, Wheel_fs_Fs *e0, Wheel_fs_Path v0) {
    return Wheel_fs_Fs_readFile(allocator, e0, v0);
}
```

呼び先の [disk.c](disk.c) は `self` が持つディレクトリを使ってファイルを開く。`Wheel_Allocator_alloc(allocator, n, 1)` が返した場所に直接読み、UTF-8 を検査して `Data` を返す。空ファイルなら長さ 0 の `Data` を返す。書き込みの操作はこの経路に現れない。

この例の提供者は指定したディレクトリ直下の通常ファイルを想定する。ディレクトリの隔離や書き込みの原子性は保証しない。`ReadError` を返すまでに出力用に確保した領域も `Wheel_Allocator_destroy` まで残る。プラットフォームは正しい UTF-8 の名前を渡す。

## C との受け渡し規則

プラットフォームは `Wheel_Allocator_create()` でアロケーターを作り、入口の第 1 引数 `allocator` に渡す。提供者は `Wheel_Allocator_alloc(allocator, n, 1)` で本文用に n バイトを確保する。入口の戻り値 `result` はその本文を参照する。プラットフォームが `Wheel_Allocator_destroy(allocator)` を呼ぶと、そのアロケーターで確保したメモリも解放される。

操作にはアロケーター、受け手、追加の実体引数、値引数を順に渡す。入口と通常の関数には暗黙の受け手がない。実体と値の各列は宣言順とする。名前の `_` は [wheel/design/spec/04-names.md の処理系生成識別子](../../spec/04-names.md#処理系生成識別子)の区切りに使う。公開する C の名前は仮引数名に依存しない。

| 対象 | 表現と責任 |
| --- | --- |
| `fs.Fs` | 提供者の不完全型へのポインタ。プラットフォームが呼び出し中の生存を保証する。同じ型の実体を二つ渡せる。Wheel の値として保存したり返したりできない |
| `Text` | `Wheel_Text` は `bytes` と `const unsigned char *data`。正しい UTF-8 のバイト数。終端文字は不要で、本文に U+0000 を含められる。Wheel の `len` は Unicode スカラー値の個数 |
| `Seq[Text]` | `Wheel_Texts` は要素数 `len` と `const Wheel_Text *items`。外側と各要素で寿命の規則を守る。長さ 0 ならポインタは NULL でもよい |
| 選択型 | 宣言順のタグと、そのケースだけに対応するデータ。`Data(t)` は `tag = Wheel_fs_ReadResult_Case_Data` と `as_Data = t`。引数のない `NotFound` はタグだけを読む |
| 出口 | `failed`、`defined`、結果型の `value`。`defined` が偽のとき `value` を読まない。`or none` のない宣言で不在を渡すのは提供者の違反 |

| Wheel の出口 | failed | defined | 値 |
| --- | --- | --- | --- |
| `ret v` | false | true | v |
| `fail v` | true | true | v |
| `ret none` | false | false | なし |
| `fail none` | true | false | なし |

`readFile` は `or none` を宣言していない。三つのケースについてそれぞれ正常と異常があり、六通りの組合せを許す。今回の `disk.c` はファイルが存在しなければ `ret NotFound`、不正な UTF-8 なら `fail ReadError("read failed")` を選ぶ。別の提供者が `fail NotFound` を返すこともできる。ケース名と終了方法を結びつけるには、提供者が `post` にその関係を明記する必要がある。外部実装が契約を守ることは引き続き信用する。

例えば利用側が「`ReadError` は必ず異常終了」と仮定した場合を [check_verification.py](../../check_verification.py) で調べる。`load` の公開宣言にだけ次の条件を書くと、提供者が `ret ReadError("")` を返す反例がある。

```wheel
fn load(src: fs.Fs; path: fs.Path): fs.ReadResult !{src!readFile}
    post match result {
        fs.ReadError(_) ↦ failed
        _ ↦ true
    }
```

次に、検査用の `fs.effect.wh` で `readFile` 自身に同じ条件を加える。この宣言では `ReadError` に `fs.` を付けない。各ケースの引数に一つずつ文字列を与えると、許される六通りのうち `ret ReadError` だけが消え、残る五通りは `load` の条件を満たす。元の例の契約は変更していない。この比較では Python の探索モデルが公開契約から応答を選び、実機の C 実装を検証しない。

二つの末尾式は出口全体を転送する。[wheel/design/spec/07-evaluation.md の途中で値を束縛する規則](../../spec/07-evaluation.md)まで C の `return` に置き換えてはいけない。使わない結果でも外部操作は消去できない。同じ引数で再度呼んでも、最初の結果で代用できない。

### いつまで保持できるか

1. 値引数は呼び出しが戻るまで読み取り専用で借りる。提供者が後から参照するなら自分の管理下に複製する。ファイルを開くために一時的に作る終端付き文字列などは提供者自身が解放する。
2. 返す値の可変長部分は、渡された `allocator` を使って確保する。引数をそのまま返す操作でも、引数の寿命が結果より短い場合に備えて複製する。スタック、一時領域、実体の内部を指す結果を返さない。提供者は戻った後に結果を書き換えず、`allocator` 自体も保持・破棄しない。失敗で渡す値も同じである。
3. 入口の `allocator` はプラットフォームが所有する。結果は次の呼び出しや実体の破棄を越えて使える。最後の利用が終わったら所有者が `Wheel_Allocator_destroy` で一括して解放する。実体と結果に破棄の順序制約はない。同じアロケーターで確保したメモリはすべてこの時点で失効する。
4. 内部の操作にどのアロケーターを渡すかは処理系が選ぶ。上の例では結果をそのまま入口から返すので、同じ `allocator` を渡せる。例えば読み取った本文の長さだけを返すなら、本文を参照する最後の計算が済み次第、本文用の一時アロケーターを破棄できる。部分列やエラーメッセージが生き残る場合は、その参照も数える。判断できない場合は入口のアロケーターを使えばよい。この場合、一回の長い入口の中では不要になった結果が蓄積する。

[試作ランタイム](wheel.c) は正のサイズの要求ごとに管理用ヘッダーとデータをまとめて `malloc` し、アロケーターごとの単方向リストにつなぐ。破棄時にはリストをたどり、各ブロックを `free` する。長さが C の表現範囲を超える場合や確保に失敗した場合は打ち切る。操作の `fail` や `none` を捏造しない。短命な領域の自動選択、並行呼び出しの安全性、任意の処理のメモリ上限は今回確認していない。

## batt からの継承と変更案

[batt の Fs 実装](../../../../effects/fs/impl/fs.c) は `batt_arena` を受け取り、呼び出し側が所有する場所にファイル内容を読み込む。この分担を継承する。試作ではアロケーターの内部構造を提供者から隠し、[wheel/design/ir.md の表現と寿命の選択](../../ir.md)でアロケーターを使い分けられるようにする。呼び出し側が寿命を管理する分、提供者が持つ既存のバッファをそのまま結果にしたい場合は複製が必要になる。

[batt の宣言](../../../../effects/fs/fs.effect.bt) は `extern C` で生成と破棄も公開する。今回は提供者の `disk.h` で初期化引数と破棄方法を公開する案を試した。ディレクトリを指定する版とメモリ上の版で初期化方法が違っても、アプリが読む `fs.effect.wh` は同じでよい。代わりにプラットフォーム作者は選んだ提供者のヘッダーをもう一枚読む。初期化の型の不一致は C のコンパイル時に検出する。プラットフォームが複数の C 実装を同時に組み込むための動的な切り替えは試していない。

[wheel1 の現行ランタイム](../../../wheel1/runtime.c) は内部で文字を `wh_char` として扱う。C 境界の UTF-8 はファイル入出力で利用しやすい一方、添え字で文字を扱う計算には復号や別表現への変換が必要になる。この例では本文をそのまま返すため復号した列を作っていない。変換を含む時間・メモリの比較は未実施である。

## 実装の判定手順

リポジトリのルートから実行する。三つ目は操作のヘッダーを表示し、四つ目は例全体の生成結果を保存する。

```sh
python3.12 -B wheel/design/proposals/effects/check.py
python3.12 -B wheel/design/proposals/effects/check.py --sanitize
python3.12 -B wheel/design/proposals/effects/generate.py --unit wheel/design/examples/platform/fs.effect.wh
python3.12 -B wheel/design/proposals/effects/generate.py --out tmp/effect-example
```

[check.py](check.py) は一時ディレクトリで各宣言と本体を個別に処理し、生成した C と提供者とプラットフォームを Clang でビルドする。初版の処理系では [generate.py](generate.py) の部分を wheel1 が担当し、以下の観測を維持する。

- `fs.effect.wh` 単独で操作のヘッダーが決まる。入口のヘッダーにはアプリが不要で、`main.entry.wh` の検査と出力には `source.wh` が不要である。
- 書き込みを許さない本体を拒否する。書き込みを許した別の入口では [writer.c](writer.c) から実際に保存する。本文中の NUL を保存し、ファイル名中の NUL は拒否する。
- 読み取りでは空、非 ASCII、NUL、1 MiB を越えるファイル、不正な UTF-8、存在しない名前を試す。読み取り先を差し替え、同じ `NotFound` で異なる終了方法を観測する。
- [probe.c](probe.c) は別の宣言 `fn Fs!readMany(paths: Seq[Text]): Seq[Text] or none` を使う。二つの実体の呼び出し回数が独立していること、入力の寿命を越えて結果を保持できること、別のアロケーターで確保と破棄を 1,000 回行った後も最初の結果を読めること、四つの出口を検査する。
- [作用の検査](../../check_permissions.py) と [契約からの探索](../../check_verification.py) では実体の格納、契約内の作用、操作結果についての保証のない仮定を検出する。作用上限の検査だけでは `f!readFile(42)` を検出できない。生成器は [型の検査](../../type_rules.py) も使い、第 1 引数の `ℤ` と `fs.Path` の不一致として拒否する。

この生成器は具体的な `Text`、`Seq[Text]`、上記形式の選択型、引数を同じ順序で末尾転送する関数に限定している。一般の型検査や契約の C 出力、任意の列や再帰型、数値の外部表現、非末尾呼び出しの寿命解析は扱わない。初版でこの範囲を越える接続が必要になった場合は、対応する外部表現とその実行例を追加してから受理する。
