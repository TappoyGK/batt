"""手数料付きの例に限って公開契約、振込の操作列、受付の二つの tx を読む。"""

from dataclasses import dataclass
from pathlib import Path
import re

from check_effect_contracts import ROOT, Change, check_success, compact, derive, operation, payment_path
from check_effects import Rejected, Tx, check_limit, effect_declarations, require_call
from check_modules import check_imports, module_sources, platform_name
from check_shared_effects import read_charge, required
from check_transactions import BANK_GROUPS, LEDGER, check_context, signature_of


APP = Path(__file__).resolve().parent
PLATFORM = (APP / "bank.platform.wh").read_text(encoding="utf-8")
ENTRY = (APP / "main.entry.wh").read_text(encoding="utf-8")
HEADER, (BODY,) = module_sources(ROOT, "fees")


def fee_in_contract(header):
    """失敗理由の優先順位を含む形だけを扱い、公開契約が要求する手数料を得る。"""
    clause = compact(header).partition("post match t.amount { ")[2].partition(" } post ")[0]
    rule = (
        "ledger.Yen(n) ↦ "
        "if t.source ∉ (dom(before.a.balance) ∖ before.a.closed) then result = ledger.Err(ledger.Closed) "
        "else if before.a.balance[t.source] < n then result = ledger.Err(ledger.Insufficient) "
        "else if t.target ∉ (dom(before.a.balance) ∖ before.a.closed) then result = ledger.Err(ledger.Closed) "
        "else if before.a.balance[t.source] < (if t.source = t.target then 0 else n) + "
    )
    suffix = (" then result = ledger.Err(ledger.Insufficient)"
              " else result = ledger.Ok ∨ result = ledger.Err(ledger.Unavailable)")
    match = re.fullmatch(re.escape(rule) + r"([1-9]\d*)" + re.escape(suffix), clause)
    if not match:
        raise Rejected("unsupported failure contract")
    return int(match[1])


@dataclass(frozen=True)
class Program:
    changes: tuple
    fee: int
    debit: Change
    record_rejection: bool


def load(*, ledger=LEDGER, header=HEADER, body=BODY, platform=PLATFORM, entry=ENTRY):
    # このアプリに渡すソースは、transfer の ledger と fees、こちらの bank と main。
    if {platform_name(s) for s in (header, body, entry)} != {"bank"}:
        raise Rejected("platform mismatch")
    check_imports(ROOT, entry)
    if "use ledger" not in platform.splitlines() or "use fees" not in entry.splitlines():
        raise Rejected("missing import")
    kinds, ops = effect_declarations(ledger, "ledger")
    transfer = signature_of(header, ops)[0]
    submit = signature_of(platform, ops)[0]
    client = signature_of(body, ops)
    caller, names, resolve = signature_of(entry, ops)
    if (client[0] != transfer or caller != submit
            or transfer.effects != ("ledger.Accounts", "ledger.Journal")
            or submit.effects != transfer.effects):
        raise Rejected("signature mismatch")
    if ("entry fn submit(" not in platform or "\nfn transfer(" not in header
            or "impl fn transfer(" not in body or "impl fn submit(" not in entry
            or submit.name != "submit" or transfer.name != "transfer"
            or submit.values != transfer.values or submit.values != ("ledger.Request",)
            or submit.result != transfer.result or submit.result != "ledger.Reply"
            or "failed ⇔ false" not in platform or "post failed ⇔ result ≠ ledger.Ok" not in header):
        raise Rejected("unexpected interface")

    check_success(ledger, header, body)
    changes, writer, fee = payment_path(ledger, body)
    if writer != "recordWithFee" or fee != fee_in_contract(header):
        raise Rejected("fee mismatch")
    # 末尾の記録が、受け取った口座に行う出金も同じ tx の許可に含める。
    delegated = required(client, read_charge(ledger, fee=fee), "j!recordWithFee(a; t)")
    direct = {client[2](op) for op in re.findall(r"(a!\w+)\(", body.split("\n{\n")[1])}
    check_limit(direct | delegated, transfer.allowed)
    check_context(transfer.allowed, transfer.effects, kinds, ("bank", "bank"), True, BANK_GROUPS)

    code = compact(entry.split("\n{\n", 1)[-1])
    match = re.fullmatch(
        r"let reply: ledger\.Reply ≔ tx \{ fees\.transfer!\((\w+), (\w+); t\) \} "
        r"match reply \{ ledger\.Ok ↦ ledger\.Ok ledger\.Err\(e\) ↦ "
        r"(?:let _: ledger\.Entry ≔ tx \{ (\w+!reject)\(t, e\) \} )?ledger\.Err\(e\) \} \}", code)
    if not match:
        raise Rejected("unsupported submit")
    a, j, reject = match.groups()
    groups = {Tx(require_call(caller, names, transfer, (a, j)))}
    if reject:
        groups.add(Tx(frozenset({resolve(reject)})))
        if operation(ledger, "Journal!reject") != (
                "Journal!reject(t: Request, reason: Reason): Entry post ¬failed "
                "post after = before with { history ≔ before.history ++ [Rejected(t, reason)] }"):
            raise Rejected("missing rejected entry")
    check_limit(groups, submit.allowed)
    check_context(submit.allowed, submit.effects, kinds, ("bank", "bank"), False, BANK_GROUPS)
    return Program(tuple(changes), fee, derive(ledger, "Accounts!debit"), bool(reject))
