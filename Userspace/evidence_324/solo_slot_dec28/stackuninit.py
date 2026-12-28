#!/usr/bin/env python3
"""G Dec 28: stack-slot read-before-write finder (static, per function, CFG must-written dataflow).
usage: stackuninit.py IMAGE ENTRYHEX [DEPTH]  (run from ~/g5logs/g181/emu; IMAGE = gld/stock_gld or gld/h7_gld)
Reports loads from N(r1) in the function's own frame (below the entry sp, i.e. after stwu) whose slot is not definitely written on every path (word granularity; stores incl. stmw/stfd/stb/sth; slots whose address escapes via addi rX,r1,off are skipped as callee-written; incoming-arg area above the frame reported separately). Recurses into direct bl callees to DEPTH (default 1)."""
import sys,re,collections
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
img=e.Img(sys.argv[1],0); entry=int(sys.argv[2],16); depth=int(sys.argv[3]) if len(sys.argv)>3 else 1
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN); mem=bytes(img.mem)
def dec(p):
    for i in md.disasm(mem[p:p+4],p): return i
RX=re.compile(r'^(r\d+|f\d+), (-?0x[0-9a-f]+|-?\d+)\((r\d+)\)$')
def imm(s): return int(s,16) if 'x' in s else int(s)
def analyze(fn,d,seen):
    if fn in seen: return
    seen.add(fn)
    # discover function body by flood from entry over branches (stop at blr, treat bl as call)
    insn={};work=[fn];edges=collections.defaultdict(list);calls=[]
    while work:
        p=work.pop()
        if p in insn: continue
        i=dec(p)
        if i is None: continue
        insn[p]=i;m=i.mnemonic;nxt=p+4
        if m=='blr' : continue
        if m in('b','ba'):
            t=int(i.op_str.replace('0x',''),16) if i.op_str.startswith('0x') else None
            if t is not None and abs(t-fn)<0x4000: edges[p].append(t);work.append(t)
            continue
        if m in('bl','bla'):
            t=int(i.op_str,16);calls.append(t);edges[p].append(nxt);work.append(nxt);continue
        if m in('bctr','bctrl','bctrl'):
            if m=='bctrl': edges[p].append(nxt);work.append(nxt)
            continue
        if m.startswith('b') and m not in('blr',):
            ops=i.op_str.split(',');t=ops[-1].strip()
            if t.startswith('0x'):
                tt=int(t,16);edges[p].append(tt);work.append(tt)
            edges[p].append(nxt);work.append(nxt);continue
        edges[p].append(nxt);work.append(nxt)
    # frame size from stwu r1
    fs=None
    for p in sorted(insn):
        i=insn[p]
        if i.mnemonic=='stwu' and i.op_str.startswith('r1,'):
            mm=RX.match(i.op_str)
            if mm:
                v=imm(mm.group(2)); v=v-0x10000 if v>=0x8000 else v; fs=-v; break
    esc=set()
    for p,i in insn.items():
        if i.mnemonic=='addi':
            o=[x.strip() for x in i.op_str.split(',')]
            if o[1]=='r1': esc.update(range((imm(o[2]) if imm(o[2])<0x8000 else imm(o[2])-0x10000)&~3,((imm(o[2]) if imm(o[2])<0x8000 else imm(o[2])-0x10000)&~3)+0x400,4))
    def slots(i):
        m=i.mnemonic;mm=RX.match(i.op_str)
        if not mm or mm.group(3)!='r1': return None
        off=imm(mm.group(2)); off=off-0x10000 if off>=0x8000 else off
        sz={'stw':4,'stwu':4,'lwz':4,'stfs':4,'lfs':4,'stb':1,'lbz':1,'sth':2,'lhz':2,'lha':2,'stfd':8,'lfd':8}.get(m)
        return off,sz
    # must-written dataflow over words
    IN={fn:frozenset()};order=[fn];W=collections.deque([fn]);OUT={}
    findings=set()
    while W:
        p=W.popleft();i=insn.get(p)
        if i is None: continue
        s=set(IN[p]);m=i.mnemonic
        if m=='stmw':
            mm=RX.match(i.op_str)
            if mm and mm.group(3)=='r1':
                off=imm(mm.group(2));off=off-0x10000 if off>=0x8000 else off
                for k in range(0,4*(32-int(mm.group(1)[1:])),4): s.add(off+k)
        elif m.startswith('st'):
            r=slots(i)
            if r and r[1]:
                for k in range(r[0]&~3,r[0]+r[1],4): s.add(k)
        elif m.startswith(('lwz','lbz','lhz','lha','lfs','lfd')):
            r=slots(i)
            if r and r[1] and (r[0]>0x10 or r[0]<0) and -999 not in s and (fs is None or r[0]<fs):
                for k in range(r[0]&~3,r[0]+r[1],4):
                    if m.startswith('lwz') and r[0]<0 and p<fn+0x20 and False: continue
                    if k not in s and (k not in esc or __import__('os').environ.get('NOESC')): findings.add((p,m,r[0],i.op_str))
        if m=='addi' and i.op_str.startswith('r1, r1,'): s.add(-999)
        if m=='stwu' and i.op_str.startswith('r1,'): s=set()   # frame established; slots are relative to new sp: reset
        out=frozenset(s);OUT[p]=out
        for q in edges.get(p,[]):
            new=out if q not in IN else IN[q]&out
            if q not in IN or new!=IN[q]:
                IN[q]=new if q in IN else out; W.append(q)
    print('%sfn %x frame %s insns %d calls %d: %d read-before-write slot loads'%('  '*(2-d)+'',fn,fs,len(insn),len(calls),len(findings)))
    for p,m,off,op in sorted(findings): print('%s  %x %s %s (slot 0x%x)'%('  '*(2-d),p,m,op,off))
    if d>0:
        for t in sorted(set(calls)): analyze(t,d-1,seen)
analyze(entry,depth,set())
