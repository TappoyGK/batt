// プラットフォームの実装例。一つのロックで両方の実体の読み書きを保護する。
#include "turn.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

struct Progress { unsigned score; };
struct Replay { Move moves[2]; size_t count; };
struct ProgressTx { Progress draft; };
struct ReplayTx { Replay draft; };

typedef struct {
    SaveTurnTx tx;
    Progress *p;
    Replay *r;
    ProgressTx score;
    ReplayTx history;
} Draft;

static pthread_mutex_t gate = PTHREAD_MUTEX_INITIALIZER;
static unsigned starts, finishes;
static enum { Normal, RefuseStart, RefuseCommit, LoseConfirmation } fault;

static void unlock(void) {
    if (pthread_mutex_unlock(&gate) != 0) abort();
}

SaveTurnTx *saveTurn_begin(Progress *p, Replay *r) {
    if (fault == RefuseStart) return nullptr;
    Draft *d = malloc(sizeof *d);
    if (!d) return nullptr;
    if (pthread_mutex_lock(&gate) != 0) {
        free(d);
        return nullptr;
    }
    ++starts;
    *d = (Draft){.p=p, .r=r, .score={*p}, .history={*r}};
    d->tx = (SaveTurnTx){&d->score, &d->history, d};
    return &d->tx;
}

unsigned save(ProgressTx *p, unsigned score) {
    p->draft.score = score;
    return score;
}

Exit append(ReplayTx *r, Move move) {
    Replay *log = &r->draft;
    if (log->count == 2) return (Exit){true, Full};
    log->moves[log->count++] = move;
    return (Exit){false, Saved};
}

Outcome saveTurn_end(SaveTurnTx *tx, Decision decision) {
    Draft *d = tx->state;
    ++finishes;
    if (fault == RefuseCommit) decision = Rollback;
    printf("score %u -> %u, moves %zu -> %zu, %s, ",
           d->p->score, d->score.draft.score, d->r->count, d->history.draft.count,
           decision == Commit ? "commit" : "rollback");
    if (decision == Commit) {
        *d->p = d->score.draft;
        *d->r = d->history.draft;
    }
    unlock();
    free(d);
    if (fault == LoseConfirmation) return Unknown;
    return decision == Commit ? Committed : RolledBack;
}

// 読み手も同じロックの下で一組を取得し、途中の状態を観測しない。
typedef struct { unsigned score; Replay replay; } Snapshot;

static Snapshot readBoth(Progress *p, Replay *r) {
    if (pthread_mutex_lock(&gate) != 0) abort();
    Snapshot s = {p->score, *r};
    unlock();
    return s;
}

static void check(bool ok) {
    if (!ok) abort();
}

int main(void) {
    Progress pA = {7}, pB = {20};
    Replay rA = {{Left}, 1}, rB = {}, spare = {};
    const SaveTurnRow bindings[] = {
        {&pA, &rA},
        {&pB, &rB},
        {&pA, &spare},
    };
    const Arcade arcade = {.saveTurn = {bindings, sizeof bindings / sizeof bindings[0]}};
    Exit out;

    printf("pA + rA: ");
    check(turn(&arcade, &pA, &rA, 10, Right, &out) == Returned);
    Snapshot a = readBoth(&pA, &rA);
    check(!out.failed && out.value == Saved && a.score == 10 && a.replay.count == 2);
    check(a.replay.moves[0] == Left && a.replay.moves[1] == Right);
    puts("ret Saved");

    printf("pA + rA: ");
    check(turn(&arcade, &pA, &rA, 13, Left, &out) == Returned);
    a = readBoth(&pA, &rA);
    check(out.failed && out.value == Full && a.score == 10 && a.replay.count == 2);
    check(a.replay.moves[0] == Left && a.replay.moves[1] == Right);
    printf("fail Full (published score %u)\n", a.score);

    check(turn(&arcade, &pA, &rB, 99, Left, &out) == NotConnected);
    check(turn(&arcade, &pB, &rA, 99, Left, &out) == NotConnected);
    check(turn(&arcade, &pB, &spare, 99, Left, &out) == NotConnected);
    check(starts == 2 && finishes == 2);
    puts("pA + rB, pB + rA, pB + spare: not connected, no begin");

    printf("pA + spare: ");
    check(turn(&arcade, &pA, &spare, 13, Left, &out) == Returned);
    Snapshot s = readBoth(&pA, &spare);
    check(!out.failed && out.value == Saved && s.score == 13 && s.replay.count == 1);
    check(s.replay.moves[0] == Left && readBoth(&pA, &rA).replay.count == 2);
    Snapshot b = readBoth(&pB, &rB);
    check(b.score == 20 && b.replay.count == 0);
    puts("ret Saved");

    // 開始前の失敗と、本体が成功しても確定できなかった場合は区別する。
    fault = RefuseStart;
    out = (Exit){true, Full};
    check(turn(&arcade, &pB, &rB, 23, Right, &out) == StartFailed);
    check(out.failed && out.value == Full && finishes == 3);
    puts("pB + rB: start failed, no end, no exit");

    fault = RefuseCommit;
    printf("pB + rB: ");
    check(turn(&arcade, &pB, &rB, 23, Right, &out) == Conflict);
    b = readBoth(&pB, &rB);
    check(b.score == 20 && b.replay.count == 0 && out.failed && out.value == Full);
    puts("commit refused, no exit");

    // 確定後にその通知だけを失う。出口は書き換えず、再試行もしない。
    fault = LoseConfirmation;
    out = (Exit){true, Full};
    printf("pB + rB: ");
    check(turn(&arcade, &pB, &rB, 23, Right, &out) == Unconfirmed);
    b = readBoth(&pB, &rB);
    check(b.score == 23 && b.replay.count == 1 && out.failed && out.value == Full);
    check(starts == 5 && finishes == 5);
    puts("unconfirmed, no exit");
}
