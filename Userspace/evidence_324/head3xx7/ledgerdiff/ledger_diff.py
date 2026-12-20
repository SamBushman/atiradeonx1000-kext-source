#!/usr/bin/env python3
"""ledger_diff.py CORPUS : head3xx6 -> head3xx7 changed set per LEDGER row (fork G, Dec 20).
Row extent in the image = from the row's own symbol (or its split position inside the preceding symbol's extent for unsymbolised functions) to the next function start.
Classes: identical (raw bytes equal) / displacement-normalised-identical (same length; every differing word is a branch to the same target symbol+offset, or a PIC-based memory/addi operand whose resolved effective address (flow-sensitive) and symbol+offset are equal, or - for lumped rows - the same holds for the whole lumped extent) / changed.
Lumped = several ledger rows share one extent that could not be split (boundary count != row count): they all inherit the extent's class (conservative)."""
import sys,re,bisect,collections,glob,os
sys.path.insert(0,'/home/sam/g5logs/g181/h7')
import disp_resolve as D, cfg_resolve as C, macho_read as M
corp=sys.argv[1]
CFG={'GLDriver':('gld','ATIRadeonX1000GLDriver'),'GLEngine':('gleng','GLEngine'),'libGLProgrammability':('glprog','libGLProgrammability'),'VA':('va','ATIRadeonX1000VADriver')}
t,dirn=CFG[corp]
B='/home/sam/g5logs/g181/h7/'
nmo=[x for x in D.load_nm(B+f'dp/nm_{t}_old.txt') if x[2] in 'tT'];nmn=[x for x in D.load_nm(B+f'dp/nm_{t}_new.txt') if x[2] in 'tT']
imgo=M.load(B+f'img/old/{t}');imgn=M.load(B+f'img/new/{t}')
def insmap(p):
    d={}
    for l in open(p,errors='replace'):
        m=re.match(r'([0-9a-f]{8})\t(\S+)\t?(.*)',l)
        if m:
            d[int(m.group(1),16)]=(m.group(2),m.group(3).split(';')[0].strip())
            if 'symbol stub for: ' in m.group(3):
                try: STUB[int(m.group(3).split(';')[0].strip().split(',')[-1],0)]=m.group(3).split('stub for: ')[1].strip()
                except Exception: pass
    return d
STUBO={};STUBN={}
STUB=STUBO
Io=insmap(B+f'ifd/ifd_{t}_old.dis');STUB=STUBN;In=insmap(B+f'ifd/ifd_{t}_new.dis')
# ledger rows and corpus order
rows={};order=[]
for l in open('/home/sam/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv'):
    p=l.rstrip('\n').split('\t')
    if p[0]==corp: rows[p[1]]=p
seq=[]
for pf in sorted(glob.glob(B+f'gld/Userspace/{dirn}/ppc/part_*.c' if corp=='GLDriver' else B+f'{t}/Userspace/{dirn}/ppc/part_*.c')):
    for l in open(pf,errors='replace'):
        m=re.match(r'/\* (\S+) @ 0x[0-9a-f]+ \(\d+ bytes\)',l)
        if m: seq.append(m.group(1))
seqset=set(seq)
extra=[n for n in rows if n not in seqset]
so=[x[0] for x in nmo];sn=[x[0] for x in nmn]
no={x[1]:x[0] for x in nmo};nn={x[1]:x[0] for x in nmn}
def nxt(nm,addr):
    i=bisect.bisect_right([x[0] for x in nm],addr); return nm[i][0] if i<len(nm) else addr+0x1000
def is_nop(m): return m=='nop'
def instrs(I,a,e): return [(x,)+I[x] for x in range(a,e,4) if x in I]
def boundaries(I,a,e):
    L=instrs(I,a,e);b=[]
    for k in range(1,len(L)):
        ad,m,o=L[k]
        if is_nop(m): continue
        j=k-1
        while j>=0 and is_nop(L[j][1]): j-=1
        if j<0: continue
        pm=L[j][1]
        if pm in('blr','bctr') or (pm=='b'): 
            if ad%16==0: b.append(ad)
    return b
def prolog(I,ad):
    seq_=[I.get(ad+4*i,('','')) for i in range(3)]
    return any(m=='mfspr' and o.startswith('r0,lr') for m,o in seq_) or any(m in('stwu','stmw') for m,o in seq_)
def split(I,a,e,k):
    b=boundaries(I,a,e)
    if len(b)==k-1: return b
    b2=[x for x in b if prolog(I,x)]
    if len(b2)==k-1: return b2
    return None
# groups
out=[]
anch=[n for n in seq if n in no and n in nn and n in rows]
pos={n:i for i,n in enumerate(seq)}
# unsymbolised rows in corpus order after each anchor
members=collections.OrderedDict()
cur=None
for n in seq:
    if n in no and n in nn: cur=n; members[cur]=[n]
    elif cur is not None: members[cur].append(n)
    else: members.setdefault('_pre',[]).append(n)
