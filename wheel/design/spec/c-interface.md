# 初版の C 境界仕様

[仕様09　作用とエフェクト](09-effects.md#初版で扱う通常のエフェクト)の入口と通常の外部操作に適用する。ここでの型は、同じ環境でビルドする C と Wheel の間の受け渡しに使う。保存形式、通信形式、Wheel 内部の配置は規定しない。実装との差は[照合表](../coverage.md)に分けた。

## 1　誰が何を書くか

| 入力 | コンパイラが作る C ヘッダー | 関数を実装する人 | 呼ぶ人 |
| --- | --- | --- | --- |
| `viewer.platform.wh` | `viewer.platform.h` の全入口 | アプリ作者が `.entry.wh` に書く | プラットフォーム作者が C から呼ぶ |
| `fs.effect.wh` | `fs.effect.h` の実体の不完全型と全操作 | エフェクト作者が C に書く | アプリ作者が Wheel から呼ぶ |
| `d.spec.wh` | `d.spec.h` の共有できる型。通常の関数を C に公開しない | 通常の関数はモジュール作者が `.wh` に書く | Wheel の利用側 |

`header` は指定した公開宣言とその参照先の公開宣言だけを読む。実装の有無、呼び出し箇所、最適化の結果で宣言を変えない。使用する付属ヘッダーと依存先の型の宣言を取り込み、同じ型を複数のヘッダーから参照しても一度だけ定義する。`app` がアプリ本体をコンパイルする工程は独立している。C の提供者に渡すものにアプリや外部操作の本体は含まれない。

```c
Wheel_fs_ReadResult__Exit Wheel_viewer__Entry_openFile(
    Wheel_Allocator *allocator, Wheel_fs_Fs *e0, Wheel_fs_Path v0);
Wheel_fs_ReadResult__Exit Wheel_fs_Fs_readFile(
    Wheel_Allocator *allocator, Wheel_fs_Fs *self, Wheel_fs_Path v0);
```

引数は結果の確保に使うアロケーター、操作なら受け手、追加の実体、値の順。実体と値はそれぞれ宣言順。実体は提供者が定義した構造体への非 NULL ポインタで、呼び出し中は生存する。型が同じでも実体は別々に渡せる。外部状態の契約の項目を C の構造体に強制しない。具体例の全ファイルは[ファイルの読み取り](../proposals/effects/README.md#作者が書くもの)にある。

## 2　出口と違反

戻り型 T には `bool failed`、`bool defined`、T の C 型の `value` を順に持つ構造体を使う。型名の `__Exit` は終了方法と値の有無を一緒に渡すための接尾辞である。

| Wheel | failed | defined | 処理系が読む内容 |
| --- | --- | --- | --- |
| `ret v` または末尾の v | false | true | v |
| `fail v` | true | true | v |
| `ret none` | false | false | なし |
| `fail none` | true | false | なし |

`defined` が偽なら `value` の解釈、検査、参照先の読み取りを一切行わない。`or none` のない宣言では不在が違反になる。`failed` が真でも値があれば同じ型と寿命の規則を適用する。ケース名から `failed` は決めない。

[異常終了の契約](08-contracts.md#異常終了の契約)にかかわらず、ヘッダーは同じ `__Exit` を使う。既定では `failed` を偽にする義務がある。`may fail` なら両方を許し、`failed ⇔ P` なら P と一致させる。操作の実装を提供する側がこの保証を負い、処理系は他の事後条件と同様に信用する。入口では Wheel 側の実装が保証を負う。

C から入る値は入口の引数と操作の結果の両方で、形を検査し、各成分を下記の手順で正規化し、[宣言した型への所属](05-types.md#4所属条件の展開)を調べてから使用する。範囲や定義域を実際の引数・項目に対して調べる。入口の `pre` も呼び出し側の責任として入口で検査する。外部実装が引き受けた状態の保証や `post` の正しさは[提供者を信用する](09-effects.md#4外部状態について使える保証)。

C 境界の表現違反と実行時に検出した契約違反では、処理系は理由を標準エラーに出し `abort()` する。四つの出口はどれも返さない。非 NULL ポインタの有効性、整列、配列の実際の容量、初期化、寿命、個体の出所は C 提供者が保証する。壊れたアドレスを安全に検査できるという保証はない。

## 3　数と文字

| Wheel | C | C から受ける条件 |
| --- | --- | --- |
| `Bool` | `bool` | 真か偽 |
| `Char` | `uint32_t` | 0 から 0x10FFFF まで、0xD800〜0xDFFF を除く Unicode スカラー値 |
| `Text`、`Seq[Char]` | `Wheel_Text` | `size_t bytes` と `const unsigned char *data`。指定バイト数全体が正しい UTF-8。終端不要で U+0000 も内容に含む |
| `ℤ`、`ℕ` | `Wheel_Int` | `ℕ` は非負。範囲を限定した場合は下の規則を適用 |
| `ℚ` | `Wheel_Rational` | `Wheel_Int numerator`、`Wheel_Int denominator` の順。分母は 0 以外 |
| 刻み、部分型、集合を型とする位置 | 基底または要素の C 型 | 実際の値で所属を調べる。刻みの個数への置換や丸めをしない |

`Wheel_Int` は `int64_t small` と `const Wheel_Digits *large` の順。`large == NULL` なら `small`、それ以外は桁列だけを読む。`Wheel_Digits` は `bool negative`、`size_t len`、`const uint32_t *digits` の順。各桁は 0 以上 10 億未満で下位から並ぶ。C からの余分な上位の 0 は除き、負のゼロと空の桁列は 0 とする。Wheel からは符号付き 64 ビットに収まる値を必ず `small` で渡し、それ以外は最上位の桁を非ゼロにする。

有理数は分母の符号を分子に移して約分し、必ず正の分母を持つ既約分数で C に渡す。ゼロは 0/1。`6/−18` と `−1/3` は同じ値である。[初期化例](../proposals/effects/README.md#有理数の受け渡し)と付属の [numbers.h](../../wheel1/include/numbers.h) を参照。

### 範囲を限定した整数

1. 型引数を代入して別名を展開する。整数の基底の上下限を取る。`ℤ` は両端なし、`ℕ` は下限 0。整数の刻み自体は端を与えない。
2. 各部分型の条件を最上位の `∧` で分ける。束縛した整数自身と、符号を含められる整数リテラルの `=`、`<`、`≤`、`>`、`≥` だけから閉区間を作る。左右の入れ替えと括弧を許す。`x < 5` の上限は 4。全区間の共通部分を取る。ほかの条件は幅の決定に使わず、所属の検査にはすべて使う。`pre`、呼び出し元の値、実装中の計算は使わない。
3. 両端が決まった空でない区間全体が収まる最初の型を **`uint8_t`、`uint16_t`、`uint32_t`、`int8_t`、`int16_t`、`int32_t`、`int64_t`** の順で選ぶ。該当型がない場合、空区間、片端でも未確定の場合は `Wheel_Int`。各型の全範囲を使う。処理系内部の予約値で幅を変えない。

| 最小値 | 最大値 | C 型 |
| --- | --- | --- |
| 0 | 255 | `uint8_t` |
| 0 | 256 | `uint16_t` |
| −128 | 127 | `int8_t` |
| −129 | 127 | `int16_t` |
| 0 | 4294967295 | `uint32_t` |
| 0 | 4294967296 | `int64_t` |
| −9223372036854775808 | 9223372036854775807 | `int64_t` |
| 0 | 18446744073709551615 | `Wheel_Int` |

例えば `{ n ∈ ℕ | n ≤ 30 }` は別名を使っても直接書いても `uint8_t`。C の 31 はこの型に入るが、Wheel の所属違反になる。C の呼び出し前に起きた切り詰めは検出できない。

## 4　複合値

| Wheel | C の内容を並べる順 |
| --- | --- |
| `(A, B, …)` | 各成分を `p0`、`p1`、… に持つ構造体 |
| レコード | 格納項目だけを宣言順に持つ構造体。計算項目は元の項目から Wheel が求める。格納項目がなければ `unsigned char unused_` 一つを置き、値に含めない |
| 直和型 | `tag` と無名の共用体。タグは宣言順に 0 から。引数のあるケース K ごとに `as_K` を置く。引数一つならその型、複数なら組と同じ項目を持つ構造体。引数のあるケースがなければ共用体を省く |
| `Seq[T]` | `size_t len` と `const T *items`。添字の昇順。T が `Char` なら第3節、`Text` なら `Wheel_Texts` |
| `Set[T]` | `size_t len` と `const T *items`。`Set[Char]` も `uint32_t` の配列を使う |
| `S ⇀ B`、`S → B` | `size_t len` と `const Pair *items`。Pair は S の要素型の `key`、B の `value` を順に持つ構造体。下記の位置による写像だけは例外 |

表の T などは対応する C 型を指す。タグが宣言外なら違反。選んだケースの引数だけを読む。配列の長さは要素数で、本文だけはバイト数を使う。長さ 0 なら NULL も許し、参照しない。正なら NULL は違反。長さと一要素の大きさの積を折り返して確保・参照してはならない。桁列にも適用する。

型の置き換えは内側から行う。`Seq[Seq[Char]]` と `Seq[Text]` は同じ `Wheel_Texts` になる。外側の長さは本文の個数、各本文の長さは UTF-8 のバイト数である。`Set[Char]` の長さはスカラー値の個数である。いずれも終端文字を加算せず、本文中の U+0000 も一文字として扱う。

- 集合は全要素を調べてから同じ値を一つにする。写像は同じキーが二度あれば値が同じでも違反。いずれも正規化後の [Wheel の等値](05-types.md#等値を計算できる条件)を使う。例えば 1/2 と 2/4 は集合では一要素、写像の二つのキーなら違反。構造体のバイト列やポインタの比較では判定できない。
- 部分写像では `dom(m) ⊆ S`、全域写像では `dom(m) = S` が必要。全域では余分なキーも不足も違反。`Bool → T` は偽と真の両方を一度ずつ要する。無限の定義域を有限の配列で覆うことはできない。所属を検査できるかは[仕様08](08-contracts.md)に従い、検査不能な条件を省いたまま C から受け取れない。
- Wheel からは集合の各要素、写像の各対応を一度ずつ渡す。配列の順は未規定。C からの順も意味を持たない。
- **位置による写像**　入口の結果そのものが `indices(x) → T` で x がその入口の列の仮引数なら、`Seq[T]` の形で位置順に渡す。結果の要素数は x の位置の数に一致する。本文の場合も位置はスカラー値で数える。`⇀`、入れ子、操作の結果などにはこの省略を適用しない。

## 5　個体、隠された型、再帰

`entity Player` と `entity Bullet` には異なる構造体型を与える。C で値としてコピーできる固定長のハンドルを使う。`opaque` は処理系専用で、0 は無効。C は同じアプリの同じ実行で受け取った同じ種類の値だけを渡せる。合成、種類の変換、順序や算術への利用、別の実行への持ち越しを認めない。同一性は何回受け渡しても保つ。ハンドル単体はアロケーターの破棄後も有効である。処理系は未使用の表現が尽きたら停止し、同じ実行で別の個体と取り違えない。出所の完全な検査を要求しない。

```c
typedef struct { uint64_t opaque; } Wheel_game_Player;
typedef struct { uint64_t opaque; } Wheel_game_Bullet;
```

`entry[S, E]` のようにアプリが選ぶ型は `typedef const struct Wheel_arcade_S__Value *Wheel_arcade_S;` のような型ごとに異なる不透明なポインタとする。C は受け取った値だけを同じ具体化に戻せる。NULL は違反。参照先の寿命は第7節に従う。ポインタの一致に Wheel の等値の意味はない。作用変数は値引数に含めない。

### 再帰を含む型を配置する手順

1. 共有する型から、具体化したレコード、直和型、組の間に、格納項目、ケースの各引数、組の各成分を値として含む辺を張る。列、集合、写像の配列は既にポインタを通るので、この辺に含めない。配列の要素型そのものについても同じ手順を行う。
2. 戻り道がある辺だけを `const T *` にする。自身への辺と相互に戻れる型どうしの辺をすべて含む。構造体の前方宣言を置き、値で含む型の定義を先に出す。入口や操作には一番外側の値を従来どおり渡す。
3. 使用中の再帰辺の NULL、または現在たどっている経路上の同じ型・同じアドレスへの再入は違反。配列を経由する循環も含む。調べ終えた子を別の経路から共有することは許す。共有の有無で値の等しさを変えない。

`type Tree ≔ Leaf(ℕ) | Fork(Tree, Tree)` の場合は次の形になる。

```c
typedef struct Wheel_d_Tree Wheel_d_Tree;
typedef enum { Wheel_d_Tree__Case_Leaf, Wheel_d_Tree__Case_Fork } Wheel_d_Tree__Tag;
struct Wheel_d_Tree {
    Wheel_d_Tree__Tag tag;
    union {
        Wheel_Int as_Leaf;
        struct { const Wheel_d_Tree *p0; const Wheel_d_Tree *p1; } as_Fork;
    };
};
```

`Seq[Tree]` は `const Wheel_d_Tree *items` のまま。葉の `as_Leaf` にもポインタは足さない。`type Nest[T] ≔ End | More(Nest[Seq[T]])` のように際限なく違う具体化が必要な宣言は初版の C 境界では拒否する。

## 6　ヘッダーの名前と適用範囲

- モジュール m が宣言した型 T は `Wheel_m_T`。`use` での別名を使わない。実体 E の操作 f は `Wheel_m_E_f`、入口 f は `Wheel_m__Entry_f`。タグとケースは型名に `__Tag`、`__Case_K` を付ける。`_` を書けない Wheel の識別子と処理系が付ける名前を区別する。
- レコードの項目名には元の綴りを使う。C23 のキーワードと `asm`、`NULL`、`offsetof`、`unreachable` には末尾に `_` を付ける。
- 型名の部品には、組み込みなら `__Bool`、`__Char`、`__Int`、`__Rational`、`__Text`、幅が決まった整数なら `__Int16`、`__UInt8` などを使う。宣言された型なら `_m_T`。型引数があれば `__Of` と各引数の部品を宣言順に続ける。条件だけが違って C 型が同じなら部品も同じ。
- 列と集合は `__Seq`、`__Set` に要素、写像は `__Map` にキーと値、組は `__Tuple` に成分数の十進表記と各成分の部品を続ける。外側ではその先頭に `Wheel` を置く。例は `Wheel__Seq_port_Draw`、`Wheel__Set__Char`、`Wheel__Map__Int__Text`、`Wheel__Tuple2__Int__Bool`。写像の組には写像名に `__Pair` を付ける。`Seq[Text]` の外側だけは付属の `Wheel_Texts` を使う。位置で渡す写像は対応する列の名前を使う。
- 出口は C 型名に `__Exit` を付ける。`bool`、`Char`、幅付き整数はそれぞれ `Wheel_Bool__Exit`、`Wheel_Char__Exit`、`Wheel_UInt32__Exit` などを使う。`Char` は同じ `uint32_t` を使う整数と区別する。
- 同じ C 名に異なる宣言が必要になる場合は両方を示してヘッダーの作成とアプリのビルドを拒否する。宣言の出現順で連番を付けない。

初版では関数値を C に渡す呼び出し規約や捕捉した値の寿命を定めない。入口や外部操作が直接または格納する成分として関数型を要求したら、宣言とそこまでの項目を示して C 接続を拒否する。実体も値に変換できない。C に公開しない Wheel の関数、計算項目、アプリが選ぶ不透明な型の内部にこの制限を広げない。`.spec.wh` に共有しない型があっても無関係な入口を拒否しない。`.tx.wh` の接続は初版の範囲外。

### 集合と全域写像を一緒に渡す例

`game.spec.wh` で `entity Player` と宣言する。`board.platform.wh` の次の入口は、参加者全員に一つずつ点数を対応させた写像を受け取り、表示用の文字と自然数の組を一つ返す。どの文字と数を選ぶかはこの宣言では規定しない。

```wheel
use game

entry fn showScore(players: Set[game.Player], scores: (players → ℕ)): (Char, ℕ)
```

処理系が `board.platform.h` から使えるようにする宣言を示す。`Wheel_game_Player` は第5節の型。ここでは入口で使う型だけを抜き出した。

```c
typedef struct {
    size_t len;
    const Wheel_game_Player *items;
} Wheel__Set_game_Player;

typedef struct {
    Wheel_game_Player key;
    Wheel_Int value;
} Wheel__Map_game_Player__Int__Pair;

typedef struct {
    size_t len;
    const Wheel__Map_game_Player__Int__Pair *items;
} Wheel__Map_game_Player__Int;

typedef struct { uint32_t p0; Wheel_Int p1; } Wheel__Tuple2__Char__Int;
typedef struct {
    bool failed, defined;
    Wheel__Tuple2__Char__Int value;
} Wheel__Tuple2__Char__Int__Exit;

Wheel__Tuple2__Char__Int__Exit Wheel_board__Entry_showScore(
    Wheel_Allocator *allocator, Wheel__Set_game_Player v0, Wheel__Map_game_Player__Int v1);
```

受け取り済みの別々の個体を a と b とする。参加者の配列が `[a, a, b]`、対応の配列が `[(b, 2), (a, 7)]` なら受け取れる。参加者は二人であり、配列長 3 と 2 の比較では判定できない。対応が `[(a, 7), (a, 7)]` なら重複、`[(a, 7)]` なら不足で、いずれもアプリの本体を呼ぶ前に停止する。

## 7　寿命

- プラットフォームが入口に `Wheel_Allocator *` を渡す。入口から操作に渡すアロケーターは処理系が選ぶ。グローバルなアロケーターを要求しない。
- 値引数の参照先は呼び出しが戻るまで読み取り専用で借りる。後で利用する側は必要な部分を自分で複製する。
- 返す値の参照先は入れ子の末端まで、その呼び出しで渡されたアロケーターに確保する。桁列、再帰の子、不透明な状態にも適用する。結果が入力と等しい場合や異常終了の場合も同じである。途中の一時領域や前回の入力への依存を残さない。
- 受け手は渡されたアロケーターを保持・破棄しない。入口の結果は所有者が `Wheel_Allocator__destroy` するまで有効。前の状態から次の状態を得た後に、前の状態だけをまとめて破棄できる。呼び出しが入れ子になってもこの規則は変わらない。

[境界の照合](../check_c_interface.py)はこの仕様の表と C の宣言例を検査する。実装との比較方法と差分は[照合表](../coverage.md)を参照。
