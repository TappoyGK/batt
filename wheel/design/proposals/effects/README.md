# 通常の effect を使う人とコンパイラの分担

[wheel/design/spec/09-effects.md](../../spec/09-effects.md) のファイル読み取り例を使う。**アプリ作者が `openFile` を実装し、プラットフォーム作者が呼ぶ。エフェクト作者が `readFile` を実装し、アプリ作者が呼ぶ。** このページは[初版の C 境界仕様](../../spec/c-interface.md)の適用例。ここに置いたヘッダーと C ファイルは読み取り例の試作用である。

## 作者が書くもの

| 作者 | 手書きするファイル | 作業に必要な定義 |
| --- | --- | --- |
| アプリ | [main.entry.wh](../../examples/platform/main.entry.wh)、[source.spec.wh](../../examples/platform/source.spec.wh)、[source.wh](../../examples/platform/source.wh) | `viewer.platform.wh` と `fs.effect.wh`。別モジュールの関数はその `.spec.wh` から使う |
| エフェクト | [fs.effect.wh](../../examples/platform/fs.effect.wh)、[disk.h](disk.h)、[disk.c](disk.c) | 生成された `fs.effect.h` と処理系の [wheel.h](wheel.h) |
| プラットフォーム | [viewer.platform.wh](../../examples/platform/viewer.platform.wh)、[viewer.c](viewer.c) | 生成された `viewer.platform.h`、選んだ提供者の `disk.h`、処理系の [platform.h](platform.h) |

### アプリ作者

ファイルを読む処理を Wheel で書く。ここでは入口 `openFile` から `source.load` に処理を委ねる。アプリ作者が書くのは次の三ファイルで完結する。C の型やアロケーターは登場しない。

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
    may fail
```

```wheel
// source.wh
on viewer

impl fn load(f: fs.Fs; path: fs.Path): fs.ReadResult !{f!readFile} {
    f!readFile(path)
}
```

`source.load` の呼び出しに必要な許可は `source.spec.wh` の `!{src!readFile}` から読める。`src` に `disk` を渡すので、入口で必要なのは `disk!readFile` である。

### エフェクト作者

外部から使える型、操作、保証する契約を `fs.effect.wh` に書く。

```wheel
// fs.effect.wh
effect Fs

type Path ≔ File(Text)
type ReadResult ≔ Data(Text) | NotFound | ReadError(Text)
type WriteResult ≔ Saved | WriteError(Text)

fn Fs!readFile(path: Path): ReadResult
    may fail
fn Fs!writeFile(path: Path, data: Text): WriteResult
    may fail
```

`fs.effect.h` を取り込んで [disk.c](disk.c) に `Fs` の内部構造と読み書きの関数本体を書く。プラットフォームが実体を作って破棄できるように、`Disk_create` と `Disk_destroy` を [disk.h](disk.h) に宣言し、`disk.c` に実装する。

読み取り結果の本文は、操作に渡された `allocator` を使って `Wheel_Allocator__alloc(allocator, n, 1)` で確保する。このアロケーターは借りているので破棄しない。一時的に作ったファイル名の文字列や、開いたファイルは自分で片付ける。

### プラットフォーム作者

使えるエフェクトと、アプリに求める入口を `viewer.platform.wh` に宣言する。`Fs` には書き込みもあるが、この入口で許可するのは読み取りだけである。

```wheel
// viewer.platform.wh
use fs

entry fn openFile(input: fs.Fs; path: fs.Path): fs.ReadResult !{input!readFile}
    may fail
```

`viewer.platform.h` を取り込んで [viewer.c](viewer.c) に起動処理を書く。次は入口を呼ぶ部分の抜粋である。実体とアロケーターを作って渡し、戻り値を使い終わったらアロケーターを破棄する。

```c
Wheel_fs_Fs *disk = Disk_create(argv[1]);
Wheel_Allocator *allocator = Wheel_Allocator__create();
Wheel_fs_Path path = {Wheel_fs_Path__Case_File,
    .as_File = {strlen(argv[2]), (const unsigned char *)argv[2]}};
Wheel_fs_ReadResult__Exit result = Wheel_viewer__Entry_openFile(allocator, disk, path);
Disk_destroy(disk);

// result の出口を調べ、値を使い終える。ここで disk は既に存在しない。
Wheel_Allocator__destroy(allocator);
```

## コンパイラが行うこと

### C の作者に渡すヘッダーを生成する

| 読む公開宣言 | 生成するファイル | 宣言するもの |
| --- | --- | --- |
| `fs.effect.wh` | `fs.effect.h` | `Fs` の不完全型、値と出口の型、`readFile` と `writeFile` の関数宣言 |
| `viewer.platform.wh` と `use fs` が選ぶ `fs.effect.wh` | `viewer.platform.h` | プラットフォームが呼ぶ `openFile` の関数宣言 |

**この二枚はアプリの実装が一行もなくても生成できる。** 宣言された全操作を載せるので、アプリがどの操作を呼ぶかによって `fs.effect.h` は変化しない。生成物を手で編集する作業はない。

生成される宣言の抜粋を示す。

```c
// fs.effect.h から抜粋。実体の中身は disk.c だけが知る。
typedef struct Wheel_fs_Fs Wheel_fs_Fs;
typedef struct { bool failed, defined; Wheel_fs_ReadResult value; } Wheel_fs_ReadResult__Exit;

