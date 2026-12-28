#!/usr/bin/env python3
"""Consumer scan. usage: vexit_scan.py rows.json > table.tsv   (rows = [[corpus,name,...],...])
NO exception swallowing: any exception propagates; image-read problems are counted and abort the run (>0)."""
import sys,json,struct,collections
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e, r3flow
IM={'GLEngine':'j137/GLEngine_stockcopy','GLDriver':'gld/stock_gld','libGL':'lgl/stock_libGL','GA':'stk/ga_ATIRadeonX1000GA','VA':'stk/va_ATIRadeonX1000VADriver','libGLProgrammability':'stk/libGLProgrammability.dylib'}
CODE_SECT=('__text','__textcoal_nt')
SKIP_SECT=('__text','__textcoal_nt','__picsymbolstub1','__picsymbol_stub','__symbol_stub1','__bss','__common')
PLA={}
for l in open('/home/sam/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv'):
    p=l.rstrip('\n').split('\t')
    if len(p)>10 and p[2].startswith('0x'): PLA[(p[0],p[1])]=p
rows=json.load(open(sys.argv[1])); by=collections.defaultdict(list); missing=[]
for r in rows:
    p=PLA.get((r[0],r[1]))
    if p is None: missing.append(r[:2]); continue
    by[r[0]].append((r[1],p[2]))
errors=len(missing)
for m in missing: print('ERROR no ledger row',m,file=sys.stderr)
out=[]
for c,rs in by.items():
    I=e.Img(IM[c],0)
    secs=[]
    for s_ in I.sects:
        if s_[0] in CODE_SECT:
            lo=int(s_[1],16) if isinstance(s_[1],str) else s_[1]; sz=int(s_[2],16) if isinstance(s_[2],str) else s_[2]
            if sz==0: continue
            ws=struct.unpack('>%dI'%(sz//4),bytes(I.mem[lo:lo+(sz//4)*4]))
            secs.append((lo,sz,ws,r3flow.build_tg(ws,lo)))
    assert any(x[0]>=0 for x in secs) and len(secs)>=1
    W=collections.Counter()
    for s in I.sects:
        nm=s[0]; sa=int(s[1],16) if isinstance(s[1],str) else s[1]; ssz=int(s[2],16) if isinstance(s[2],str) else s[2]
        if nm in SKIP_SECT or ssz==0: continue
        b=bytes(I.mem[sa:sa+ssz])
        if len(b)!=ssz: errors+=1; print('ERROR short read',c,nm,hex(sa),ssz,len(b),file=sys.stderr); continue
        for k in range(0,ssz-3,4): W[struct.unpack('>I',b[k:k+4])[0]]+=1
    for name,a in rs:
        ai=int(a,16)
        assert any(x[0]<=ai<x[0]+x[1] for x in secs),(c,name,a)
        kinds=collections.Counter(); refs=W.get(ai,0)
        for lo,sz,ws,tg in secs: kinds.update(r3flow.kinds_for(ws,lo,tg,ai))
        out.append((c,name,a,r3flow.klass(kinds,refs),dict(kinds),refs))
print('ERRORS',errors,file=sys.stderr)
if errors: sys.exit(2)
for o in out: print('\t'.join(map(str,o)))
