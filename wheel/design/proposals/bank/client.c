// C で手書きした利用例。取引の実装は別の翻訳単位に置く。
#include "ledger.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

static void check(bool ok) {
    if (!ok) abort();
}

static void move(Ledger *db, Request t, bool cancel) {
    Ledger_Tx *s = Ledger_begin(db);
    check(s != NULL);
    check(!Ledger_Tx_debit(s, t).failed);
    check(!Ledger_Tx_credit(s, t).failed);
    if (t == Send) check(!Ledger_Tx_accept(s, t).failed);
    else check(!Ledger_Tx_refund(s, t).failed);
    if (cancel) check(Ledger_rollback(s) == Wheel_RolledBack);
    else check(Ledger_commit(s) == Wheel_Committed);
}

static void *repeat(void *owner) {
    for (int i = 0; i < 1000; ++i) {
        move(owner, Send, false);
        move(owner, Refund, false);
        move(owner, Send, true);
    }
    return NULL;
}

int main(void) {
    Ledger *db = openLedger((Books){.source=10, .target=2});
    check(db != NULL);
    move(db, Send, false);
    Books a = snapshot(db);
    check(a.source == 9 && a.target == 3 && a.accepted == 1);
    move(db, Refund, false);
    move(db, Send, true);
    Ledger_Tx *log = Ledger_begin(db);
    check(log && !Ledger_Tx_reject(log, Refuse).failed);
    check(Ledger_commit(log) == Wheel_Committed);
    pthread_t workers[2];
    for (int i = 0; i < 2; ++i) check(!pthread_create(&workers[i], NULL, repeat, db));
    for (int i = 0; i < 2; ++i) check(!pthread_join(workers[i], NULL));
    Books b = snapshot(db);
    check(b.source == 10 && b.target == 2 && b.accepted == 2001 && b.refunded == 2001 && b.rejected == 1);
    closeLedger(db);
    puts("bank: two writers, refund, rollback and separate rejection OK");
}
