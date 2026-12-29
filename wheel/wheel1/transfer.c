// 適合例 transaction の台帳。adapter.py が、app の出した C とつないで使う。
//     app <記録を受けるか 0/1> <受付番号> <振込元> <振込先> <金額> {<口座> <残高>}...
// 最初の取引が終わったときの出口、残高、履歴、確定の回数を JSON で一行に書く。
#include "bank.platform.h"
#include "platform.h"
#include <stdio.h>
#include <stdlib.h>

enum { ACCOUNTS = 8, EVENTS = 8 };

typedef struct {
    int64_t balance[ACCOUNTS];
    const char *events[EVENTS];
    int count;
} State;

struct Wheel_ledger_Ledger {
    State state;
    bool accepts;
    int commits;
    int finished;
    // 最初の取引が終わった直後の状態
    State first;
    int first_commits;
};

struct Wheel_ledger_Ledger__Tx {
    Wheel_ledger_Ledger *owner;
    State state;
};

static int accounts = 0;
static Wheel_ledger_Account opened[ACCOUNTS];

Wheel_ledger_Ledger__Tx *Wheel_ledger_Ledger__begin(Wheel_ledger_Ledger *self) {
    Wheel_ledger_Ledger__Tx *t = malloc(sizeof *t);
    if (t != nullptr) *t = (Wheel_ledger_Ledger__Tx){ self, self->state };
    return t;
}

static Wheel_Outcome finish(Wheel_ledger_Ledger__Tx *t, Wheel_Outcome how) {
    Wheel_ledger_Ledger *l = t->owner;
    if (how == Wheel_Committed) l->state = t->state, l->commits++;
    if (l->finished++ == 0) l->first = l->state, l->first_commits = l->commits;
    free(t);
    return how;
}
Wheel_Outcome Wheel_ledger_Ledger__commit(Wheel_ledger_Ledger__Tx *self) { return finish(self, Wheel_Committed); }
Wheel_Outcome Wheel_ledger_Ledger__rollback(Wheel_ledger_Ledger__Tx *self) { return finish(self, Wheel_RolledBack); }

static Wheel_ledger_Reply__Exit accepted(void) {
    return (Wheel_ledger_Reply__Exit){ .defined = true, .value = { .tag = Wheel_ledger_Reply__Case_Ok } };
}
static Wheel_ledger_Reply__Exit refused(Wheel_ledger_Reason__Tag why) {
    return (Wheel_ledger_Reply__Exit){ .failed = true, .defined = true, .value = { .tag = Wheel_ledger_Reply__Case_Err, .as_Err = { why } } };
}
// 口座の番号。知らない口座なら accounts
static int place(Wheel_ledger_Account p) {
    int i = 0;
    while (i < accounts && opened[i].opaque != p.opaque) i++;
    return i;
}
static bool is_open(Wheel_ledger_Account p) { return place(p) < accounts; }
static void record(Wheel_ledger_Ledger__Tx *t, const char *event) {
    if (t->state.count == EVENTS) abort();
    t->state.events[t->state.count++] = event;
}

Wheel_ledger_Reply__Exit Wheel_ledger_Ledger_debit(Wheel_Allocator *, Wheel_ledger_Ledger__Tx *self, Wheel_ledger_Account p, Wheel_Int n) {
    if (!is_open(p)) return refused(Wheel_ledger_Reason__Case_Closed);
    if (n.small > self->state.balance[place(p)]) return refused(Wheel_ledger_Reason__Case_Insufficient);
    self->state.balance[place(p)] -= n.small;
    return accepted();
}
Wheel_ledger_Reply__Exit Wheel_ledger_Ledger_credit(Wheel_Allocator *, Wheel_ledger_Ledger__Tx *self, Wheel_ledger_Account p, Wheel_Int n) {
    if (!is_open(p)) return refused(Wheel_ledger_Reason__Case_Closed);
    self->state.balance[place(p)] += n.small;
    return accepted();
}
Wheel_ledger_Reply__Exit Wheel_ledger_Ledger_accept(Wheel_Allocator *, Wheel_ledger_Ledger__Tx *self, Wheel_ledger_Request) {
    record(self, "Accepted");
    return accepted();
}
Wheel_ledger_Reply__Exit Wheel_ledger_Ledger_recordWithFee(Wheel_Allocator *, Wheel_ledger_Ledger__Tx *self, Wheel_ledger_Request t) {
    int64_t *from = &self->state.balance[place(t.source)];
    if (*from == 0) return refused(Wheel_ledger_Reason__Case_Insufficient);
    if (!self->owner->accepts) return refused(Wheel_ledger_Reason__Case_Unavailable);
    *from -= 1;
    record(self, "Accepted");
    return accepted();
}
Wheel_ledger_Entry__Exit Wheel_ledger_Ledger_reject(Wheel_Allocator *, Wheel_ledger_Ledger__Tx *self, Wheel_ledger_Request, Wheel_ledger_Reason) {
    record(self, "Rejected");
    return (Wheel_ledger_Entry__Exit){ .defined = true, .value = { Wheel_ledger_Entry__Case_Recorded } };
}

static Wheel_ledger_Account account(const char *text) {
    const int i = atoi(text);
    if (i < 0 || i >= accounts) exit(2);
    return opened[i];
}

int main(int argc, char **argv) {
    if (argc < 6 || argc % 2 != 0 || (argc - 6) / 2 > ACCOUNTS) return 2;
    Wheel_ledger_Ledger l = { .accepts = argv[1][0] == '1' };
    Wheel_Allocator *a = Wheel_Allocator__create();
    for (int i = 6; i < argc; i += 2) {
        if (atoi(argv[i]) != accounts) return 2;  // 口座は 0 からの続き番号
        opened[accounts] = Wheel_bank__Entry_open(a).value;
        l.state.balance[accounts++] = atoll(argv[i + 1]);
    }
    Wheel_ledger_Request t = {
        .ticket = { .tag = Wheel_ledger_Ticket__Case_Receipt, .as_Receipt = { .small = atoll(argv[2]) } },
        .source = account(argv[3]), .target = account(argv[4]),
        .amount = { .tag = Wheel_ledger_Amount__Case_Yen, .as_Yen = { .small = atoll(argv[5]) } },
    };
    Wheel_ledger_Reply__Exit e = Wheel_bank__Entry_submit(a, &l, t);
    if (e.failed || !e.defined || l.finished == 0) return 3;
    // 本体が値を渡せば確定し、失敗すれば取り消す。入口は、その値をそのまま返す。
    static const char *const reasons[] = { "Insufficient", "Closed", "Unavailable" };
    printf("{\"exit\": \"%s ", l.first_commits > 0 ? "ret" : "fail");
    if (e.value.tag == Wheel_ledger_Reply__Case_Ok) printf("Ok");
    else printf("Err(%s)", reasons[e.value.as_Err.tag]);
    printf("\", \"balances\": [");
    for (int i = 0; i < accounts; i++) printf("%s[%d, %lld]", i > 0 ? ", " : "", i, (long long)l.first.balance[i]);
    printf("], \"events\": [");
    for (int i = 0; i < l.first.count; i++) printf("%s\"%s\"", i > 0 ? ", " : "", l.first.events[i]);
    printf("], \"commits\": %d}\n", l.first_commits);
    Wheel_Allocator__destroy(a);
}
