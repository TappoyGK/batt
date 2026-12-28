// この例に固定した値の型と操作。取引の型は公開宣言から arcade.h に生成する。
#pragma once
#include "arcade.h"

typedef enum { Left, Right } Move;
typedef enum { Saved, Full } Reply;
typedef struct { bool failed; Reply value; } Exit;

// 取引内の操作にだけ渡す実体。公開中の Progress * を save に渡せない。
unsigned save(ProgressTx *p, unsigned score);
Exit append(ReplayTx *r, Move move);

// 接続拒否と打ち切りはホストに通知する。Returned のときだけ出口を書き込む。
typedef enum { Returned, NotConnected, StartFailed, Unconfirmed, Conflict } Status;
