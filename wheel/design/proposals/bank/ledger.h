#pragma once
typedef enum { Send, Refund, Refuse } Request;
typedef enum { Ok, Unavailable } Reply;
#include "ledger.tx.h"

// ホストによる初期化と観測。wheel からは見えない。
typedef struct { unsigned source, target, accepted, refunded, rejected; } Books;
Ledger *openLedger(Books initial);
void closeLedger(Ledger *);
Books snapshot(Ledger *);
