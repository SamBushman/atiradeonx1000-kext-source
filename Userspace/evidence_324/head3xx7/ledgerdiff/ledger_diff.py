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
import subprocess
def demkey(nm):
    names=[x[1] for x in nm]
    dm=subprocess.run(['c++filt'],input='\n'.join(n[1:] for n in names),capture_output=True,text=True).stdout.split('\n')
    key=collections.defaultdict(list)
    for x,d in zip(nm,dm):
        key[re.sub(r'\(.*$','',d).replace('::','__').replace('~','dtor_')].append(x)
    return key
ko=demkey(nmo);kn=demkey(nmn);ALN={}
for r in rows:
    if r in no and r in nn: continue
    if len(ko.get(r,[]))==1 and len(kn.get(r,[]))==1:
        no[r]=ko[r][0][0];nn[r]=kn[r][0][0];ALN[r]=ko[r][0][1]
def nxt(nm,addr):
    i=bisect.bisect_right([x[0] for x in nm],addr); return nm[i][0] if i<len(nm) else addr+0x1000
def is_nop(m): return m=='nop'
def instrs(I,a,e): return [(x,)+I[x] for x in range(a,e,4) if x in I]
def boundaries(I,a,e):
    L=instrs(I,a,e);b=[]
    tg=set()
    for ad,m,o in L:
        if m.startswith('b') and m not in('bctr','bctrl','blr','bl','bctrl'):
            try: tg.add(int(o.split(',')[-1],0))
            except Exception: pass
    for k in range(1,len(L)):
        ad,m,o=L[k]
        if is_nop(m): continue
        j=k-1
        while j>=0 and is_nop(L[j][1]): j-=1
        if j<0: continue
        pm=L[j][1]
        if pm in('blr','bctr') or (pm=='b'): 
            if ad%16==0 and ad not in tg: b.append(ad)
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
    if (eo-ao)!=(en-an):
        m=min(eo-ao,en-an)
        if ao is not None:
            tail_o=[Io.get(x,('',''))[0] for x in range(ao+m,eo,4)];tail_n=[In.get(x,('',''))[0] for x in range(an+m,en,4)]
            tail_nop=all(x=='nop' for x in tail_o+tail_n)
            c0,w0=cmp_extent(ao,ao+m,an,an+m)
            if tail_nop and c0 in('identical','displacement-normalised-identical'):
                return 'changed','different size %d vs %d: PADDING-ONLY (common %d-byte prefix %s, tail is nops)'%(eo-ao,en-an,m,c0)
            return 'changed','different size %d vs %d: REAL (common prefix %s%s)'%(eo-ao,en-an,c0,'' if tail_nop else ', tail not all nops')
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
            it1=TO[0]<=e1<=TO[1];it2=TN[0]<=e2<=TN[1]
            if not it1 and not it2 and e1==e2: continue
            if it1 and it2 and D.symoff(nmo,so,e1)==D.symoff(nmn,sn,e2): continue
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
                    it1=TO[0]<=e1<=TO[1];it2=TN[0]<=e2<=TN[1];ok=(x==y) if (it1 and it2) else (e1==e2 and not it1 and not it2)
        except Exception: ok=False
        if not ok: left.append((kind,p))
    if not left: return 'displacement-normalised-identical','%d words, EA-resolved'%nd
    return 'changed','%d differing words, %d unnormalised (first at %#x)'%(nd,len(left),left[0][1])
