#include "turn.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct { unsigned score; Move moves[2]; size_t count; } State;
struct Game { pthread_mutex_t gate; State visible; };
struct Game_Tx { Game *owner; State work; };

static unsigned starts, commits, rollbacks;
static enum { Normal, RefuseStart, RefuseCommit, LoseConfirmation } fault;

static void check(bool ok) {
    if (!ok) abort();
}

Game_Tx *Game_begin(Game *g) {
    if (fault == RefuseStart) return NULL;
    Game_Tx *s = malloc(sizeof *s);
    if (!s) return NULL;
    if (pthread_mutex_lock(&g->gate)) {
        free(s);
        return NULL;
    }
    ++starts;
    *s = (Game_Tx){g, g->visible};
    return s;
}

Game_Tx_save_Exit Game_Tx_save(Game_Tx *s, unsigned score) {
    s->work.score = score;
    return (Game_Tx_save_Exit){false, score};
}

Game_Tx_append_Exit Game_Tx_append(Game_Tx *s, Move move) {
    if (s->work.count == 2) return (Game_Tx_append_Exit){true, Full};
    s->work.moves[s->work.count++] = move;
    return (Game_Tx_append_Exit){false, Saved};
}

static Wheel_Outcome finish(Game_Tx *s, bool publish) {
    if (publish) s->owner->visible = s->work;
    check(!pthread_mutex_unlock(&s->owner->gate));
    free(s);
    if (fault == LoseConfirmation) return Wheel_Unknown;
    return publish ? Wheel_Committed : Wheel_RolledBack;
}

Wheel_Outcome Game_commit(Game_Tx *s) {
    ++commits;
    return finish(s, fault != RefuseCommit);
}

Wheel_Outcome Game_rollback(Game_Tx *s) {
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
    Game_Tx_append_Exit out;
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
