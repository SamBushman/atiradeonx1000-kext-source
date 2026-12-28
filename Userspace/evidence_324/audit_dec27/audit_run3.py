#!/usr/bin/env python3
import sys,re,struct,bisect,collections
sys.path.insert(0,'/home/sam/g5logs/proof_ledger/wt/Tools/userspace'); sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import proof_cov, sigdecl, emurun as e
from capstone import *
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
WT='/home/sam/g5logs/proof_ledger/wt/'
corpus,run=sys.argv[1],sys.argv[2]
RAW=sys.argv[3] if len(sys.argv)>3 else None
IM={'GLEngine':('j137/GLEngine_stockcopy','gleng_h7'),'GLDriver':('gld/stock_gld','gld/h7_gld'),'GA':('stk/ga_ATIRadeonX1000GA','stk/ga_ATIRadeonX1000GA'),'VA':('stk/va_ATIRadeonX1000VADriver','stk/va_ATIRadeonX1000VADriver')}[corpus]
S=e.Img(IM[0],0); H=e.Img(IM[1],0)
hd={}
for n,t,a in H.syms: hd.setdefault(n,a)
sd={}
for n,t,a in S.syms: sd.setdefault(n,a)
PL=[l.rstrip('\n').split('\t') for l in open(WT+'Userspace/PROOF_LEDGER.tsv') if l.startswith(corpus+'\t')]
A=sorted(set(int(p[2],16) for p in PL if p[2].startswith('0x')))
D=sigdecl.decl_sigs(WT,corpus) if corpus in ('GLEngine','GLDriver') else {}
d=(RAW+'/') if RAW else WT+'Userspace/proof_inputs/runs/%s/'%run
st=collections.defaultdict(lambda:collections.defaultdict(lambda:[0,0,0,0]))
sfx='.out.full' if RAW else '.out.txt'
for f in ('head','same','rot'):
    for l in open(d+f+sfx):
        m=re.match(r'(AT|DT) (\S+)\s+trial \d+ mode \d+: stock st=(\d+).*rebuilt st=(\d+)',l)
        if m:
            x=st[m[2]][f]; x[0]+=1; x[1]+=(m[1]=='DT'); x[2]+=(m[3]=='0'); x[3]+=(m[3]=='0' and m[4]=='0')
cov={}
if RAW:
    hit=collections.defaultdict(set)
    for l in open(d+'covout.txt'):
        t=l.split(); hit[t[0]].add(int(t[3],16))
    for l in open(d+'ledger.tsv'):
        p=l.rstrip('\n').split('\t')
        if l.startswith('#') or len(p)<7: continue
        sa=int(p[2],16); i=bisect.bisect_right(A,sa); gap=(A[i]-sa) if i<len(A) else int(p[4]); sz=max(int(p[4]),gap)
        L=proof_cov.cfg(list(struct.unpack('>%dI'%(sz//4),bytes(S.mem[sa:sa+sz]))),sa); L=L[0] if isinstance(L,tuple) else L
        cov[p[1]]=['',p[1],str(len(L)),str(len(set(L)&hit[p[0]]))]
else:
    cov={l.split('\t')[1]:l.split('\t') for l in open(d+run+'_coverage.tsv') if not l.startswith('#')}
print('image',open(d+'image_md5.txt').read().strip()[:8])
for l in open(d+('ledger.tsv' if RAW else run+'_ledger.tsv')):
    p=l.rstrip('\n').split('\t')
    if l.startswith('#') or len(p)<7: continue
    n=p[1]; sa=int(p[2],16); ha=int(p[3],16); s=int(p[4]); why=[]
    pla=[int(q[2],16) for q in PL if q[1]==n and q[2].startswith('0x')]
    if sa not in pla: why.append('stockaddr')
    if corpus in ('GLEngine','GLDriver') and hd.get(n)!=ha: why.append('headaddr')
    i=bisect.bisect_right(A,sa); gap=(A[i]-sa) if i<len(A) else s; sz=max(s,gap)
    L=proof_cov.cfg(list(struct.unpack('>%dI'%(sz//4),bytes(S.mem[sa:sa+sz]))),sa); L=L[0] if isinstance(L,tuple) else L
    c=cov.get(n)
    if not c or int(c[2])!=len(L) or c[3]!=c[2]: why.append('blocks %s vs true %d'%(c[2:4] if c else None,len(L)))
    x=st[n]
    if x['head'][1]: why.append('headDT')
    if x['same'][1]: why.append('sameDT')
    if x['head'][2]<20: why.append('stock0=%d'%x['head'][2])
    if x['rot'][1]<20: why.append('rotDT=%d'%x['rot'][1])
    if x['rot'][3]<20: why.append('rotboth=%d'%x['rot'][3])
    if D.get(n) and sigdecl.sig_mismatch(D[n],p[5]): why.append('sigdecl %s vs %s'%(D[n],p[5]))
    # exits
    ex=[];blr=0
    for ins in md.disasm(bytes(S.mem[sa:sa+sz]),sa):
        if ins.mnemonic=='blr': blr+=1
        elif ins.mnemonic=='bctr': ex.append('bctr')
        elif ins.mnemonic in('b','ba') and not(sa<=int(ins.op_str,16)<sa+sz): ex.append('tail')
    if p[6]=='v' and ex: why.append('ret v with tail/bctr exit')
    print('%-48s ret %s pc %s hd %d sd %d rot %d/%d/%d blocks %s/%s %s'%(n,p[6],p[5],x['head'][1],x['same'][1],x['rot'][1],x['rot'][3],x['head'][2],c[3] if c else '-',len(L),'PASS' if not why else 'FAIL '+';'.join(why)))
