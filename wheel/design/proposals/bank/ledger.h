// 取引ヘッダーとは独立に実装した、この例のデータと操作。
#pragma once
#include "bank.h"

struct Accounts { unsigned source, target; };
struct Journal { unsigned accepted, refunded, rejected; };
typedef enum { Send, Refund, Refuse } Request;
typedef enum { Ok, Unavailable } Reply;

Reply debit(AccountsTx *, Request);
Reply credit(AccountsTx *, Request);
Reply accept(JournalTx *, Request);
Reply refund(JournalTx *, Request);
Reply reject(JournalTx *, Request);
