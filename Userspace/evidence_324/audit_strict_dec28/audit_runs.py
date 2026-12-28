#!/usr/bin/env python3
"""G Dec 28: recompute status-0 gates for rows moved to strict, from the ingested raw outs in proof-ledger runs/.
usage: audit_runs.py LEDGER_WT ROWS_FILE  (ROWS_FILE: names, one per line)"""
import re,sys,os,glob,collections
wt=sys.argv[1]; rows=[l.strip() for l in open(sys.argv[2]) if l.strip()]
runs=os.path.join(wt,'Userspace/proof_inputs/runs')
need={}
for l in open(os.path.join(wt,'Userspace/proof_inputs/evidence/ret_type_audit_dec19/ret_need.tsv')):
    p=l.rstrip('\n').split('\t')
    if len(p)>=7: need[(p[0],p[1])]=p[6]
pat=re.compile(r'^(AT|DT) (\S+)\s+trial (\d+) mode (\d+): stock st=(\d+) r3=(\w+)(?: f1=\w+)? dg=(\w+) \| rebuilt st=(\d+) r3=(\w+)(?: f1=\w+)? dg=(\w+)')
def parse(f):
    d=collections.defaultdict(list)
    if not os.path.exists(f): return d
    for l in open(f,errors='replace'):
        m=pat.match(l)
        if m: g=m.groups(); d[g[1]].append(g)
    return d
res={}
for r in sorted(glob.glob(runs+'/*/')):
    run=os.path.basename(r.rstrip('/'))
    if not re.search(os.environ.get('RUNRE', r'f36[0-3]|f354|f369|f37[0-9]|f38[0-9]|f304_sib_g07|f350_h8t|f359'),run): continue
    led=r+'launch_listing/ledger.tsv'
    if not os.path.exists(led):
        g=glob.glob(r+'*_ledger.tsv'); led=g[0] if g else None
    if not led or not os.path.exists(led): continue
    L={}
    for l in open(led):
        p=l.rstrip('\n').split('\t')
        if len(p)>=7 and not l.startswith('#'): L[p[1]]=p
    H=parse(r+'head.out.txt'); R=parse(r+'rot.out.txt'); S=parse(r+'same.out.txt')
    sm=open(r+'same.out.txt',errors='replace').read() if os.path.exists(r+'same.out.txt') else ''
    sameok=bool(re.search(r' 0 differ',sm)) and 'RESULT: PASS' in sm
    cov={}
    cf=glob.glob(r+'*_coverage.tsv')
    if cf:
        for l in open(cf[0]):
            p=l.rstrip('\n').split('\t')
            if not l.startswith('#') and len(p)>=5: cov[p[1]]=(p[2],p[3],p[4])
    rcs=[open(r+f).read().strip() for f in('head.rc','rot.rc','same.rc') if os.path.exists(r+f)]
    for n in rows:
        if n in L:
            h=H.get(n,[]); ro=R.get(n,[])
            dt=sum(1 for x in h if x[0]=='DT'); r3d=sum(1 for x in h if x[5]!=x[8])
            sn=sum(1 for x in h if x[4]=='0')
            rdt=len(ro); rb=sum(1 for x in ro if x[4]=='0' and x[7]=='0')
            c=cov.get(n,('?','?','?'))
            sdt=len(S.get(n,[]))
            hk={(x[2],x[3]):x for x in h}
            xl=sum(1 for x in ro if (x[2],x[3]) in hk and hk[(x[2],x[3])][4:7]!=x[4:7])   # stock result head vs rot leg, same trial
            ret=L[n][6]; nd=need.get(('GLEngine',n)) or need.get(('GLDriver',n)) or '?'
            ok=len(h)>=50 and dt==0 and sn>=20 and rdt>=20 and rb>=20 and c[0]==c[1] and sameok and all(x=='0' for x in rcs)
            flag=[]; info=''
            if len(h)<50: flag.append('trials<50')
            if dt: flag.append('realDT')
            if sn<20: flag.append('stockN<20')
            if rdt<20: flag.append('rotDT<20')
            if rb<20: flag.append('rotBoth<20')
            if c[0]!=c[1]: flag.append('cov %s/%s'%(c[1],c[0]))
            if not sameok: flag.append('same?')
            if sdt: flag.append('sameDT%d'%sdt)
            info=' xleg%d'%xl
            if any(x!='0' for x in rcs): flag.append('rc'+','.join(rcs))
            if nd=='i' and ret!='i': flag.append('NOT typed i (ret=%s)'%ret)
            if nd in('i','d','f') and ret!=nd and not (ret in('i','d') and nd=='i'): flag.append('type ret=%s need=%s'%(ret,nd))
            res.setdefault(n,[]).append((run,len(h),dt,r3d,sn,rdt,rb,'%s/%s'%(c[1],c[0]),ret,nd,('OK' if ok and not flag else 'CHECK '+' '.join(flag))+info))
for n in rows:
    for t in res.get(n,[('NO-RUN',)]): print(n,*t,sep='\t')
