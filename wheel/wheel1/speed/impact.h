// 命中処理の測定で、共通のホストと、手書き版と生成版が共有する入出力。
#pragma once
#include <stddef.h>
#include <stdint.h>

typedef struct { int64_t key, value; } Row;

// ホストが毎回新しく用意する入力。個体は番号で表す。並びはどれも任意で、同じキーは二度現れない。
// hp の並びは呼び出しに引き渡すので、上書きしてよい。ほかは読むだけにする。
typedef struct {
    size_t players, hps, hits, targets, powers;
    const int64_t *player;
    Row *hp;
    const int64_t *hit;
    const Row *target, *power;
} Input;

// 共通の消費先。一つの世界の全 HP と生存者を読む。
void consume(const Row *hp, size_t players, const int64_t *alive, size_t count);

// 入力の条件を調べ、更新し、結果を消費する。条件を満たさなければ、何も消費せずに false を返す。
// 作業用の領域は、戻るまでに手放す。
bool advance(const Input *in);
bool replay(const Input *in);
