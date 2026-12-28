// 単一スレッドのホスト。操作は作業用の実体だけを変更する。
#include "ledger.h"
#include <stdlib.h>

struct AccountsTx { Accounts work; };
struct JournalTx { Journal work; };

typedef struct {
    BankingTx tx;
    Accounts *a;
    Journal *j;
    AccountsTx balances;
    JournalTx history;
} Transfer;

BankingTx *banking_begin(Accounts *a, Journal *j) {
    Transfer *run = malloc(sizeof *run);
    if (!run) return nullptr;
    run->a = a;
    run->j = j;
    run->balances.work = *a;
    run->history.work = *j;
    run->tx = (BankingTx){&run->balances, &run->history, run};
    return &run->tx;
}

Outcome banking_end(BankingTx *tx, Decision decision) {
    Transfer *run = tx->state;
    if (decision == Commit) {
        *run->a = run->balances.work;
        *run->j = run->history.work;
    }
    free(run);
    return decision == Commit ? Committed : RolledBack;
}

typedef struct {
    LoggingTx tx;
    Journal *j;
    JournalTx history;
} Record;

LoggingTx *logging_begin(Journal *j) {
    Record *run = malloc(sizeof *run);
    if (!run) return nullptr;
    run->j = j;
    run->history.work = *j;
    run->tx = (LoggingTx){&run->history, run};
    return &run->tx;
}

Outcome logging_end(LoggingTx *tx, Decision decision) {
    Record *run = tx->state;
    if (decision == Commit) *run->j = run->history.work;
    free(run);
    return decision == Commit ? Committed : RolledBack;
}

Reply debit(AccountsTx *a, Request t) {
    if (t != Send || !a->work.source) return Unavailable;
    --a->work.source;
    return Ok;
}

Reply credit(AccountsTx *a, Request t) {
    if (t == Refund) ++a->work.source;
    else if (t == Send) ++a->work.target;
    else return Unavailable;
    return Ok;
}

Reply accept(JournalTx *j, Request t) {
    if (t != Send) return Unavailable;
    ++j->work.accepted;
    return Ok;
}

Reply refund(JournalTx *j, Request t) {
    if (t != Refund) return Unavailable;
    ++j->work.refunded;
    return Ok;
}

Reply reject(JournalTx *j, Request t) {
    if (t != Refuse) return Unavailable;
    ++j->work.rejected;
    return Ok;
}
