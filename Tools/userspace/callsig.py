#!/usr/bin/env python3
"""callsig.py - call-site argument-register setup comparison, stock vs rebuilt head, for every CLOSED ledger row (fork H, Dec 19, #360 follow-up).
For each call (bl / bctrl) it takes the straight-line window of up to 24 instructions before the call (stops at an earlier call or any branch) and records
which argument registers were WRITTEN there: GPRs r3..r10, FPRs f1..f13.  Signature per call = (kind, #FPR-arg-regs written (cap 3), #GPR-arg-regs written, highest GPR arg reg written).
A function is flagged when the sorted multiset of call signatures differs between stock and rebuilt.  Two flag levels:
  FPR  : the multiset of per-call FPR-written counts differs (class change float<->double/GPR: the #360 signature: stock writes no FPR for the float arg, rebuilt does)
  GPR  : only the GPR counts differ (usually scheduling / pass-through differences; informational)
Heuristic evidence (the window cannot see arguments passed through unchanged); NOT closure evidence by itself."""
import sys,os,collections,csv
sys.path.insert(0,os.path.expanduser('~/wt_perf_p2/Tools/userspace'))
import machoutil
from capstone import *
from capstone.ppc import *
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN); md.detail=True
IMG=os.path.expanduser('~/g5logs/proof_ledger/ca/img/')
import sys as _s
HEADOVR=_s.argv[1] if len(_s.argv)>1 else None
CORP={'GLEngine':('stock_gleng_GLEngine','head_gleng'),'GLDriver':('stock_gld_ATIRadeonX1000GLDriver','head_gld'),
      'libGLProgrammability':('stock_libGLProgrammability.dylib',HEADOVR or 'head_glprog'),'GA':('stock_ga_ATIRadeonX1000GA','head_ga'),'VA':('stock_va_ATIRadeonX1000VADriver','head_va')}
TAILCALLS=bool(os.environ.get('CALLSIG_TAIL'))
GP={'r%d'%i for i in range(3,11)}; FP={'f%d'%i for i in range(1,14)}
CLOSED={'PROVEN-STATIC','PROVEN-SEMANTIC','VERIFIED-DIFFERENTIAL','DOCUMENTED-DEVIATION','INTEGRATION-COVERED'}
def sigs(code,base):
    ins=list(md.disasm(code,base)); out=[]
    for k,i in enumerate(ins):
        mn=i.mnemonic
        tail=False
        if mn=='b':
            try:
                t=int(i.op_str,0); tail = t<base or t>=base+len(code)
            except Exception: tail=False
        if mn in('bl','bctrl','bctrl+','bla','blrl') or (TAILCALLS and (tail or (mn=='bctr' and k+1>=len(ins)))):
            kind='call'
            gw=set(); fw=set(); n=0; j=k-1
            while j>=0 and n<24:
                p=ins[j]; pm=p.mnemonic
                if pm in('bl','bctrl','bctrl+','bla','blrl','b','blr','bctr','beq','bne','blt','bgt','ble','bge','bdnz','bdz','bso','bns','bdnzl') or pm.startswith('b'): break
                if not (pm.startswith(('st','cmp','mt','fcmp','dcb','icb','sync','isync','eieio','tw','crxor','cror','crand','creqv','crnor','crandc','crorc','crnand','mcrf')) or pm in ('nop',)):
                    nm=p.op_str.replace(' ','').split(',')[0]
                    if nm in GP: gw.add(nm)
                    elif nm in FP: fw.add(nm)
                j-=1;n+=1
            hi=max([int(r[1:]) for r in gw],default=0)
            out.append((kind,min(len(fw),3),len(gw),hi))
    return out
def hsym_by_name(H,name,aliases):
    idx=H.__dict__.setdefault('_byname',None)
    if idx is None:
        idx={}
        for s in H.syms:
            if s['sect']>0 and (s['type']&0xe)==0xe: idx.setdefault(s['name'],s['value'])
        import subprocess,re
        ms=[n for n in idx if n.startswith(('_Z','__Z'))]
        if ms:
            out=subprocess.run(['c++filt'],input='\n'.join(n[1:] if n.startswith('__Z') else n for n in ms),capture_output=True,text=True).stdout.split('\n')
            for n,d in zip(ms,out):
                q=re.sub(r'\(.*$','',d); q=re.sub(r'<.*>','',q) if False else q
                key=q.replace('::','__')
                idx.setdefault(key,idx[n]); idx.setdefault('_'+key,idx[n])
        H._byname=idx
    for n in (name,'_'+name,'__'+name,aliases.get(name,'')):
        if n and n in idx: return idx[n]
    return None
def load(p):
    return machoutil.load(p)
def fn_starts(m):
    return sorted(set(s['value'] for s in m.syms if s['sect']>0 and (s['type']&0xe)==0xe))
if __name__=='__main__':
    led=os.path.expanduser('~/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv')
    rows=[l.rstrip('\n').split('\t') for l in open(led)][1:]
    res=[]; stat=collections.Counter()
    cache={}
    aliases={}
    try:
        for l in open(os.path.expanduser('~/g5logs/proof_ledger/wt/Userspace/proof_inputs/long_name_alias.map')):
            p=l.rstrip('\n').split('\t')
            if len(p)>=2: aliases[p[0]]=p[1]; aliases[p[1]]=p[0]
    except Exception: pass
    for corp,(sf,hf) in CORP.items():
        if not os.path.exists(IMG+hf): print('missing head',corp); continue
        S=load(IMG+sf); H=load(IMG+hf); hs=fn_starts(H)
        import bisect
        for r in rows:
            if r[0]!=corp or r[5] not in CLOSED: continue
            try:
                sa=int(r[2],16); size=int(r[3]); ha=hsym_by_name(H,r[1],aliases)
                if ha is None: stat[corp+' UNPAIRED']+=1; continue
            except Exception: stat[corp+' no-addr']+=1; continue
            try: sc=S.read(sa,size)
            except Exception: stat[corp+' stock-unreadable']+=1; continue
            i=bisect.bisect_right(hs,ha); end=hs[i] if i<len(hs) else ha+size*2
            hc=H.read(ha,max(4,min(end-ha,size*3)))
            try: a=sigs(sc,sa); b=sigs(hc,ha)
            except Exception as e: stat[corp+' disasm-error']+=1; continue
            fa=sorted(x[1] for x in a); fb=sorted(x[1] for x in b)
            fsa=sorted((x[1],x[3]) for x in a if x[1]>0); fsb=sorted((x[1],x[3]) for x in b if x[1]>0)
            if len(fsa)!=len(fsb): lvl='FPRCALLS'
            elif fsa!=fsb: lvl='FPRSHAPE'
            else: lvl='SAME'
            stat[corp+' '+lvl]+=1
            res.append((corp,r[1],r[5],len(a),len(b),lvl,'%s|%s'%(fsa,fsb) if lvl!='SAME' else ''))
    with open(os.path.expanduser('~/g5logs/proof_ledger/ca/callsig_all%s.tsv'%('_'+os.path.basename(HEADOVR) if HEADOVR else '')+''),'w') as f:
        for x in res: f.write('\t'.join(map(str,x))+'\n')
    for k,v in sorted(stat.items()): print(k,v)
