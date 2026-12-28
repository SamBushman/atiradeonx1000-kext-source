import struct
from capstone import *
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN); md.detail=True
R3=None
def regnum(i,op):
    n=i.reg_name(op.reg); return n
NOWRITE=('st','cmp','mt','tw','dcb','icb','sync','isync','eieio','b','cr','mcr')   # op0 is a source
def rw(i):
    """returns (reads_r3, writes_r3) for one non-branch instruction"""
    m=i.mnemonic; ops=i.operands
    names=[]
    for o in ops:
        if o.type==1: names.append(('r',i.reg_name(o.reg)))
        elif o.type==3: names.append(('m',i.reg_name(o.mem.base) if o.mem.base else None,i.reg_name(o.mem.index) if getattr(o.mem,'index',0) else None))
        else: names.append(('i',None))
    reads=False; writes=False
    if m in ('lmw',):
        if names and names[0][0]=='r' and names[0][1].startswith('r'):
            try: n=int(names[0][1][1:]); writes=n<=3
            except: pass
        if len(names)>1 and names[1][0]=='m' and names[1][1]=='r3': reads=True
        return reads,writes
    if m=='stmw':
        try:
            n=int(names[0][1][1:]); reads=n<=3
        except: pass
        if len(names)>1 and names[1][0]=='m' and names[1][1]=='r3': reads=True
        return reads,writes
    src_first=any(m.startswith(p) for p in ('st','cmp','mt','tw','dcb','icb','sync','isync','eieio','cr','mcr')) and not m.startswith(('stw',)) or m.startswith(('stw','stb','sth','stf','stm','mtctr','mtlr','mtspr','mtcrf','mtfsf'))
    for k,nm in enumerate(names):
        if nm[0]=='r':
            if nm[1]=='r3':
                if k==0 and not src_first: writes=True
                else: reads=True
        elif nm[0]=='m':
            if nm[1]=='r3' or nm[2]=='r3': reads=True
            if m.endswith('u') or m.endswith('ux'):
                if nm[1]=='r3': writes=True
    # instructions like 'rlwimi r3,...' read dest too; ignore
    if m.startswith(('rlwimi','insrwi','inslwi')) and writes: reads=True
    return reads,writes
def classify(words,lo,k,maxn=80):
    """after a call at word index k: does any path read r3 before it is written? returns READ/CALL-LIVE/returned/overwritten/window-end"""
    seen=set(); stack=[k+1]; res=set(); n=0
    while stack and n<400:
        j=stack.pop()
        steps=0
        while 0<=j<len(words) and steps<maxn and j not in seen:
            seen.add(j); n+=1; steps+=1
            w=words[j]; got=list(md.disasm(struct.pack('>I',w),lo+4*j))
            if not got: res.add('invalid'); break
            i=got[0]; m=i.mnemonic
            if m=='blr': res.add('returned'); break
            if m in('bl','bla','bctrl','blrl'): res.add('CALL-LIVE'); break
            if m=='bctr': res.add('indirect-jump'); break
            if m in('b','ba'):
                t=int(i.op_str,16); jt=(t-lo)//4
                if abs(jt-j)>200: res.add('tail-jump'); break
                j=jt; continue
            if m.startswith('b'):    # conditional
                try:
                    t=int(i.op_str.split(',')[-1].strip(),16); jt=(t-lo)//4
                    if abs(jt-j)<=200: stack.append(jt)
                    else: res.add('tail-jump')
                except Exception: pass
                j+=1; continue
            r,wr=rw(i)
            if r: res.add('READ'); break
            if wr: res.add('overwritten'); break
            j+=1
        else:
            if steps>=maxn: res.add('window-end')
    return res
