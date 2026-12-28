#!/usr/bin/env python3
"""Mandatory control suite for r3flow. Exit status != 0 on any failure or exception."""
import sys; sys.path.insert(0,'.')
import r3flow as F
def D(op,a,b,imm): return (op<<26)|(a<<21)|(b<<16)|(imm&0xffff)
def li(r,v): return D(14,r,0,v)
def mr(ra,rs): return (31<<26)|(rs<<21)|(ra<<16)|(rs<<11)|(444<<1)
def stw(rs,d,ra): return D(36,rs,ra,d)
def lwz(rd,d,ra): return D(32,rd,ra,d)
def cmpwi(r,v): return D(11,0,r,v)
def addi(rd,ra,v): return D(14,rd,ra,v)
def b(off,lk=0): return (18<<26)|(off&0x3fffffc)|lk
def bc(bo,bi,off): return (16<<26)|(bo<<21)|(bi<<16)|(off&0xfffc)
BLR=0x4e800020; BCTR=0x4e800420; BEQLR=0x4d820020
MTCTR3=0x7c6903a6
LO=0x10000
NOP=0x60000000
def call(extra,pad=0): return [b(0x100,1)]+extra   # idx0 = bl (target irrelevant)
T=[]
def t(name,words,must,mustnot=()): T.append((name,words,set(must),set(mustnot)))
t('mr r4,r3',            call([mr(4,3),BLR]),            {'READ'})
t('stw r3,0(r1)',        call([stw(3,0,1),BLR]),         {'READ'})
t('cmpwi r3,0',          call([cmpwi(3,0),BLR]),         {'READ'})
t('lwz r5,0(r3) base',   call([lwz(5,0,3),BLR]),         {'READ'})
t('stw r4,8(r3) base',   call([stw(4,8,3),BLR]),         {'READ'})
t('addi r4,r3,1',        call([addi(4,3,1),BLR]),        {'READ'})
t('addi r3,r3,1',        call([addi(3,3,1),BLR]),        {'READ'})
t('lwz r3,4(r3)',        call([lwz(3,4,3),BLR]),         {'READ'})
t('mtctr r3',            call([MTCTR3,BLR]),             {'READ'})
t('li r3 overwrite',     call([li(3,0),BLR]),            {'overwritten'},{'READ','returned'})
t('mr r3,r4 overwrite',  call([mr(3,4),BLR]),            {'overwritten'},{'READ'})
t('lwz r3,0(r1) overwr', call([lwz(3,0,1),BLR]),         {'overwritten'},{'READ'})
t('unrelated then li',   call([mr(5,6),li(3,1),BLR]),    {'overwritten'},{'READ'})
t('blr leftover',        call([BLR]),                    {'returned'},{'READ','overwritten'})
t('unrelated then blr',  call([li(4,1),BLR]),            {'returned'},{'READ','overwritten'})
# conditional: idx1 cmpwi r4; idx2 beq ->idx5; idx3 mr r4,r3 (read); idx4 blr; idx5 li r3; idx6 blr
t('cond read one branch',call([cmpwi(4,0),bc(12,2,12),mr(4,3),BLR,li(3,0),BLR]), {'READ','overwritten'})
# conditional where BOTH arms overwrite
t('cond both overwrite', call([cmpwi(4,0),bc(12,2,12),li(3,1),BLR,li(3,0),BLR]), {'overwritten'},{'READ','returned'})
# branch taken arm reads, fallthrough overwrites
t('cond taken reads',    call([cmpwi(4,0),bc(12,2,12),li(3,1),BLR,mr(4,3),BLR]), {'READ','overwritten'})
# b-tail then read: idx1 b +12 (->idx4); idx4 mr r4,r3
t('read after near b',   call([b(12),NOP,NOP,mr(4,3),BLR]), {'READ'})
t('overwrite after near b',call([b(12),NOP,NOP,li(3,0),BLR]), {'overwritten'},{'READ'})
# far b: tail-jump out of window
t('far b tail',          call([b(0x4000)]),               {'tail-jump'},{'READ','overwritten'})
t('bctr',                call([BCTR]),                    {'indirect-jump'},{'READ','overwritten'})
t('beqlr then li',       call([BEQLR,li(3,0),BLR]),       {'returned','overwritten'},{'READ'})
t('second call live',    call([b(0x100,1),BLR]),          {'CALL-LIVE'},{'READ'})
t('invalid word',        call([0x00000000]),              {'invalid'})
t('empty tail',          call([]),                        {'window-end'})
t('loop reads',          call([cmpwi(4,0),bc(4,2,-4),mr(4,3),BLR]), {'READ'})
t('stmw covers r3',      call([(47<<26)|(3<<21)|(1<<16)|0x10,BLR]), {'READ'})
t('lmw writes r3',       call([(46<<26)|(3<<21)|(1<<16)|0x10,BLR]), {'overwritten'},{'READ'})
bad=0
for name,w,must,mustnot in T:
    got=F.classify(w,LO,0)
    ok=must<=got and not (mustnot&got)
    if not ok: bad+=1
    print('PASS' if ok else 'FAIL',name,sorted(got))
# scanner-level (kinds_for / klass) controls
def scan(words,a): 
    tg=F.build_tg(words,LO); return F.klass(F.kinds_for(words,LO,tg,a),0 if a not in tg else 1)
# function F at LO+0x400 (idx 0x100); callers bl from idx 0..
def img(callers,tail=()):
    w=[NOP]*0x120
    for idx,seq in callers:
        for q,x in enumerate(seq): w[idx+q]=x
    return w
FADDR=LO+0x400
def blF(idx): return (18<<26)|(((FADDR-(LO+4*idx))&0x3fffffc))|1
def bF(idx): return (18<<26)|(((FADDR-(LO+4*idx))&0x3fffffc))
S=[]
S.append(('scan: caller reads r3 -> READ',img([(0,[blF(0),mr(4,3),BLR])]),'READ-NEEDS-RERUN'))
S.append(('scan: caller overwrites -> NO-READ',img([(0,[blF(0),li(3,0),BLR])]),'NO-READ(inclusive candidate)'))
S.append(('scan: caller returns leftover -> CHAINED',img([(0,[blF(0),BLR])]),'CHAINED-UNRESOLVED(rerun i)'))
S.append(('scan: b tail-in -> CHAINED',img([(0,[bF(0)])]),'CHAINED-UNRESOLVED(rerun i)'))
S.append(('scan: no callers, refs=0 -> NO-REFS',img([]),'NO-REFS-UNKNOWN(rerun i)'))
S.append(('scan: mixed overwrite+read -> READ',img([(0,[blF(0),li(3,0),BLR]),(8,[blF(8),cmpwi(3,0),BLR])]),'READ-NEEDS-RERUN'))
for name,w,exp in S:
    tg=F.build_tg(w,LO)
    kinds=F.kinds_for(w,LO,tg,FADDR)
    refs=0 if exp.startswith('NO-REFS') else 1
    got=F.klass(kinds,refs)
    ok=got==exp
    if not ok: bad+=1
    print('PASS' if ok else 'FAIL',name,got,dict(kinds))
# slot-only: no callers but data ref
got=F.klass(F.kinds_for(img([]),LO,F.build_tg(img([]),LO),FADDR),1)
ok=got.startswith('SLOT-ONLY'); bad+=0 if ok else 1; print('PASS' if ok else 'FAIL','scan: slot-only',got)
print('CONTROL SUITE:',len(T)+len(S)+1,'cases,',bad,'failures')
sys.exit(1 if bad else 0)
