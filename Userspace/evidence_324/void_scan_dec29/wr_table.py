#!/usr/bin/env python3
"""wr_table.py (G, Dec 29): void-return scan of stock and head function bodies for every ledger row in a state.
usage: wr_table.py PROOF_LEDGER.tsv RET_NEED_EXACT2.tsv STATE|@ROWS.tsv OUT.tsv   (STATE: one ledger state; @file: corpus<TAB>function lines, any state)
Recursive descent from the entry over [addr, addr+size) of each image (no linear scan, so inline jump-table data is not decoded).
Per image, per function: W = list of instructions writing r3 or f1 (first register operand of a non-store/non-compare/non-branch instruction, lmw from <=r3, update-form load/store with base r3);
C = calls (bl, bla, bctrl, blrl) and tail branches leaving the extent; I = indirect branches (bctr) and undecodable words.
Verdict: VOID-BOTH (no W, C, I in either image) / HEAD-WRITES / STOCK-WRITES / BOTH-WRITE / CALLS (W empty both, C or I present in either) / NO-IMAGE-SYMBOL (head symbol not found).
Never swallows decode errors: an undecodable reachable word is recorded as I."""
import sys,struct,collections
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
from capstone.ppc import *
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN); md.detail=True
D='/home/sam/g5logs/g181/'
IMG={'GLEngine':(D+'emu/j137/GLEngine_stockcopy',D+'emu/j137/GLEngine_rebuilt'),'GLDriver':(D+'emu/gld/stock_gld',D+'emu/gld/h7_gld'),
 'libGLProgrammability':(D+'wr_imgs/stock_glprog',D+'wr_imgs/head_glprog'),'VA':(D+'wr_imgs/stock_va',D+'wr_imgs/head_va'),
 'GA':(D+'wr_imgs/stock_ga',D+'wr_imgs/head_ga'),'libGL':(D+'wr_imgs/stock_libgl',D+'wr_imgs/head_libgl')}
cache={}
def img(c):
    if c not in cache:
        s=e.Img(IMG[c][0],0); h=e.Img(IMG[c][1],0)
        hs=collections.defaultdict(list)
        for n,t,a in h.syms: hs[n].append(a)
        txt=sorted(set(a for n,t,a in h.syms))
        cache[c]=(s,h,hs,txt)
    return cache[c]
NOWR=('st','cmp','mt','b','dcb','tw','fcmp','cr','sync','isync','mcrf','eieio','icb','mtfsf','mtfsb','mtfsfi')
def scan(I,a,n):
    W=[];C=[];X=[];seen=set();work=[a];end=a+n
    while work:
        p=work.pop()
        while True:
            if p in seen: break
            if not(a<=p<end): C.append('LEAVE@%x'%p); break
            seen.add(p)
            r=list(md.disasm(bytes(I.mem[p:p+4]),p))
            if len(r)!=1: X.append('UNDECODABLE@%x'%p); break
            i=r[0]; m=i.mnemonic.rstrip('.'); ops=i.operands
            if m in('bl','bla','bctrl','blrl') or (m.startswith('b') and m.endswith('l') and m not in('blt','ble','bltl','bne') and False):
                C.append('%x %s %s'%(p,i.mnemonic,i.op_str)); p+=4; continue
            if ops and ops[0].type==PPC_OP_REG and not m.startswith(NOWR):
                if ops[0].reg in(PPC_REG_R3,PPC_REG_F1): W.append('%x %s %s'%(p,i.mnemonic,i.op_str))
            if m in('lmw',) and ops and ops[0].type==PPC_OP_REG and ops[0].reg in (PPC_REG_R3,PPC_REG_R0,PPC_REG_R1,PPC_REG_R2): W.append('%x lmw %s'%(p,i.op_str))
            if (m.endswith('u') or m.endswith('ux')) and m[:2] in('lw','lh','lb','st','lf','sf') :
                for o in ops:
                    if o.type==PPC_OP_MEM and o.mem.base==PPC_REG_R3: W.append('%x %s %s (update base r3)'%(p,i.mnemonic,i.op_str))
            if m in('blr',): break
            if m in('bctr',): X.append('%x %s'%(p,i.mnemonic)); break
            if m.endswith('lr') and m!='blr':  # conditional return: continue fall-through
                p+=4; continue
            if m.startswith('b'):
                t=None
                for o in ops:
                    if o.type==PPC_OP_IMM: t=o.imm&0xffffffff
                if t is None: X.append('%x %s %s'%(p,i.mnemonic,i.op_str)); break
                if m in('b','ba'):
                    if a<=t<end: p=t; continue
                    C.append('TAIL@%x->%x'%(p,t)); break
                work.append(t); p+=4; continue
            p+=4
    return W,C,X
