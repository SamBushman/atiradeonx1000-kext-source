#!/usr/bin/env python3
"""mk_need.py: build ret_need_exact.tsv (same 7 columns as ret_need.tsv, drop-in via RETNEED=) from retdef_all.tsv, and retype_403.tsv for H's group-4 rows."""
import csv,sys,re,collections
OLD='/home/sam/g5logs/proof_ledger/wt/Userspace/proof_inputs/evidence/ret_type_audit_dec19/ret_need.tsv'
LED='/home/sam/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv'
L={'always':'A','some':'S','never':'N','none':'X'}
ex={}
for l in open('retdef_all.tsv'):
    q=l.rstrip('\n').split('\t')
    if l.startswith('#'): continue
    ex[(q[0],q[1])]=q
old={}
for l in open(OLD):
    q=l.rstrip('\n').split('\t')
    if l.startswith('#'): continue
    old[(q[0],q[1])]=q
def need(q): return 'i' if q[4] in('always','some') else ('d' if q[6] in('always','some') else '-')
rows=[]
for k,q in ex.items():
    o=old.get(k)
    rows.append((k[0],k[1],o[2] if o else '-',o[3] if o else '-',L[q[4]]+(q[5] if q[5]!='-' else ''),L[q[6]]+(q[7] if q[7]!='-' else ''),need(q)))
for k,o in old.items():
    if k not in ex: rows.append((o[0],o[1],o[2],o[3],o[4]+'?',o[5]+'?',o[6]))   # no exact analysis (not in the function table): old window value kept, marked ?
with open('ret_need_exact.tsv','w') as f:
    f.write('#corpus\tname\tstate\tledger_ret\tr3\tf1\tneed   (exact CFG analysis retdef.py; r3/f1 = A always/S some/N never/X no-return + W direct write, C call result; "?" = not analysed, old window value)\n')
    for r in sorted(rows): f.write('\t'.join(r)+'\n')
print('ret_need_exact rows',len(rows),'old-only (kept)',sum(1 for r in rows if r[4].endswith('?')))
# group 4
sys.path.insert(0,'/home/sam/g5logs/proof_ledger/wt/Userspace/proof_inputs/evidence/blockers_dec28')
led=list(csv.reader(open(LED),delimiter='\t'))[1:]
def is403(r):
    t=(r[6]+' | '+r[8]+' | '+r[9]+' | '+r[14]).lower()
    return r[5] in('NOT-ESTABLISHED','NO-EVIDENCE') and 'typed v but the stock audit' in t
g=[r for r in led if is403(r)]
C=collections.Counter()
with open('retype_403.tsv','w') as f:
    f.write('#corpus\tname\tstock_addr\told_need\texact_r3\texact_f1\texact_need\tflags\taction\n')
    for r in g:
        k=(r[0],r[1]); q=ex.get(k); o=old.get(k)
        if not q: f.write('\t'.join([r[0],r[1],r[2],o[6] if o else '?','?','?','?','NOT-ANALYSED','keep old need'])+'\n'); C['not analysed']+=1; continue
        n=need(q); fl=q[8]
        act='RETYPE '+n if n in('i','d') else 'TYPED-V-OK (r3 and f1 never defined: returns incoming values)'
        if n=='-': C['v ok']+=1
        else: C['retype '+n]+=1
        f.write('\t'.join([r[0],r[1],r[2],o[6] if o else '?',q[4]+':'+q[5],q[6]+':'+q[7],n,fl,act])+'\n')
print('group-4 rows',len(g),dict(C))
tr=collections.Counter()
for r in g:
    q=ex.get((r[0],r[1]))
    if q: tr[(old.get((r[0],r[1]),[0]*7)[6],need(q))]+=1
print('old->exact need over the 403:',dict(tr))