cls={}
def cmp_extent(ao,eo,an,en):
    if (eo-ao)!=(en-an): return 'changed','different size %d vs %d'%(eo-ao,en-an)
    a=M.rd(imgo,ao,eo-ao);b=M.rd(imgn,an,en-an)
    Lo=instrs(Io,ao,eo);Ln=instrs(In,an,en)
    if len(Lo)==len(Ln):
        rt=[]
        for (p,m,o),(q,m2,o2) in zip(Lo,Ln):
            if m.startswith('b') and m not in('bctr','bctrl','blr') and m==m2:
                to_=o.split(',')[-1].strip();tn_=o2.split(',')[-1].strip()
                if not re.match(r'0x[0-9a-f]+$',to_): 
                    if to_!=tn_: rt.append(p)
                    continue
                ta=int(to_,0);tb=int(tn_,0)
                if ta in STUBO and tb in STUBN:
                    if STUBO[ta]!=STUBN[tb]: rt.append(p)
                    continue
                ia=bisect.bisect_right(so,ta)-1;ib=bisect.bisect_right(sn,tb)-1
                if (nmo[ia][1],ta-nmo[ia][0])!=(nmn[ib][1],tb-nmn[ib][0]): rt.append(p)
        if rt: return 'changed','%d branch(es) retargeted though word may be equal (first at %#x)'%(len(rt),rt[0])
    if len(Lo)==len(Ln) and any(m=='bcl' for _,m,_ in Lo):
        try:
            D.NAMES.clear();D.NAMES.update({x[1]:x[0] for x in nmo});D.NAMES['__mh_bundle_header']=0;S1=C.solve(Lo)
            D.NAMES.clear();D.NAMES.update({x[1]:x[0] for x in nmn});D.NAMES['__mh_bundle_header']=0;S2=C.solve(Ln)
        except Exception as ex: return 'changed','cfg-fail %s'%ex
        mm=[]
        for (p,m,o),(q,m2,o2) in zip(Lo,Ln):
            if m!=m2: continue
            def eaw(S,N,addr,o):
                D.NAMES.clear();D.NAMES.update(N);D.NAMES['__mh_bundle_header']=0
                st=S.get(addr);oo=[x.strip() for x in o.split(',')]
                try:
                    if m=='addi': rg,dt=oo[1],oo[2]
                    elif m in('lwz','lbz','lhz','lha','stw','stb','sth','lfs','lfd','stfs','stfd','lwzu','stwu'):
                        k=re.match(r'(.+)\((r\d+)\)$',oo[1]);dt,rg=k.group(1),k.group(2)
                    else: return None
                    if st is None or rg not in st[0] or rg=='r1': return None
                    return (st[0][rg]+D.sx(D.num(dt)))&0xffffffff
                except Exception: return None
            e1=eaw(S1,{x[1]:x[0] for x in nmo},p,o);e2=eaw(S2,{x[1]:x[0] for x in nmn},q,o2)
            if e1 is None or e2 is None: continue
            if e1==e2: continue
            x_=D.symoff(nmo,so,e1);y_=D.symoff(nmn,sn,e2)
            if x_==y_ and TO[0]<=e1<=TO[1] and TN[0]<=e2<=TN[1]: continue
            mm.append(p)
        if mm: return 'changed','%d PIC-resolved EA(s) differ (first at %#x)'%(len(mm),mm[0])
    if a==b: return 'identical',''
    # normalise
    Lo=instrs(Io,ao,eo);Ln=instrs(In,an,en)
    if len(Lo)!=len(Ln): return 'changed','instr count'
    insto=[(x,m,o) for x,m,o in Lo];instn=[(x,m,o) for x,m,o in Ln]
    SA=SB=None
    nd=0;bad=[]
    for (p,m,o),(q,m2,o2) in zip(insto,instn):
        wa=M.rd(imgo,p,4);wb=M.rd(imgn,q,4)
        if wa==wb: continue
        nd+=1
        if m!=m2: bad.append(('mnem',p)); continue
        if m.startswith('b') and m not in('bctr','bctrl','blr'):
            to_=o.split(',')[-1].strip();tn_=o2.split(',')[-1].strip()
            if not re.match(r'0x[0-9a-f]+$',to_) and to_==tn_: continue
            try:
                ta=int(o.split(',')[-1],0);tb=int(o2.split(',')[-1],0)
                if ta in STUBO and tb in STUBN and STUBO[ta]==STUBN[tb]: continue
                ia=bisect.bisect_right(so,ta)-1;ib=bisect.bisect_right(sn,tb)-1
                if (nmo[ia][1],ta-nmo[ia][0])==(nmn[ib][1],tb-nmn[ib][0]): continue
                bad.append(('branch-target',p))
            except Exception: bad.append(('branch-sym',p))
            continue
        bad.append(('mem-or-imm',p))
    if not bad: return 'displacement-normalised-identical','%d branch words'%nd
    # PIC/mem words: resolve with CFG over this extent
    try:
        D.NAMES.clear();D.NAMES.update({x[1]:x[0] for x in nmo});D.NAMES['__mh_bundle_header']=0;SA=C.solve(insto)
        D.NAMES.clear();D.NAMES.update({x[1]:x[0] for x in nmn});D.NAMES['__mh_bundle_header']=0;SB=C.solve(instn)
    except Exception as ex:
        return 'changed','cfg-fail %s'%ex
    left=[]
    mi={p:(m,o) for p,m,o in insto};ni={q:(m,o) for q,m,o in instn}
    pa=[x[0] for x in insto];pb=[x[0] for x in instn]
    for kind,p in bad:
        if kind!='mem-or-imm': left.append((kind,p)); continue
        idx=pa.index(p);q=pb[idx]
        m,o=mi[p];m2,o2=ni[q]
        ok=False
        try:
            oo=[x.strip() for x in o.split(',')];oo2=[x.strip() for x in o2.split(',')]
            if m in('lwz','lbz','lhz','lha','stw','stb','sth','lfs','lfd','stfs','stfd','lwzu','stwu') or m=='addi':
                def ea(S,N,addr,oo):
                    D.NAMES.clear();D.NAMES.update(N);D.NAMES['__mh_bundle_header']=0
                    st=S.get(addr)
                    if m=='addi': rg=oo[1];dt=oo[2]
                    else:
                        mm=re.match(r'(.+)\((r\d+)\)$',oo[1]);dt,rg=mm.group(1),mm.group(2)
                    if st is None or rg not in st[0]: return None
                    return (st[0][rg]+D.sx(D.num(dt)))&0xffffffff
                e1=ea(SA,{x[1]:x[0] for x in nmo},p,oo);e2=ea(SB,{x[1]:x[0] for x in nmn},q,oo2)
                if e1 is not None and e2 is not None:
                    x=D.symoff(nmo,so,e1);y=D.symoff(nmn,sn,e2)
                    ok=(x==y and (e1==e2 or (TO[0]<=e1<=TO[1] and TN[0]<=e2<=TN[1])))
        except Exception: ok=False
        if not ok: left.append((kind,p))
    if not left: return 'displacement-normalised-identical','%d words, EA-resolved'%nd
    return 'changed','%d differing words, %d unnormalised (first at %#x)'%(nd,len(left),left[0][1])
