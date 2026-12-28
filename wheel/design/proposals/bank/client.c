// C の呼び出し側から、別にコンパイルしたホストの取引を検査する。
#include "ledger.h"
#include <stdio.h>
#include <stdlib.h>

static void check(bool ok) {
    if (!ok) abort();
}

// 通常関数には取引用の実体だけが必要。提供者や他の実体には依存しない。
static Reply deposit(AccountsTx *a, Request t) {
    return credit(a, t);
}

int main(void) {
    Accounts a = {10, 2};
    Journal j = {}, other = {};
    const BankingRow pair = {&a, &j};
    const LoggingRow single = {&j};
    const Bank bank = {.banking = {&pair, 1}, .logging = {&single, 1}};
    check(banking_connected(bank.banking, &a, &j));
    check(logging_connected(bank.logging, &j));
    check(!banking_connected(bank.banking, &a, &other));

    BankingTx *send = banking_begin(&a, &j);
    check(send != nullptr);
    check(debit(send->arg1, Send) == Ok);
    check(deposit(send->arg1, Send) == Ok);
    check(accept(send->arg2, Send) == Ok);
    check(a.source == 10 && a.target == 2 && j.accepted == 0);
    check(banking_end(send, Commit) == Committed);
    check(a.source == 9 && a.target == 3 && j.accepted == 1);

    BankingTx *back = banking_begin(&a, &j);
    check(back != nullptr);
    check(deposit(back->arg1, Refund) == Ok);
    check(refund(back->arg2, Refund) == Ok);
    check(banking_end(back, Commit) == Committed);
    check(a.source == 10 && j.refunded == 1);

    // 同じ提供者で開始し直し、確定済みの振込と返金を残して今回の分だけ取り消す。
    BankingTx *cancel = banking_begin(&a, &j);
    check(cancel != nullptr);
    check(debit(cancel->arg1, Send) == Ok);
    check(accept(cancel->arg2, Send) == Ok);
    check(banking_end(cancel, Rollback) == RolledBack);
    check(a.source == 10 && j.accepted == 1 && j.refunded == 1);

    LoggingTx *log = logging_begin(&j);
    check(log != nullptr);
    check(reject(log->arg1, Refuse) == Ok);
    check(logging_end(log, Commit) == Committed);
    check(j.accepted == 1 && j.refunded == 1 && j.rejected == 1);
    puts("bank: shared provider, typed arguments, rollback, separate rejection OK");
}