PAIR={}
for _l in open('/home/sam/g5logs/proof_ledger/wt/Userspace/proof_inputs/evidence/head_identity_regen_dec28/head_pairing_proposed_all_corpora.tsv'):
    _q=_l.rstrip('\n').split('\t')
    if not _l.startswith('#') and len(_q)>=4 and _q[3].startswith('0x'): PAIR[(_q[0],_q[1])]=int(_q[3],16)
need={}
SEL=None
if sys.argv[3].startswith('@'):
    SEL=set()
    for l in open(sys.argv[3][1:]):
        q=l.rstrip('\n').split('\t')
        if not l.startswith('#') and len(q)>=2: SEL.add((q[0],q[1]))
for l in open(sys.argv[2]):
    if not l.startswith('#'):
        x=l.rstrip('\n').split('\t'); need[(x[0],x[1])]=x
out=open(sys.argv[4],'w'); out.write('corpus\tname\tneed\tstock_addr\tstock_size\thead_addr\thead_size\tverdict\tstock_W\tstock_C\thead_W\thead_C\tdetail\theadsrc\n')
cnt=collections.Counter()
for l in open(sys.argv[1]):
    x=l.rstrip('\n').split('\t')
    if x[0]=='corpus': continue
    if SEL is not None:
        if (x[0],x[1]) not in SEL: continue
    elif x[5]!=sys.argv[3]: continue
    c,n=x[0],x[1]
    if c not in IMG: continue
    s,h,hs,txt=img(c)
    sa=int(x[2],16); sz=int(x[3])
    ha=hs.get(n); src='sym'
    if not ha:
        try: c11=int(x[11],16)
        except Exception: c11=0
        if c11 and any(a==c11 for a in txt[:0]) : pass
        if c11 and c11 in set(txt): ha=[c11]; src='ledger-col11'
        if not ha and (c,n) in PAIR: ha=[PAIR[(c,n)]]; src='pairing-proposed'
    nd=(need.get((c,n)) or ['']*7)[6]
    if not ha or sz==0: v='NO-HEAD-FUNCTION' if (x[11] in('0x0','0','-','')) else 'NO-IMAGE-SYMBOL'; out.write('\t'.join([c,n,nd,x[2],str(sz),'-','-',v,'','','','','','-'])+'\n'); cnt[v]+=1; continue
    ha=ha[0]; import bisect
    k=bisect.bisect_right(txt,ha); hsz=(txt[k]-ha) if k<len(txt) else 0
    if hsz<=0 or hsz>0x20000: hsz=0
    if hsz==0: v='NO-HEAD-EXTENT'; out.write('\t'.join([c,n,nd,x[2],str(sz),'%x'%ha,'0',v,'','','','','',src])+'\n'); cnt[v]+=1; continue
    sw,sc,sx=scan(s,sa,sz); hw,hc,hx=scan(h,ha,hsz)
    if sw and hw: v='BOTH-WRITE'
    elif hw: v='HEAD-WRITES'
    elif sw: v='STOCK-WRITES'
    elif sc or sx or hc or hx: v='CALLS'
    else: v='VOID-BOTH'
    cnt[v]+=1
    det=';'.join(['S:'+a for a in (sw+sc+sx)[:2]]+['H:'+a for a in (hw+hc+hx)[:2]])
    out.write('\t'.join([c,n,nd,'%x'%sa,str(sz),'%x'%ha,str(hsz),v,str(len(sw)),str(len(sc)+len(sx)),str(len(hw)),str(len(hc)+len(hx)),det])+'\n')
print(dict(cnt))
