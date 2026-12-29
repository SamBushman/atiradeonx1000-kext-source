#!/usr/bin/env python3
"""run_anon_rows.py (G Dec 29): rows of credit-run ledgers whose function has no head symbol: run head address vs PROOF_LEDGER head_addr vs entry plausibility in the current head image (head_addr_audit.entry_ok logic)."""
import sys,os,csv,collections
sys.argv=[sys.argv[0],'/home/sam/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv','/home/sam/g5logs/proof_ledger/wt/Userspace/proof_inputs/head_pairing.tsv','/dev/null']
src=open('head_addr_audit.py').read().split("out=open(sys.argv[3]")[0]
exec(src)
PI='/home/sam/g5logs/proof_ledger/wt/Userspace/proof_inputs'
LED={(r['#corpus'],r['function']):(r['head_addr'],r['state']) for r in csv.DictReader(open(PI+'/../PROOF_LEDGER.tsv'),delimiter='\t')}
out=open('run_anon_rows.tsv','w'); out.write('run\tcorpus\tname\trun_head_addr\tentry_ok_run_addr\tledger_head_addr\tentry_ok_ledger_addr\tledger_state\tclass\n')
cnt=collections.Counter()
for l in open(PI+'/runs.tsv'):
    q=l.rstrip('\n').split('\t')
    if l.startswith('#') or len(q)<3: continue
    run,c,led=q[0],q[1],q[2]; p=os.path.join(PI,'runs',led)
    if not os.path.exists(p) or c not in HEAD: continue
    for ln in open(p):
        f=ln.rstrip('\n').split('\t')
        if ln.startswith('#') or len(f)<5: continue
        n=f[1]
        try: h=int(f[3],16)
        except ValueError: continue
        if h==0: continue
        S=SYM[c]
        if any(x in S for x in (n,'_'+n,n.lstrip('_'))): continue
        lh,ls=LED.get((c,n),('',''))
        ok1,_=entry_ok(c,h)
        try: L=int(lh,16); ok2,_=entry_ok(c,L) if L else (False,'')
        except ValueError: L=None; ok2=False
        cl='RUN==LEDGER' if L==h else 'RUN!=LEDGER'
        cl+=' run-entry-ok' if ok1 else ' run-entry-NOT-ok'
        cl+=' ledger-entry-ok' if ok2 else ' ledger-entry-NOT-ok'
        cnt[(c,cl)]+=1
        out.write('\t'.join([run,c,n,'%x'%h,str(ok1),lh,str(ok2),ls,cl])+'\n')
for k,v in sorted(cnt.items()): print(k,v)