TO=(min(Io),max(Io)+3);TN=(min(In),max(In)+3)
res=[]
for anchor,mem in members.items():
    if anchor=='_pre':
        for n in mem:
            if n in rows: res.append((n,'unplaced','','','','before first anchor'))
        continue
    ao,an=no[anchor],nn[anchor]
    eo=nxt(nmo,ao);en=nxt(nmn,an)
    k=len(mem)
    if k==1:
        c,why=cmp_extent(ao,eo,an,en)
        if anchor in rows: res.append((anchor,c,hex(ao),hex(an),eo-ao,why))
        continue
    bo=split(Io,ao,eo,k);bn=split(In,an,en,k)
    if bo is None or bn is None or len(bo)!=len(bn):
        c,why=cmp_extent(ao,eo,an,en)
        for n in mem:
            if n in rows: res.append((n,c,hex(ao),hex(an),eo-ao,'LUMPED(%d functions): '%k+why))
        continue
    so_=[ao]+bo+[eo];sn_=[an]+bn+[en]
    for i,n in enumerate(mem):
        c,why=cmp_extent(so_[i],so_[i+1],sn_[i],sn_[i+1])
        if n in rows: res.append((n,c,hex(so_[i]),hex(sn_[i]),so_[i+1]-so_[i],why+' [split]'))
ALIAS={'saveFP_from_f19':'saveFP','saveFP_from_f24':'saveFP','saveFP_from_f27':'saveFP'}
for n in extra:
    base=ALIAS.get(n,n)
    if base in no and base in nn:
        c,why=cmp_extent(no[base],nxt(nmo,no[base]),nn[base],nxt(nmn,nn[base]))
        res.append((n,c,hex(no[base]),hex(nn[base]),nxt(nmo,no[base])-no[base],'nm extent of %s (row not in corpus sequence/alias entry): '%base+why))
    else: res.append((n,'unplaced','','','','ledger row not in corpus sequence (alias/frag)'))
for n in rows:
    if n not in {r[0] for r in res}: res.append((n,'unplaced','','','','not found'))
with open(B+f'ledgerdiff/ledgerdiff_{t}.tsv','w') as f:
    f.write('row\tclass\th6_addr\th7_addr\textent_bytes\tnote\n')
    for r in res: f.write('\t'.join(str(x) for x in r)+'\n')
cnt=collections.Counter(r[1] for r in res)
print(corp,len(rows),'rows;',dict(cnt))