Wheel_fs_ReadResult__Exit Wheel_fs_Fs_readFile(
    Wheel_Allocator *allocator, Wheel_fs_Fs *self, Wheel_fs_Path v0);
Wheel_fs_WriteResult__Exit Wheel_fs_Fs_writeFile(
    Wheel_Allocator *allocator, Wheel_fs_Fs *self, Wheel_fs_Path v0, Wheel_Text v1);

// viewer.platform.h から抜粋
Wheel_fs_ReadResult__Exit Wheel_viewer__Entry_openFile(
    Wheel_Allocator *allocator, Wheel_fs_Fs *e0, Wheel_fs_Path v0);
```

### アプリを検査してビルドする

1. `openFile` の実装を `viewer.platform.wh` と照合し、`load` の実装を `source.spec.wh` と照合する。呼び出し側の検査には依存先の公開宣言と契約を使う。
2. それぞれの本体で必要な作用が宣言の上限に収まるか検査する。例えば `source.wh` の `load` が `f!writeFile(path, "")` を呼ぶと、その本体を拒否する。C 側で実行時に許可を照会する必要はない。
3. アプリ作者が書いた本体をコンパイルし、プラットフォームから呼べる入口と、エフェクトの操作への呼び出しを実現する。Wheel の関数を通る間に、どのアロケーターを操作へ渡すかも処理系が決める。アプリ作者が C で入口を再実装したり、引数の転送処理を書いたりする工程はない。
4. 実行ファイルを作るときは、アプリ、選択したプラットフォームとエフェクトの実装、ランタイムをリンクする。ヘッダーの生成だけでは関数本体はそろわない。

## ランタイムが提供するもの

[wheel.h](wheel.h) は `Wheel_Text` などの共通型と `Wheel_Allocator__alloc`、[platform.h](platform.h) は `Wheel_Allocator__create` と `Wheel_Allocator__destroy` を提供する。これらは処理系に付属し、各アプリで共通に使う。`fs.effect.wh` や `viewer.platform.wh` から生成する対象には含めない。

## C との受け渡し規則

操作にはアロケーター、受け手、追加の実体引数、値引数を順に渡す。入口と通常の関数には暗黙の受け手がない。実体と値の各列は宣言順とする。公開する C の名前は仮引数名に依存しない。

| 対象 | 表現と責任 |
| --- | --- |
| `fs.Fs` | 提供者の不完全型へのポインタ。プラットフォームが呼び出し中の生存を保証する。同じ型の実体を二つ渡せる。Wheel の値として保存したり返したりできない |
| `Text` | `Wheel_Text` は `bytes` と `const unsigned char *data`。正しい UTF-8 のバイト数。終端文字は不要で、本文に U+0000 を含められる。Wheel の `len` は Unicode スカラー値の個数 |
| `Seq[Text]` | `Wheel_Texts` は要素数 `len` と `const Wheel_Text *items`。外側と各要素で寿命の規則を守る。長さ 0 ならポインタは NULL でもよい |
| `ℚ` と `ℚ` を基底とする型 | [有理数の受け渡し](#有理数の受け渡し)に従い、分子と分母をそれぞれ `Wheel_Int` で渡す |
| 選択型 | 宣言順のタグと、そのケースだけに対応するデータ。`Data(t)` は `tag = Wheel_fs_ReadResult__Case_Data` と `as_Data = t`。引数のない `NotFound` はタグだけを読む |
| 出口 | `failed`、`defined`、結果型の `value`。`defined` が偽のとき `value` を読まない。`or none` のない宣言で不在を渡すのは提供者の違反 |

| Wheel の出口 | failed | defined | 値 |
| --- | --- | --- | --- |
| `ret v` | false | true | v |
| `fail v` | true | true | v |
| `ret none` | false | false | なし |
| `fail none` | true | false | なし |

`readFile` は `may fail` を宣言し、`or none` は宣言していない。三つのケースについてそれぞれ正常と異常があり、六通りの組合せを許す。今回の `disk.c` はファイルが存在しなければ `ret NotFound`、不正な UTF-8 なら `fail ReadError("read failed")` を選ぶ。別の提供者が `fail NotFound` を返すこともできる。ケース名と終了方法を結びつけるには、提供者が `post` にその関係を明記する必要がある。外部実装が契約を守ることは引き続き信用する。

### 有理数の受け渡し

**初版の決定。** C と共有する入口・外部操作の値引数と結果には `Wheel_Rational` を使う。レコードの項目、ケースの中身、列の要素でも同じ型を使う。処理系は共通ヘッダー [wheel/wheel1/include/numbers.h](../../../wheel1/include/numbers.h) の `Wheel_Int` に続けて次の二つを提供する。コンパイラは有理数を使う公開宣言から作る C ヘッダーで `numbers.h` を取り込む。アプリごとに型を再定義しない。

```c
typedef struct {
    Wheel_Int numerator;
    Wheel_Int denominator;
} Wheel_Rational;

