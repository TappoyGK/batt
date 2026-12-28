#include "ledger.h"
#include <pthread.h>
#include <stdlib.h>

struct Ledger { pthread_mutex_t gate; Books published; };
struct Ledger_Tx { Ledger *owner; Books work; };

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

Ledger_Tx *Ledger_begin(Ledger *db) {
    Ledger_Tx *s = malloc(sizeof *s);
    if (!s) return NULL;
    if (pthread_mutex_lock(&db->gate)) {
        free(s);
        return NULL;
    }
    *s = (Ledger_Tx){db, db->published};
    return s;
}

static void release(Ledger_Tx *s) {
    if (pthread_mutex_unlock(&s->owner->gate)) abort();
    free(s);
}

Wheel_Outcome Ledger_commit(Ledger_Tx *s) {
    s->owner->published = s->work;
    release(s);
    return Wheel_Committed;
}

Wheel_Outcome Ledger_rollback(Ledger_Tx *s) {
    release(s);
    return Wheel_RolledBack;
}

Ledger_Tx_debit_Exit Ledger_Tx_debit(Ledger_Tx *s, Request t) {
    unsigned *balance = t == Refund ? &s->work.target : &s->work.source;
    if (t == Refuse || !*balance) return (Ledger_Tx_debit_Exit){true, Unavailable};
    --*balance;
    return (Ledger_Tx_debit_Exit){false, Ok};
}

Ledger_Tx_credit_Exit Ledger_Tx_credit(Ledger_Tx *s, Request t) {
    if (t == Refund) ++s->work.source;
    else if (t == Send) ++s->work.target;
    else return (Ledger_Tx_credit_Exit){true, Unavailable};
    return (Ledger_Tx_credit_Exit){false, Ok};
}

#define RECORD(method, expected, counter) \
Ledger_Tx_##method##_Exit Ledger_Tx_##method(Ledger_Tx *s, Request t) { \
    if (t != expected) return (Ledger_Tx_##method##_Exit){true, Unavailable}; \
    ++s->work.counter; \
    return (Ledger_Tx_##method##_Exit){false, Ok}; \
}
RECORD(accept, Send, accepted)
RECORD(refund, Refund, refunded)
RECORD(reject, Refuse, rejected)
