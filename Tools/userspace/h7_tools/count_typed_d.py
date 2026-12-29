#!/usr/bin/env python3
# count_typed_d.py DUMP : DUMP = PROOF_DUMP_STRICT_RET output of Tools/userspace/proof_ledger.py (every strict row with the ret type of each credit run ledger).
# Credit runs = the row's runs with verdict AGREE / AGREE-CTL in the generator (not a re-parse of run tags); type = RUNRET[(corpus,row)][run] = column 7 of that run's ledger row. '?' would mean an unresolved run tag.
import sys,collections
any_d=collections.Counter(); only_d=collections.Counter(); unres=0; tot=0
for l in open(sys.argv[1]):
    if l.startswith('#'): continue
    p=l.rstrip('\n').split('\t')
    if len(p)<6: continue
    tot+=1; ts=[x.rsplit(':',1)[-1] for x in p[4].split(',') if x]; unres+=ts.count('?'); ts=set(ts)
    if 'd' in ts:
        any_d[p[0]]+=1
        if ts<={'d'}: only_d[p[0]]+=1
print('strict rows',tot,'| any typed-d credit run',sum(any_d.values()),dict(any_d),'| every typed credit run is d',sum(only_d.values()),dict(only_d),'| unresolved run types',unres)
