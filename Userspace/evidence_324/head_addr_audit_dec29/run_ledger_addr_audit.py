#!/usr/bin/env python3
"""run_ledger_addr_audit.py (G Dec 29): for every run of proof_inputs/runs.tsv compare the head address column of the run ledger (col 4) with the head symbol address (by function name) of the CURRENT head image (nm files in void_scan_dec29/nm, md5-verified images) and with PROOF_LEDGER head_addr.
Per run: layout = CURRENT (>=90% of addressed rows equal current symbols), OLDER (<10%), MIXED; a CURRENT or MIXED run with rows != symbol is a mismatch list. Rows with '-' head address (solver runs resolving by symbol at run time) are counted separately.
usage: run_ledger_addr_audit.py PROOF_INPUTS_DIR OUT_RUNS.tsv OUT_ROWS.tsv"""
import sys,os,csv,collections
PI=sys.argv[1]
NM='/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/void_scan_dec29/nm/%s.nm'
SYM={}
for c,f in (('GLEngine','GLEngine'),('GLDriver','GLDriver'),('libGLProgrammability','glprog'),('VA','VA'),('GA','GA'),('libGL','libGL')):
    d={}
    for l in open(NM%f):
        a,t,n=l.split(None,2); d.setdefault(n.strip(),int(a,16))
    SYM[c]=d
LED={}
for r in csv.DictReader(open(os.path.join(PI,'..','PROOF_LEDGER.tsv')),delimiter='\t'):
    LED[(r['#corpus'],r['function'])]=(r['head_addr'],r['state'])
def sym(c,n):
    S=SYM[c]; return S.get(n) if n in S else S.get('_'+n) if '_'+n in S else S.get(n.lstrip('_'))
ro=open(sys.argv[2],'w'); rr=open(sys.argv[3],'w')
ro.write('run\tcorpus\trows\tdash\taddressed\teq_current_sym\tne_sym\tno_symbol\tlayout\tanchor\n'); rr.write('run\tcorpus\tname\trun_head_addr\tcurrent_sym\tledger_head_addr\tledger_state\tclass\n')
for l in open(os.path.join(PI,'runs.tsv')):
    q=l.rstrip('\n').split('\t')
    if l.startswith('#') or len(q)<3: continue
    run,c,led=q[0],q[1],q[2]
    p=os.path.join(PI,'runs',led)
    if not os.path.exists(p) or c not in SYM: continue
    n=dash=eq=ne=ns=0; anchor=''; rows=[]
    for ln in open(p):
        f=ln.rstrip('\n').split('\t')
        if ln.startswith('#anchor'): anchor=' '.join(f[1:4]); continue
        if ln.startswith('#') or len(f)<5: continue
        n+=1; name=f[1]
        try: h=int(f[3],16)
        except ValueError: dash+=1; continue
        if h==0 and f[3] in('0','0x0'): dash+=1; continue
        s=sym(c,name)
        if s is None: ns+=1; rows.append((name,h,None))
        elif s==h: eq+=1
        else: ne+=1; rows.append((name,h,s))
    addr=eq+ne+ns
    lay='NO-ADDR' if addr==0 else 'CURRENT' if eq/addr>=0.9 else 'OLDER' if eq/addr<0.1 else 'MIXED'
    ro.write('\t'.join(map(str,[run,c,n,dash,addr,eq,ne,ns,lay,anchor]))+'\n')
    if lay in('CURRENT','MIXED'):
        for name,h,s in rows:
            lh,ls=LED.get((c,name),('',''))
            rr.write('\t'.join([run,c,name,'%x'%h,'%x'%s if s else '',lh,ls,'NE-SYM' if s else 'NO-SYMBOL'])+'\n')