TO=(min(Io),max(Io)+3);TN=(min(In),max(In)+3)
ALNSET0=set(n for n in rows if n in no and n in nn)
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
    mem=[n for n in mem if n in rows]
    szs=[int(rows[n][3]) for n in mem]
    def cum_split(I,a,e):
        for al in (4,16):
            offs=[0];ok=True
            for z in szs[:-1]:
                offs.append(((offs[-1]+z)+al-1)//al*al)
            last=offs[-1]+szs[-1]
            if not (e-a-15<=((last+al-1)//al*al)<=e-a+0 or abs((e-a)-last)<=15): continue
            bs=[a+o for o in offs[1:]]
            # every internal boundary must follow blr/b/bctr (last non-nop) 
            good=True
            for b in bs:
                p=b-4
                while p>=a and I.get(p,('',''))[0]=='nop': p-=4
                if p<a or I.get(p,('',''))[0] not in('blr','b','bctr'): good=False;break
            if good: return bs
        return None
    bo=cum_split(Io,ao,eo)
    bn=cum_split(In,an,en)
    how='sizes'
    if bo is None or bn is None:
        bo=split(Io,ao,eo,k);bn=split(In,an,en,k);how='boundary-count (k-1 function-start candidates in both images; membership by corpus order)'
    if bn is None and bo is not None and (en-an)==(eo-ao): bn=[an+(x-ao) for x in bo]
    if bo is None or bn is None:
        bo2=split(Io,ao,eo,k);bn2=split(In,an,en,k)
        if bo is None and bo2 is not None and bn is None and bn2 is not None and len(bo2)==len(bn2): bo,bn=bo2,bn2;how='boundaries'
    if bo is None or bn is None or len(bo)!=len(bn):
        c,why=cmp_extent(ao,eo,an,en)
        reason=('h6 ' if bo is None else '')+('h7 ' if bn is None else '')
        for n in mem:
            if n in rows: res.append((n,'ambiguous',hex(ao),hex(an),eo-ao,'extent class would be %s; row membership/split not established (%d rows in extent of %s, sum ledger sizes %d vs extent %d/%d; no consistent split in: %s)'%(c,k,anchor,sum(szs),eo-ao,en-an,reason.strip())))
        continue
    so_=[ao]+bo+[eo];sn_=[an]+bn+[en]
    for i,n in enumerate(mem):
        c,why=cmp_extent(so_[i],so_[i+1],sn_[i],sn_[i+1])
        if n in rows: res.append((n,c,hex(so_[i]),hex(sn_[i]),so_[i+1]-so_[i],why+' [split by %s]'%how))
# ---- second pass: ambiguous rows located by instruction-signature match of the stock disassembly (stock addr+size from the ledger)
STOCKDIS={'gld':'stock_gld.dis','glprog':'stock_glprog.dis','va':'stock_va.dis','gleng':None}[t]
def norm(m,o):
    o=re.sub(r'0x[0-9a-f]+','#',o); o=re.sub(r'(?<![a-z0-9_])[-]?\d+(?![a-z0-9_])','#',o)
    o=re.sub(r'[A-Za-z_][A-Za-z_0-9.]*(?![A-Za-z_0-9(])',lambda mo: mo.group(0) if re.match(r'^(r\d+|f\d+|cr\d|v\d+|lr|ctr|xer|cr)$',mo.group(0)) else '#',o)
    return m+' '+o
def sigs(I):
    keys=sorted(I);return keys,[norm(*I[k]) for k in keys]
if STOCKDIS:
    SD=insmap('/home/sam/g5logs/final_eval/fnfuzz/'+STOCKDIS)
    ko_,so_sig=sigs(Io);kn_,sn_sig=sigs(In)
    def finder(keys,sg):
        idx=collections.defaultdict(list)
        for ix,v in enumerate(sg): idx[v].append(ix)
        def find(pat,n):
            out=[]
            for ix in idx.get(pat[0],[]):
                if sg[ix:ix+n]==pat and all(keys[ix+q]==keys[ix]+4*q for q in range(n)): out.append(keys[ix])
            return out
        return find
    findo=finder(ko_,so_sig);findn=finder(kn_,sn_sig)
    for i,r in enumerate(res):
        if r[1]!='ambiguous': continue
        n=r[0];S=stock_key(n) if False else None
        try: S=int(rows[n][2],16);z=int(rows[n][3])
        except Exception: continue
        ins=[SD.get(S+4*q) for q in range(z//4)]
        if any(x is None for x in ins):
            res[i]=r[:5]+(r[5].split(';')[0]+'; stock disassembly lacks the row',);continue
        pat=[norm(*x) for x in ins]
        co=findo(pat,len(pat));cn=findn(pat,len(pat))
        # same-size-only match: rows whose size changed are found only if some window matches; otherwise try prefix 8 instrs to locate and report
        if len(co)==1 and len(cn)==1:
            c,why=cmp_extent(co[0],co[0]+z,cn[0],cn[0]+z)
            res[i]=(n,c,hex(co[0]),hex(cn[0]),z,why+' [located by stock-signature match, unique in h6 and h7]')
        elif len(co)==1 and len(cn)==0:
            res[i]=(n,'changed',hex(co[0]),'',z,'stock signature found uniquely in h6 but not in h7 (function code differs or moved/resized)')
        elif len(co)==0:
            res[i]=r[:5]+(r[5].split(';')[0]+'; stock signature (%d instr) not found in h6 (h7 matches %d)'%(len(pat),len(cn)),)
        else:
            # several equal copies: pair them in address order if same count
            if len(co)==len(cn): 
                res[i]=r[:5]+(r[5].split(';')[0]+'; stock signature occurs %d times in both images (identical copies: %s); pairing by order not decidable per row'%(len(co),','.join(hex(x) for x in co[:4])),)
            else: res[i]=r[:5]+(r[5].split(';')[0]+'; stock signature occurs %d times in h6, %d in h7'%(len(co),len(cn)),)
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
