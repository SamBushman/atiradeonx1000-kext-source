#!/usr/bin/env python3
# typedcheck.py EVAL_TSV LEDGER : refuse (exit 1) if any PASS row of the run is typed v (or '-') in the ledger that was RUN while that row is on the RETURN-UNVERIFIED list or the 1077 v-exit table (coordinator Dec 28: reruns must be TYPED i; a v-typed PASS cannot leave the disclosure line). Override only with ALLOW_V=1 for runs that are knowingly v-typed (records them). fork H Dec 28
import sys,os
W=os.path.expanduser('~/g5logs/proof_ledger/wt/Userspace/proof_inputs/')
ev,led=sys.argv[1:3]
U={l.rstrip('\n').split('\t')[0].strip() for l in open(W+'return_unverified_list.tsv') if not l.startswith('#')}
U|={l.rstrip('\n').split('\t')[1] for l in open(W+'return_unverified_list.tsv') if '\t' in l and not l.startswith('#')}
T={l.split('\t')[1] for l in open(os.path.expanduser('~/g5logs/proof_ledger/h7/vexit_cons_1077_table.tsv')) if '\t' in l}
P={l.split('\t')[0] for l in open(ev) if not l.startswith('#') and l.rstrip('\n').split('\t')[9]=='PASS'}
bad=[]
for l in open(led):
    q=l.rstrip('\n').split('\t')
    if l.startswith('#') or len(q)<7: continue
    if q[1] in P and q[6] in ('v','-') and (q[1] in U or q[1] in T): bad.append(q[1])
if bad and os.environ.get('ALLOW_V')!='1':
    print('TYPEDCHECK REFUSED: %d PASS row(s) typed v but on the RETURN-UNVERIFIED list / 1077 table: %s'%(len(bad),', '.join(bad[:8]))); sys.exit(1)
print('typedcheck ok (%d v-typed PASS rows tolerated: %s)'%(len(bad),'ALLOW_V' if bad else 'none'))
