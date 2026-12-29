"""ret_gate.py (fork H, coordinator ruling Dec 29): ingest-time return-type gate.
exact2 need (ret_need_exact2): '-' stock never defines r3/f1; 'i','d','iu' stock defines it.
NEW runs (run_id not in ret_gate_grandfathered_runs.tsv): a ledger row typed v or '-' is accepted ONLY when exact2 says stock does not define r3/f1 (need == '-'); a row absent from the table is refused too.
Typed i/d where need is d (reverse check) stays refused as before. Once G's head-scan table is in force, head must also be VOID (checked by the generator head-scan gate).
GRANDFATHERED runs (ingested before Dec 29) keep the old rule: v refused when need is i/d; '-' refused only for rows on return_dash_refuse.tsv."""
def refuse(need, rt, run_id, grandfathered, on_dash_refuse):
    if run_id in grandfathered:
        return (need in ('i', 'd') and (rt == 'v' or (rt == '-' and on_dash_refuse))) or (need == 'd' and rt == 'i')
    if rt in ('v', '-'):
        return need != '-'
    return need == 'd' and rt == 'i'
