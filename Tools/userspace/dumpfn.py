import sys,os,bisect
sys.path.insert(0,os.path.expanduser('~/wt_perf_p2/Tools/userspace'))
import machoutil
from capstone import *
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
IMG=os.path.expanduser('~/g5logs/proof_ledger/ca/img/')
CORP={'GLEngine':('stock_gleng_GLEngine','head_gleng'),'GLDriver':('stock_gld_ATIRadeonX1000GLDriver','head_gld'),'libGLProgrammability':('stock_libGLProgrammability.dylib','head_glprog'),'GA':('stock_ga_ATIRadeonX1000GA','head_ga'),'VA':('stock_va_ATIRadeonX1000VADriver','head_va')}
corp,name=sys.argv[1],sys.argv[2]
rows=[l.rstrip('\n').split('\t') for l in open(os.path.expanduser('~/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv'))]
r=[x for x in rows if x[0]==corp and x[1]==name][0]
sa=int(r[2],16); size=int(r[3])
idx={}
for s_ in machoutil.load(IMG+CORP[corp][1]).syms:
    if s_['sect']>0 and (s_['type']&0xe)==0xe: idx.setdefault(s_['name'],s_['value'])
ha=[idx[n] for n in (name,'_'+name) if n in idx][0]
sf,hf=CORP[corp]; S=machoutil.load(IMG+sf); H=machoutil.load(IMG+hf)
hs=sorted(set(s['value'] for s in H.syms if s['sect']>0 and (s['type']&0xe)==0xe)); i=bisect.bisect_right(hs,ha); hend=hs[i] if i<len(hs) else ha+size*2
hsym={}
for s in H.syms:
    if s['sect']>0: hsym.setdefault(s['value'],s['name'])
def stubs(M):
    d={}
    for sec in M.secs:
        if (sec['flags']&0xff)==8 and sec['r2']:
            for i in range(sec['size']//sec['r2']):
                k=sec['r1']+i
                if k<len(M.indirect) and M.indirect[k]<len(M.syms): d[sec['addr']+i*sec['r2']]=M.syms[M.indirect[k]]['name']
    return d
SS=stubs(S); HS=stubs(H)
def dump(M,a,n,tag,sym=None):
    out=[]
    for x in md.disasm(M.read(a,n),a):
        t=''
        if x.mnemonic in('bl','b') :
            try:
                tg=int(x.op_str,0); t=' ; '+((sym.get(tg) or HS.get(tg) or hex(tg)) if sym else (SS.get(tg) or hex(tg)))
            except: pass
        out.append('%08x  %-8s %s%s'%(x.address,x.mnemonic,x.op_str,t))
    return out
A=dump(S,sa,size,'S'); B=dump(H,ha,min(hend-ha,size*3),'H',hsym)
print('==',corp,name,'stock',hex(sa),size,'head',hex(ha),hex(hend-ha))
import itertools
w=60
for a,b in itertools.zip_longest(A,B,fillvalue=''):
    print('%-*s | %s'%(w,a[:w],b))
