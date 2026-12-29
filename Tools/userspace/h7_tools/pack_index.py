#!/usr/bin/env python3
# pack_index.py RUNTAG CORPUS : (re)write the LEDGER_INDEX.tsv line for a run from the files now in proof_inputs/runs/<tag>/ (fork H Dec 20). Call after filtering the run ledger to PASS rows.
import sys,os,hashlib
tag,corp=sys.argv[1:3]
PI=os.path.expanduser('~/g5logs/proof_ledger/wt/Userspace/proof_inputs')
def md5(p): return hashlib.md5(open(p,'rb').read()).hexdigest() if os.path.isfile(p) else ''
led='runs/%s/%s_ledger.tsv'%(tag,tag); dif='runs/%s/%s_diffs.tsv'%(tag,tag); cov='runs/%s/%s_coverage.tsv'%(tag,tag)
line='\t'.join([tag,corp,'solo',led,md5(PI+'/'+led),dif,md5(PI+'/'+dif),cov,md5(PI+'/'+cov),'-'])
f=PI+'/evidence/run_specs/LEDGER_INDEX.tsv'
L=[l for l in open(f) if not l.startswith(tag+'\t')]
open(f,'w').write(''.join(L)+line+'\n'); print('indexed',tag)
