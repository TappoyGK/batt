// C で手書きした利用例。取引の実装は別の翻訳単位に置く。
#include "ledger.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

static void check(bool ok) {
    if (!ok) abort();
}

static void move(Ledger *db, Request t, bool cancel) {
    LedgerTx *s = Ledger_begin(db);
    check(s != NULL);
    check(!LedgerTx_debit(s, t).failed);
    check(!LedgerTx_credit(s, t).failed);
    if (t == Send) check(!LedgerTx_accept(s, t).failed);
    else check(!LedgerTx_refund(s, t).failed);
    if (cancel) check(Ledger_rollback(s) == RolledBack);
    else check(Ledger_commit(s) == Committed);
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
    LedgerTx *log = Ledger_begin(db);
    check(log && !LedgerTx_reject(log, Refuse).failed);
    check(Ledger_commit(log) == Committed);
    pthread_t workers[2];
    for (int i = 0; i < 2; ++i) check(!pthread_create(&workers[i], NULL, repeat, db));
    for (int i = 0; i < 2; ++i) check(!pthread_join(workers[i], NULL));
    Books b = snapshot(db);
    check(b.source == 10 && b.target == 2 && b.accepted == 2001 && b.refunded == 2001 && b.rejected == 1);
    closeLedger(db);
    puts("bank: two writers, refund, rollback and separate rejection OK");
}
