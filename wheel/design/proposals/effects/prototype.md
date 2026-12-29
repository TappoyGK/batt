# 通常の effect の接続を検証する試作

[wheel/design/proposals/effects/README.md](README.md) の分担を検証するための記録。ここで使う Python の生成器は、例の実行に必要な Wheel の一部を処理する。以下の出力ファイル名と翻訳手順は試作での選択であり、wheel1 の出力形式を規定しない。

## wheel1 の成果物を照合する

実装の順序と判定は [wheel/wheel1/implementation.md の手順 7](../../../wheel1/implementation.md#7-通常の-effect-を-c-に接続する) を参照。以下ではリポジトリのルートから、[check.py](check.py) を入力の準備と実行結果の照合に使う。

1. 次のコマンドで `read`、`second`、`write`、`exits` の四つの入力を作る。各ディレクトリに入るのは Wheel の五ファイルだけである。手元で変更した入力があるときは新しい出力先を使う。

   ```sh
   python3.12 -B wheel/design/proposals/effects/check.py --prepare tmp/wheel-effects/inputs
   ```

2. まず `inputs/read` を対象に **wheel1 自身**で公開ヘッダーを生成し、アプリをコンパイルする。下の配置は検査への渡し方で、wheel1 の CLI や内部ファイル名は実装者が決める。

   ```text
   tmp/wheel-effects/compiled/read/
       include/fs.effect.h
       include/viewer.platform.h
       *.o
   ```

   `*.o` はアプリとランタイムのオブジェクト一式。検査側でプラットフォームと提供者をコンパイルするため、それらのオブジェクトとコマンド用の `main` は含めない。[wheel.h](wheel.h) と [platform.h](platform.h) に宣言した関数をリンクできるようにする。試作のアロケーターを使う場合は [wheel.c](wheel.c) を一度だけコンパイルしてここに加える。

3. 一例を実行する。提供者とプラットフォームは指定した二枚のヘッダーを使ってコンパイルし、指定先直下の全 `.o` とリンクする。失敗したらその場で止まり、試作のヘッダーやアプリで穴埋めしない。

   ```sh
   python3.12 -B wheel/design/proposals/effects/check.py --compiled tmp/wheel-effects/compiled --case read
   ```

4. 残る三例も同じ配置で用意し、`--case read` を外して照合する。最適化を切った版は別ディレクトリで同じ検査を行う。ファイルの出所は検査から判別できないため、wheel1 のビルドと照合に使ったコマンドを対にして記録する。

### 同じ型の実体の取り違えを検出する

`second` の入口は次のとおり。読み取り先を選ぶのはここである。

```wheel
on viewer
use source

impl fn openFile(a: fs.Fs, b: fs.Fs; path: fs.Path): fs.ReadResult !{b!readFile} {
    source.load!(b; path)
}
```

[second.c](second.c) は別々の呼び出し回数を持つ二つの実体を渡す。入口の b は 1 番で、転送先の `load` では 0 番になる。常に先頭の実体を渡す実装も、同じ操作を二度呼ぶ実装も失敗する。静的検査と実行結果の両方を確認する。

## 作者に渡すファイルと試作内部のファイル

| 用途 | 入力 | 試作での出力 |
| --- | --- | --- |
| エフェクト作者とプラットフォーム作者の C をコンパイルする | `fs.effect.wh`、`viewer.platform.wh` | `include/fs.effect.h`、`include/viewer.platform.h` |
| アプリの Wheel コードを Clang で実行できる形に翻訳する | 上の公開宣言と `source.spec.wh`、`source.wh`、`main.entry.wh` | `internal/source.spec.h`、`internal/source.c`、`internal/main.entry.c` |

[check.py](check.py) は最初に `include` の二枚だけを生成し、提供者の [disk.c](disk.c) とプラットフォームの [viewer.c](viewer.c) をオブジェクトファイルにする。この時点では `internal` もアプリのオブジェクトファイルも存在しない。

次に [generate.py](generate.py) が `internal` の三ファイルを生成する。アプリの実装と試作ランタイム [wheel.c](wheel.c) をコンパイルし、各作者のオブジェクトファイルとリンクして実行する。提供者の差し替えでは `disk.o` の代わりに `mock.o` をリンクする。他のオブジェクトは再利用する。

### アプリを翻訳した結果

以下は `main.entry.wh` と `source.wh` に書かれた二つの関数を試作が翻訳した結果である。どちらも実装の末尾で受け取った出口をそのまま返す。二つの引数 `e0` と `v0` はそれぞれ最初の実体引数と値引数を指す。

```c
Wheel_fs_ReadResult__Exit Wheel_viewer__Entry_openFile(Wheel_Allocator *allocator, Wheel_fs_Fs *e0, Wheel_fs_Path v0) {
    return Wheel_source__Fn_load(allocator, e0, v0);
}

Wheel_fs_ReadResult__Exit Wheel_source__Fn_load(Wheel_Allocator *allocator, Wheel_fs_Fs *e0, Wheel_fs_Path v0) {
    return Wheel_fs_Fs_readFile(allocator, e0, v0);
}
```

呼び先の [disk.c](disk.c) は `self` が持つディレクトリを使ってファイルを開く。`Wheel_Allocator__alloc(allocator, n, 1)` が返した場所に直接読み、UTF-8 を検査して `Data` を返す。空ファイルなら長さ 0 の `Data` を返す。書き込みの操作はこの経路に現れない。

この例の提供者は指定したディレクトリ直下の通常ファイルを想定する。ディレクトリの隔離や書き込みの原子性は保証しない。`ReadError` を返すまでに出力用に確保した領域も `Wheel_Allocator__destroy` まで残る。プラットフォームは正しい UTF-8 の名前を渡す。

二つの末尾式は出口全体を転送する。[wheel/design/spec/07-evaluation.md の途中で値を束縛する規則](../../spec/07-evaluation.md)まで C の `return` に置き換えてはいけない。使わない結果でも外部操作は消去できない。同じ引数で再度呼んでも、最初の結果で代用できない。

### アロケーターの選択

内部の操作にどのアロケーターを渡すかは処理系が選ぶ。上の例では結果をそのまま入口から返すので、同じ `allocator` を渡せる。例えば読み取った本文の長さだけを返すなら、本文を参照する最後の計算が済み次第、本文用の一時アロケーターを破棄できる。部分列やエラーメッセージが生き残る場合は、その参照も数える。判断できない場合は入口のアロケーターを使えばよい。この場合、一回の長い入口の中では不要になった結果が蓄積する。

[試作ランタイム](wheel.c) は正のサイズの要求ごとに管理用ヘッダーとデータをまとめて `malloc` し、アロケーターごとの単方向リストにつなぐ。破棄時にはリストをたどり、各ブロックを `free` する。長さが C の表現範囲を超える場合や確保に失敗した場合は打ち切る。操作の `fail` や `none` を捏造しない。短命な領域の自動選択、並行呼び出しの安全性、任意の処理のメモリ上限は今回確認していない。

### 操作の契約を変える検査

例えば利用側が「`ReadError` は必ず異常終了」と仮定した場合を [check_verification.py](../../check_verification.py) で調べる。`load` の公開宣言にだけ次の条件を書くと、提供者が `ret ReadError("")` を返す反例がある。

```wheel
fn load(src: fs.Fs; path: fs.Path): fs.ReadResult !{src!readFile}
    may fail
    post match result {
        fs.ReadError(_) ↦ failed
        _ ↦ true
    }
```

次に、検査用の `fs.effect.wh` で `readFile` 自身に同じ条件を加える。この宣言では `ReadError` に `fs.` を付けない。各ケースの引数に一つずつ文字列を与えると、許される六通りのうち `ret ReadError` だけが消え、残る五通りは `load` の条件を満たす。元の例の契約は変更していない。この比較では Python の探索モデルが公開契約から応答を選び、実機の C 実装を検証しない。

## batt からの継承と変更案

[batt の Fs 実装](../../../../effects/fs/impl/fs.c) は `batt_arena` を受け取り、呼び出し側が所有する場所にファイル内容を読み込む。この分担を継承する。試作ではアロケーターの内部構造を提供者から隠し、[wheel/design/ir.md の表現と寿命の選択](../../ir.md)でアロケーターを使い分けられるようにする。呼び出し側が寿命を管理する分、提供者が持つ既存のバッファをそのまま結果にしたい場合は複製が必要になる。

[batt の宣言](../../../../effects/fs/fs.effect.bt) は `extern C` で生成と破棄も公開する。今回は提供者の `disk.h` で初期化引数と破棄方法を公開する案を試した。ディレクトリを指定する版とメモリ上の版で初期化方法が違っても、アプリが読む `fs.effect.wh` は同じでよい。代わりにプラットフォーム作者は選んだ提供者のヘッダーをもう一枚読む。初期化の型の不一致は C のコンパイル時に検出する。プラットフォームが複数の C 実装を同時に組み込むための動的な切り替えは試していない。

[wheel1 の現行ランタイム](../../../wheel1/runtime.c) は内部で文字を `wh_char` として扱う。C 境界の UTF-8 はファイル入出力で利用しやすい一方、添え字で文字を扱う計算には復号や別表現への変換が必要になる。この例では本文をそのまま返すため復号した列を作っていない。変換を含む時間・メモリの比較は未実施である。

## Python の試作だけを検査する

リポジトリのルートから実行する。最初の二つは一時ディレクトリで上の手順を検査する。

```sh
python3.12 -B wheel/design/proposals/effects/check.py
python3.12 -B wheel/design/proposals/effects/check.py --sanitize
```

C との接続に必要な生成ヘッダー二枚だけを保存する場合は `--headers` を使う。

```sh
python3.12 -B wheel/design/proposals/effects/generate.py --headers tmp/effect-example/include
```

個々の翻訳結果を調べる `--unit` と全五ファイルを一か所に出す `--out` は試作を調べるためのオプションである。

```sh
python3.12 -B wheel/design/proposals/effects/generate.py --unit wheel/design/examples/platform/fs.effect.wh
python3.12 -B wheel/design/proposals/effects/generate.py --out tmp/effect-example/debug
```

## 検査する範囲

- `fs.effect.wh` 単独で操作のヘッダーが決まる。入口のヘッダーにはアプリが不要で、`main.entry.wh` の検査と出力には `source.wh` が不要である。
- 書き込みを許さない本体を拒否する。書き込みを許した別の入口では [writer.c](writer.c) から実際に保存する。本文中の NUL を保存し、ファイル名中の NUL は拒否する。
- 読み取りでは空、非 ASCII、NUL、1 MiB を越えるファイル、不正な UTF-8、存在しない名前を試す。読み取り先を差し替え、同じ `NotFound` で異なる終了方法を観測する。
- [probe.c](probe.c) は別の操作 `fn Fs!readMany(paths: Seq[Text]): Seq[Text] or none` に `may fail` を宣言して使う。二つの実体の呼び出し回数が独立していること、入力の寿命を越えて結果を保持できること、別のアロケーターで確保と破棄を 1,000 回行った後も最初の結果を読めること、四つの出口を検査する。
- [作用の検査](../../check_permissions.py) と [契約からの探索](../../check_verification.py) では実体の格納、契約内の作用、操作結果についての保証のない仮定を検出する。作用上限の検査だけでは `f!readFile(42)` を検出できない。生成器は [型の検査](../../type_rules.py) も使い、第 1 引数の `ℤ` と `fs.Path` の不一致として拒否する。

この生成器は具体的な `Text`、`Seq[Text]`、上記形式の選択型、実体を仮引数から選んで値引数を同じ順序で末尾転送する関数に限定している。一般の型検査や契約の C 出力、任意の列や再帰型、数値の外部表現、非末尾呼び出しの寿命解析は扱わない。初版でこの範囲を越える接続が必要になった場合は、対応する外部表現とその実行例を追加してから受理する。