typedef struct {
    bool failed, defined;
    Wheel_Rational value;
} Wheel_Rational__Exit;
```

`numerator` は分子、`denominator` は分母。どちらも符号付き多倍長整数で、64 ビットに収まれば `small`、収まらなければ `large` が指す桁を使う。`Wheel_Rational__Exit` は結果そのものが有理数の呼び出しで、正常・異常と値の有無を一緒に返すための型である。`defined` が偽なら `value` は読まず、分母の検査もしない。

例えばプラットフォーム作者が 0.375 を入口に渡すとき、引数を次のように書ける。

```c
Wheel_Rational speed = {
    .numerator = { .small = 3 },
    .denominator = { .small = 8 }
};
```

| 向き | 処理系が保証すること |
| --- | --- |
| C から Wheel | 分母が 0 なら境界での契約違反として停止する。未約分の値と負の分母を受け入れ、正の分母を持つ既約分数に直す。例えば `6/16` は `3/8`、`6/−18` は `−1/3` になる |
| Wheel から C | 常に正の分母を持つ既約分数を渡す。整数 n は `n/1`、ゼロは `0/1` となる |

分母 0 は `fail` や不在を表さない。例えば C のゼロ初期化だけで作った `Wheel_Rational` は、値が必要な位置には渡せない。分子・分母の桁の保持には[引数と結果の寿命](#いつまで保持できるか)の規則をそれぞれ適用する。

[刻み](../../spec/06-operations.md#刻み)の基底が `ℚ` の場合も実際の値を渡す。例えば `2⁻⁷ × ℤ` の 0.375 は `3/8` として渡す。処理系内部で刻みの個数 48 として保持する場合も C 側での意味は変わらない。C からの値は正規化してから宣言した刻みや範囲への所属を検査し、丸めない。`1/3` はこの刻みに属さない。`ℤ` を基底とする型には従来の整数の規則を使う。

### C の名前

`_` は利用者が宣言した名前どうしをつなぐ。`__` の後ろは処理系が付けた役割を表す。役割の後にさらに利用者の名前が続くときは `_` でつなぐ。

| 対象 | 名前 |
| --- | --- |
| モジュール `fs` の型と実体 | `Wheel_fs_ReadResult`、`Wheel_fs_Fs` |
| 実体 `Fs` の操作 | `Wheel_fs_Fs_readFile` |
| 選択型のタグの型と各ケース | `Wheel_fs_ReadResult__Tag`、`Wheel_fs_ReadResult__Case_Data` |
| 出口 | `Wheel_fs_ReadResult__Exit`、`Wheel_Text__Exit` |
| 入口と通常の関数 | `Wheel_viewer__Entry_openFile`、`Wheel_source__Fn_load` |
| 処理系に付属する型と関数 | `Wheel_Text`、`Wheel_Allocator`、`Wheel_Allocator__alloc` |

[wheel の名前には `_` を使えない](../../spec/01-lexical.md)ので、利用者の宣言から `__` を含む名前は生じない。`Text.effect.wh` の `type Exit` や `Allocator.effect.wh` の `type alloc` も、付属の名前と重ならない。対象は C とする。C++ は `__` を含む名前を処理系用に予約している。

### いつまで保持できるか

1. 値引数は呼び出しが戻るまで読み取り専用で借りる。提供者が後から参照するなら自分の管理下に複製する。ファイルを開くために一時的に作る終端付き文字列などは提供者自身が解放する。
2. 返す値の可変長部分は、渡された `allocator` を使って確保する。引数をそのまま返す操作でも、引数の寿命が結果より短い場合に備えて複製する。スタック、一時領域、実体の内部を指す結果を返さない。提供者は戻った後に結果を書き換えず、`allocator` 自体も保持・破棄しない。失敗で渡す値も同じである。
3. 入口の `allocator` はプラットフォームが所有する。結果は次の呼び出しや実体の破棄を越えて使える。最後の利用が終わったら所有者が `Wheel_Allocator__destroy` で一括して解放する。実体と結果に破棄の順序制約はない。同じアロケーターで確保したメモリはすべてこの時点で失効する。

## 検証の記録

[wheel/design/proposals/effects/prototype.md](prototype.md) に設計検証用の試作、コンパイラ内部の処理例、検査方法と未検証の範囲をまとめた。試作の中間ファイルやコマンドは、上記三者の作業手順には含めない。
