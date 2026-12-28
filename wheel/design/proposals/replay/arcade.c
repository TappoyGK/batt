#include "turn.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct { unsigned score; Move moves[2]; size_t count; } State;
struct Game { pthread_mutex_t gate; State visible; };
struct GameTx { Game *owner; State work; };

static unsigned starts, commits, rollbacks;
static enum { Normal, RefuseStart, RefuseCommit, LoseConfirmation } fault;

static void check(bool ok) {
    if (!ok) abort();
}

GameTx *Game_begin(Game *g) {
    if (fault == RefuseStart) return NULL;
    GameTx *s = malloc(sizeof *s);
    if (!s) return NULL;
    if (pthread_mutex_lock(&g->gate)) {
        free(s);
        return NULL;
    }
    ++starts;
    *s = (GameTx){g, g->visible};
    return s;
}

GameTx_saveExit GameTx_save(GameTx *s, unsigned score) {
    s->work.score = score;
    return (GameTx_saveExit){false, score};
}

GameTx_appendExit GameTx_append(GameTx *s, Move move) {
    if (s->work.count == 2) return (GameTx_appendExit){true, Full};
    s->work.moves[s->work.count++] = move;
    return (GameTx_appendExit){false, Saved};
}

static Outcome finish(GameTx *s, bool publish) {
    if (publish) s->owner->visible = s->work;
    check(!pthread_mutex_unlock(&s->owner->gate));
    free(s);
    if (fault == LoseConfirmation) return Unknown;
    return publish ? Committed : RolledBack;
}

Outcome Game_commit(GameTx *s) {
    ++commits;
    return finish(s, fault != RefuseCommit);
}

Outcome Game_rollback(GameTx *s) {
    ++rollbacks;
    return finish(s, false);
}

static State snapshot(Game *g) {
    check(!pthread_mutex_lock(&g->gate));
    State value = g->visible;
    check(!pthread_mutex_unlock(&g->gate));
    return value;
}

int main(void) {
    Game a = {PTHREAD_MUTEX_INITIALIZER, {7, {Left}, 1}};
    Game b = {PTHREAD_MUTEX_INITIALIZER, {.score=20}};
    GameTx_appendExit out;
    check(turn(&a, 10, Right, &out) == Returned);
    State first = snapshot(&a);
    check(!out.failed && out.value == Saved && first.score == 10 && first.count == 2);
    check(first.moves[0] == Left && first.moves[1] == Right);
    check(turn(&a, 13, Left, &out) == Returned);
    State second = snapshot(&a);
    check(out.failed && out.value == Full && second.score == 10 && second.count == 2);
    check(second.moves[0] == Left && second.moves[1] == Right);
    check(starts == 2 && commits == 1 && rollbacks == 1);
    puts("save 10 + Right committed, save 13 + Full rolled back to 10");

    fault = RefuseStart;
    check(turn(&b, 23, Right, &out) == StartFailed);
    check(starts == 2 && commits == 1 && rollbacks == 1 && out.failed && out.value == Full);
    fault = RefuseCommit;
    check(turn(&b, 23, Right, &out) == Conflict);
    check(snapshot(&b).score == 20 && snapshot(&b).count == 0 && out.failed && out.value == Full);
    fault = LoseConfirmation;
    check(turn(&b, 23, Right, &out) == Unconfirmed);
    check(snapshot(&b).score == 23 && snapshot(&b).count == 1 && out.failed && out.value == Full);
    check(starts == 4 && commits == 3 && rollbacks == 1);
    check(!pthread_mutex_destroy(&a.gate) && !pthread_mutex_destroy(&b.gate));
    puts("start failed, commit refused, lost confirmation: no exit or retry");
}
