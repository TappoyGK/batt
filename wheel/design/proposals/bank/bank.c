#include "ledger.h"
#include <pthread.h>
#include <stdlib.h>

struct Ledger { pthread_mutex_t gate; Books published; };
struct LedgerTx { Ledger *owner; Books work; };

Ledger *openLedger(Books initial) {
    Ledger *db = malloc(sizeof *db);
    if (!db) return NULL;
    if (pthread_mutex_init(&db->gate, NULL)) {
        free(db);
        return NULL;
    }
    db->published = initial;
    return db;
}

void closeLedger(Ledger *db) {
    if (pthread_mutex_destroy(&db->gate)) abort();
    free(db);
}

Books snapshot(Ledger *db) {
    if (pthread_mutex_lock(&db->gate)) abort();
    Books value = db->published;
    if (pthread_mutex_unlock(&db->gate)) abort();
    return value;
}

LedgerTx *Ledger_begin(Ledger *db) {
    LedgerTx *s = malloc(sizeof *s);
    if (!s) return NULL;
    if (pthread_mutex_lock(&db->gate)) {
        free(s);
        return NULL;
    }
    *s = (LedgerTx){db, db->published};
    return s;
}

static void release(LedgerTx *s) {
    if (pthread_mutex_unlock(&s->owner->gate)) abort();
    free(s);
}

Outcome Ledger_commit(LedgerTx *s) {
    s->owner->published = s->work;
    release(s);
    return Committed;
}

Outcome Ledger_rollback(LedgerTx *s) {
    release(s);
    return RolledBack;
}

LedgerTx_debitExit LedgerTx_debit(LedgerTx *s, Request t) {
    unsigned *balance = t == Refund ? &s->work.target : &s->work.source;
    if (t == Refuse || !*balance) return (LedgerTx_debitExit){true, Unavailable};
    --*balance;
    return (LedgerTx_debitExit){false, Ok};
}

LedgerTx_creditExit LedgerTx_credit(LedgerTx *s, Request t) {
    if (t == Refund) ++s->work.source;
    else if (t == Send) ++s->work.target;
    else return (LedgerTx_creditExit){true, Unavailable};
    return (LedgerTx_creditExit){false, Ok};
}

#define RECORD(method, expected, counter) \
LedgerTx_##method##Exit LedgerTx_##method(LedgerTx *s, Request t) { \
    if (t != expected) return (LedgerTx_##method##Exit){true, Unavailable}; \
    ++s->work.counter; \
    return (LedgerTx_##method##Exit){false, Ok}; \
}
RECORD(accept, Send, accepted)
RECORD(refund, Refund, refunded)
RECORD(reject, Refuse, rejected)
