#!/usr/bin/env python3
"""G Dec 28 independent CFG-complete consumer audit of the return register r3 for a function entry (written without reading H's scripts).
usage: g_cfg_r3.py IMAGE ENTRY_HEX [ENTRY2 ...]
1. call sites: every relative `bl`/`b` (any text word) whose target == ENTRY, every data/text word equal to ENTRY (fn pointers), every lis/addi|ori|oris pair forming ENTRY.
2. per bl site: path-exploring CFG walk from the instruction after the bl; first r3 event on each path: READ (violation), KILL (written before read: ok), RET (blr reached with r3 live: forwarded to the enclosing function's caller: UNRESOLVED), TAIL (bctr/b out of known range), CALL (bl/bctrl with r3 live: arg risk; for a direct bl the callee is checked for read-before-write of r3 up to depth 3).
Uses capstone register access (no mnemonic parsing). Never swallows decode errors."""
import sys,struct
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
from capstone.ppc import *
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN); md.detail=True
I=e.Img(sys.argv[1] if sys.argv[1].startswith('/') else '/home/sam/g5logs/g181/emu/'+sys.argv[1],0)
t=I.text[0] if isinstance(I.text,list) else I.text; LO,HI=t
def dec(a):
    r=list(md.disasm(bytes(I.mem[a:a+4]),a))
    if len(r)!=1: raise SystemExit('undecodable %x'%a)
    return r[0]
def rw(i,reg=PPC_REG_R3):
    """(reads reg, writes reg) from operands (capstone has no regs_access for PPC)"""
    m=i.mnemonic.rstrip('.'); ops=i.operands
    regs=[o.reg for o in ops if o.type==PPC_OP_REG]; mem=[o for o in ops if o.type==PPC_OP_MEM]
    R=False; W=False
    for o in mem:
        if o.mem.base==reg: R=True
    first=ops[0] if ops else None
    fr=first.reg if first is not None and first.type==PPC_OP_REG else None
    isst=m.startswith('st') and m not in('subf',)
    upd=m.endswith('u') or m.endswith('ux')
    if m=='stmw':
        lo=int(i.op_str.split(',')[0].strip()[1:]); 
        if 3>=lo: R=True
        return R,W
    if m=='lmw':
        lo=int(i.op_str.split(',')[0].strip()[1:])
        if 3>=lo: W=True
        return R,W
    if m in('bl','bla','blr','bctr','bctrl','blrl','b','ba') or (m.startswith('b') and m not in('bdnz',)):
        return False,False
    if isst or m.startswith(('cmp','mt','tw','dcb','icb','cr','mcrf','sync','isync','fcmp')):
        for r in regs:
            if r==reg: R=True
        if upd and any(o.mem.base==reg for o in mem): W=True
        return R,W
    # ordinary: first reg is destination, rest sources
    for k,r in enumerate(regs):
        if r!=reg: continue
        if k==0: W=True
        else: R=True
    if m in('rlwimi','rldimi','rldiminm') and fr==reg: R=True
    if (m.startswith('l') and upd) and any(o.mem.base==reg for o in mem): W=True
    if m.startswith(('add','sub')) and m.endswith('c') and False: pass
    return R,W
def btarget(i):
    # relative/absolute target of b/bl via operand
    for o in i.operands:
        if o.type==PPC_OP_IMM: return o.imm&0xffffffff
    return None
import os
JT={}
for _x in os.environ.get('JT','').split(','):
    if _x:
        _a,_r=_x.split('='); _b,_n=_r.split(':'); JT[int(_a,16)]=(int(_b,16),int(_n))
