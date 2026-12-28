#!/usr/bin/env python3
import sys,struct,collections,bisect
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
from capstone.ppc import *
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN); md.detail=True
IM={'GLEngine':'j137/GLEngine_stockcopy','GLDriver':'gld/stock_gld','libGL':'lgl/stock_libGL','GA':'stk/ga_ATIRadeonX1000GA','VA':'stk/va_ATIRadeonX1000VADriver','libGLProgrammability':'stk/libGLProgrammability.dylib'}
rows=[l.rstrip('\n').split('\t') for l in open('vexit_full_cat.tsv') if not l.startswith('#')]
A=[r for r in rows if r[6].startswith('A')]
by=collections.defaultdict(list)
for r in A: by[r[0]].append(r)
out=[]
for c,rs in by.items():
    I=e.Img(IM[c],0); t=I.text[0] if isinstance(I.text,list) else I.text; lo,hi=t
    # robust: decode word by word (capstone stops at the first invalid word); direct b/bl by bit pattern
    words=struct.unpack('>%dI'%((hi-lo)//4),bytes(I.mem[lo:hi]))
    tg=collections.defaultdict(list)
    for k,w in enumerate(words):
        if (w>>26)==18 and not (w&2):
            d=w&0x3fffffc; d=d-0x4000000 if d&0x2000000 else d
            tg[(lo+4*k+d)&0xffffffff].append((k,'bl' if w&1 else 'b'))
    def win(k,n=40):
        out=[]
        for j in range(k+1,min(k+1+n,len(words))):
            got=list(md.disasm(struct.pack('>I',words[j]),lo+4*j))
            out.append(got[0] if got else None)
        return out
    W=collections.defaultdict(int)
    for s in I.sects:
        nm,sa,sz=s[0],s[1],s[2]
        sa=int(sa) if not isinstance(sa,str) else int(sa,16); sz=int(sz) if not isinstance(sz,str) else int(sz,16)
        if nm in('__text','__picsymbolstub1','__symbol_stub1'): continue
        try: b=bytes(I.mem[sa:sa+sz])
        except Exception: continue
        for k in range(0,len(b)-3,4): W[struct.unpack('>I',b[k:k+4])[0]]+=1
    # in-text word refs (jump/pointer tables in text are rare) skipped
    for r in rs:
        a=int(r[2],16); kinds=collections.Counter()
        for k,m in tg.get(a,[]):
            if m=='b': kinds['tail-in(%s)'%'caller returns it']+=1; continue
            res='falls-off'
            for j in win(k):
                if j is None: continue
                rd=wr=False
                try: rr,ww=j.regs_access(); rd=PPC_REG_R3 in rr; wr=PPC_REG_R3 in ww
                except Exception: pass
                if rd and j.mnemonic!='blr': res='READ'; break
                if j.mnemonic=='blr': res='returned'; break
                if wr or j.mnemonic in('bl','bctrl'): res='overwritten'; break
            kinds[res]+=1
        refs=W.get(a,0)
        if kinds.get('READ'): cl='READ-NEEDS-RERUN'
        elif kinds.get('returned') or any(k.startswith('tail-in') for k in kinds): cl='CHAINED-UNRESOLVED(rerun i)'
        elif not kinds and refs==0: cl='NO-REFS-UNKNOWN(rerun i)'
        elif not kinds: cl='SLOT-ONLY(inclusive candidate)'
        else: cl='NO-READ(inclusive candidate)'
        out.append((c,r[1],r[2],cl,dict(kinds),refs,r[5][:60]))
for o in out: print('\t'.join(map(str,o)))
