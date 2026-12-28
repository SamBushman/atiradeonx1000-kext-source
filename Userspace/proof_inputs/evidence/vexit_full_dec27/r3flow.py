"""r3 liveness after a call. NO exception swallowing anywhere: any capstone/decoding problem raises."""
import struct, collections
from capstone import *
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN); md.detail=True
SRC_FIRST=('st','cmp','mt','tw','dcb','icb','sync','isync','eieio','cr','mcr')
def dis1(w,addr):
    got=list(md.disasm(struct.pack('>I',w),addr))
    return got[0] if got else None
def rw(i):
    """(reads_r3, writes_r3) for one NON-branch instruction"""
    m=i.mnemonic; names=[]
    for o in i.operands:
        if o.type==1: names.append(('r',i.reg_name(o.reg)))
        elif o.type==3:
            base=i.reg_name(o.mem.base) if o.mem.base else None
            idx=i.reg_name(o.mem.index) if getattr(o.mem,'index',0) else None
            names.append(('m',base,idx))
        else: names.append(('i',None))
    reads=writes=False
    if m=='lmw':
        n=int(names[0][1][1:]); writes=n<=3
        if names[1][0]=='m' and names[1][1]=='r3': reads=True
        return reads,writes
    if m=='stmw':
        n=int(names[0][1][1:]); reads=n<=3
        if names[1][0]=='m' and names[1][1]=='r3': reads=True
        return reads,writes
    src_first=m.startswith(SRC_FIRST)
    for k,nm in enumerate(names):
        if nm[0]=='r' and nm[1]=='r3':
            if k==0 and not src_first: writes=True
            else: reads=True
        elif nm[0]=='m':
            if nm[1]=='r3' or nm[2]=='r3': reads=True
            if (m.endswith('u') or m.endswith('ux')) and nm[1]=='r3': writes=True
    if m.startswith(('rlwimi','insrwi','inslwi')) and writes: reads=True
    return reads,writes
def decode_branch(w,addr):
    """returns None if not a branch, else dict(kind,link,always,target)"""
    op=w>>26
    if op==18:
        d=w&0x3fffffc; d=d-0x4000000 if d&0x2000000 else d
        t=d if w&2 else (addr+d)&0xffffffff
        return dict(kind='b',link=bool(w&1),always=True,target=t)
    if op==16:
        d=w&0xfffc; d=d-0x10000 if d&0x8000 else d
        t=d if w&2 else (addr+d)&0xffffffff
        bo=(w>>21)&31
        return dict(kind='bc',link=bool(w&1),always=bool(bo&0x14==0x14),target=t)
    if op==19 and ((w>>1)&0x3ff) in (16,528):
        bo=(w>>21)&31
        return dict(kind='lr' if ((w>>1)&0x3ff)==16 else 'ctr',link=bool(w&1),always=bool(bo&0x14==0x14),target=None)
    return None
def classify(words,lo,k,maxn=80,near=200):
    """paths after the call at word index k. returns set of: READ, overwritten, returned, CALL-LIVE, tail-jump, indirect-jump, window-end, invalid"""
    seen=set(); stack=[k+1]; res=set(); budget=0
    while stack:
        j=stack.pop(); steps=0
        while True:
            if not (0<=j<len(words)): res.add('window-end'); break
            if j in seen: break
            if steps>=maxn: res.add('window-end'); break
            seen.add(j); steps+=1; budget+=1
            w=words[j]; addr=lo+4*j
            br=decode_branch(w,addr)
            if br:
                if br['link']:           # call (unconditional or conditional): r3 may be an argument
                    res.add('CALL-LIVE')
                    if br['always']: break
                    j+=1; continue
                if br['kind']=='lr':
                    res.add('returned')
                    if br['always']: break
                    j+=1; continue
                if br['kind']=='ctr':
                    res.add('indirect-jump')
                    if br['always']: break
                    j+=1; continue
                jt=(br['target']-lo)//4
                if abs(jt-j)>near:
                    res.add('tail-jump')
                    if br['always']: break
                    j+=1; continue
                if br['always']: j=jt; continue
                stack.append(jt); j+=1; continue
            i=dis1(w,addr)
            if i is None: res.add('invalid'); break
            r,wr=rw(i)
            if r: res.add('READ'); break
            if wr: res.add('overwritten'); break
            j+=1
    return res
def build_tg(words,lo):
    tg=collections.defaultdict(list)
    for k,w in enumerate(words):
        if (w>>26)==18 and not (w&2):
            d=w&0x3fffffc; d=d-0x4000000 if d&0x2000000 else d
            tg[(lo+4*k+d)&0xffffffff].append((k,'bl' if w&1 else 'b'))
    return tg
def kinds_for(words,lo,tg,a):
    kinds=collections.Counter()
    for k,m in tg.get(a,[]):
        if m=='b': kinds['tail-in(caller returns it)']+=1; continue
        R=classify(words,lo,k)
        if 'READ' in R: res='READ'
        elif R&{'CALL-LIVE','invalid'}: res='call-live'
        elif R&{'returned','tail-jump','indirect-jump','window-end'}: res='returned/unresolved'
        else: res='overwritten'
        kinds[res]+=1
    return kinds
def klass(kinds,refs):
    if kinds.get('READ'): return 'READ-NEEDS-RERUN'
    if kinds.get('returned/unresolved') or kinds.get('call-live') or any(k.startswith('tail-in') for k in kinds): return 'CHAINED-UNRESOLVED(rerun i)'
    if not kinds and refs==0: return 'NO-REFS-UNKNOWN(rerun i)'
    if not kinds: return 'SLOT-ONLY(inclusive candidate)'
    return 'NO-READ(inclusive candidate)'