words=struct.unpack('>%dI'%((HI-LO)//4),bytes(I.mem[LO:HI]))
def sites(entry):
    out={'bl':[],'b':[],'ptr':[],'lispair':[]}
    for k,w in enumerate(words):
        pc=LO+4*k
        if (w>>26)==18 and (w&2)==0:
            off=w&0x03fffffc
            if off&0x02000000: off-=0x04000000
            if (pc+off)&0xffffffff==entry: out['bl' if w&1 else 'b'].append(pc)
        if w==entry: out['ptr'].append(pc)
    # lis rX,hi ; addi/ori rX,rX,lo (within 8 instrs)
    hi=entry>>16; lo=entry&0xffff
    for k,w in enumerate(words):
        if (w>>26)==15 and (w&0xffff)==(hi+(1 if lo&0x8000 else 0))&0xffff and ((w>>16)&0x1f)==0:
            rs=(w>>21)&0x1f
            for q in range(1,9):
                if k+q>=len(words): break
                x=words[k+q]
                if (x>>26) in(14,24) and ((x>>16)&0x1f)==rs and (x&0xffff)==lo: out['lispair'].append(LO+4*k)
    return out
def callee_reads_r3(entry,depth=0,seen=None):
    """does code starting at entry read r3 before writing it on some path? returns list of reasons"""
    return walk(entry,depth+1,seen or set(),callee=True)
def walk(start,depth,seen_fn,callee=False):
    res=set(); work=[start]; seen=set()
    while work:
        a=work.pop()
        while True:
            if a in seen or not (LO<=a<HI): 
                if not (LO<=a<HI): res.add('LEAVE-IMAGE@%x'%a)
                break
            seen.add(a); i=dec(a); m=i.mnemonic
            rd,wr=rw(i)
            link=m in('bl','bla','bctrl','blrl')
            if rd and not link and m not in('blr','bctr','bctrl'):
                res.add('READ@%x %s %s'%(a,m,i.op_str)); break
            if m in('bl','bla'):
                tg=btarget(i)
                # r3 live at call: callee may read it as an argument
                if depth>=3: res.add('CALL-DEPTH-LIMIT@%x->%x'%(a,tg)); break
                sub=callee_reads_r3(tg,depth,None)
                if any(s.startswith(('READ','CALL','LEAVE','TAIL','UNRES')) for s in sub): res.add('CALL@%x->%x callee: %s'%(a,tg,sorted(sub)[:2]))
                else: res.add('KILL-by-callee-ret@%x'%a)   # callee kills r3 (return value) before reading
                break
            if m in('bctrl','blrl'): res.add('CALL-INDIRECT@%x'%a); break
            if m=='blr' or m in('bltlr','bgelr','bnelr','beqlr','bgtlr','blelr'):
                res.add('RET@%x'%a)
                if m=='blr': break
                a+=4; continue
            if m=='bctr':
                jt=JT.get(a)
                if jt is None: res.add('TAIL-INDIRECT@%x'%a); break
                # jump table (env JT='ADDR=BASE:N,...'): target = BASE + word[BASE+4k]; push every target as a path
                for k in range(jt[1]):
                    w=struct.unpack('>i',bytes(I.mem[jt[0]+4*k:jt[0]+4*k+4]))[0]
                    work.append((jt[0]+w)&0xffffffff)
                res.add('JUMPTABLE@%x base %x n %d'%(a,jt[0],jt[1])); break
            if wr and not rd: res.add('KILL@%x %s %s'%(a,m,i.op_str)); break
            if m in('b','ba'):
                tg=btarget(i); a=tg; continue
            if m.startswith('b') and not link:
                tg=btarget(i)
                if tg is not None: work.append(tg)
                a+=4; continue
            a+=4
    return res
FN=[]
for l in open('/home/sam/g5logs/proof_ledger/wt/Userspace/proof_inputs/static/GLEngine.tsv'):
    f=l.rstrip('\n').split('\t')
    if len(f)>5 and not l.startswith('#'):
        col=(2 if 'stockcopy' in sys.argv[1] else 4)
        try: FN.append((int(f[col],16),f[1]))
        except ValueError: pass
FN.sort()
def encl(a):
    best=None
    for ad,n in FN:
        if ad<=a: best=(ad,n)
    return best
def audit(ent,depth=0,seen=None):
    seen=seen if seen is not None else set()
    ind='  '*depth
    S=sites(ent); print(ind+'ENTRY %x'%ent,{k:['%x'%x for x in v] for k,v in S.items()})
    for pc in S['bl']:
        r=walk(pc+4,0,set())
        rets=[x for x in r if x.startswith('RET')]
        bad=[x for x in r if x.startswith(('READ','CALL','TAIL','LEAVE','UNRES'))]
        print(ind+'  site bl@%x: %s | %s'%(pc,'OK all paths kill r3' if not bad and not rets else 'READ/UNRESOLVED' if bad else 'RET-FORWARD',sorted(r)))
        if rets and not bad:
            en=encl(pc)
            print(ind+'    enclosing function of the site: %s'%(en,))
            if en and en[0] not in seen and depth<3:
                seen.add(en[0]); print(ind+'    -> r3 is forwarded to the callers of %s:'%en[1]); audit(en[0],depth+1,seen)
for ent in [int(x,16) for x in sys.argv[2:]]:
    audit(ent); continue
for ent in []:
    S=sites(ent); print('ENTRY %x'%ent,{k:['%x'%x for x in v] for k,v in S.items()})
    for pc in S['bl']:
        r=walk(pc+4,0,set())
        bad=[x for x in r if x.startswith(('READ','CALL','TAIL','RET','LEAVE','UNRES'))]
        print('  site bl@%x: %s | %s'%(pc,'OK all paths kill r3' if not bad else 'UNRESOLVED/READ',sorted(r)))
