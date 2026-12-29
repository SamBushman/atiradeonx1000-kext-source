#!/usr/bin/env python3
"""head_addr_audit.py (G Dec 29): audit PROOF_LEDGER column head_addr against the current head images.
For every ledger row with a head_addr: head symbol address by name (nm of the current head image; exact, '_'+name, name without leading '_'), else pairing (head_pairing.tsv: tier / source), plus an entry-plausibility test for addresses that are not symbol starts: the previous non-nop head instruction must be an unconditional terminator (blr, b, bctr, trap) and the first instruction must not be a conditional branch.
verdicts: OK-SYM (ledger addr == head symbol address) | MISMATCH-SYM (head symbol exists at a different address) | OK-PAIR-A (no symbol; pairing exact/tier A/by-name and ledger addr == pairing addr and entry plausible) | PAIR-TIER-B (pairing tier B-STRUCT/other: not accepted) | MISMATCH-PAIR | NOT-ENTRY (ledger addr is not a function entry by the plausibility test) | UNPAIRED (no symbol, no pairing) | NO-HEAD-ADDR
usage: head_addr_audit.py PROOF_LEDGER.tsv head_pairing.tsv OUT.tsv"""
import sys,os,re,csv,collections
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
D='/home/sam/g5logs/g181/'
HEAD={'GLEngine':D+'emu/j137/GLEngine_rebuilt','GLDriver':D+'emu/gld/h7_gld','libGLProgrammability':D+'wr_imgs/head_glprog','VA':D+'wr_imgs/head_va','GA':D+'wr_imgs/head_ga','libGL':D+'wr_imgs/head_libgl'}
IM={c:e.Img(p,0) for c,p in HEAD.items()}
SYM={}
for c,I in IM.items():
    d={}
    for n,t,a in I.syms: d.setdefault(n,a)
    SYM[c]=d
TXT={}
for c,I in IM.items():
    t=[(a,a+b) for n,a,b,*_ in I.sects if n=='__text']; TXT[c]=t[0]
PAIR={}
for l in open(sys.argv[2]):
    q=l.rstrip('\n').split('\t')
    if l.startswith('#') or len(q)<5: continue
    PAIR[(q[0],q[1])]=(q[2],int(q[3],16) if q[3].startswith('0x') else None,q[4])
def word(c,a):
    I=IM[c]; return int.from_bytes(bytes(I.mem[a:a+4]),'big')
def entry_ok(c,a):
    lo,hi=TXT[c]
    if not (lo<=a<hi): return False,'outside __text'
    why=[]
    p=a-4
    while p>=lo and word(c,p)==0x60000000: p-=4
    if p>=lo:
        i=list(md.disasm(word(c,p).to_bytes(4,'big'),p))
        m=i[0].mnemonic if i else '?'
        if not (m in('blr','b','bctr','trap','tw','twi') or (m=='b')): why.append('prev insn %s'%m)
    i=list(md.disasm(word(c,a).to_bytes(4,'big'),a)); m=i[0].mnemonic if i else '?'
    if m in('beq','bne','blt','bgt','ble','bge','bdnz','bdz','bc'): why.append('first insn %s'%m)
    return (not why),'; '.join(why)
out=open(sys.argv[3],'w'); out.write('corpus\tname\tstate\tledger_head_addr\tsym_addr\tpair_addr\tpair_source_tier\tverdict\tdetail\n')
cnt=collections.Counter()
for r in csv.DictReader(open(sys.argv[1]),delimiter='\t'):
    c=r['#corpus']; n=r['function']; ha=r['head_addr']
    if c not in HEAD: continue
    if not ha or ha=='-': v='NO-HEAD-ADDR'; sa=pa=None; tier=''; det=''
    else:
        la=int(ha,16); S=SYM[c]
        sa=next((S[x] for x in (n,'_'+n,n.lstrip('_')) if x in S),None)
        pp=PAIR.get((c,n)); pa=pp[1] if pp else None; tier=(pp[2][:60] if pp else '')
        det=''
        if sa is not None:
            if sa==la: v='OK-SYM'
            else: v='MISMATCH-SYM'; det='head symbol %s at %x'%(n,sa)
        elif pp:
            tierB='B-STRUCT' in pp[2]
            if pa is None: v='UNPAIRED'; det='pairing without address'
            elif pa!=la: v='MISMATCH-PAIR'; det='pairing %s at %x'%(pp[0],pa)
            else:
                ok,why=entry_ok(c,la)
                if not ok: v='NOT-ENTRY'; det=why
                elif tierB: v='PAIR-TIER-B'
                else: v='OK-PAIR-A'
        else:
            ok,why=entry_ok(c,la)
            v='UNPAIRED' if ok else 'NOT-ENTRY'; det='no symbol and no pairing'+('' if ok else '; '+why)
    cnt[(c,v)]+=1
    out.write('\t'.join([c,n,r['state'],ha,'%x'%sa if sa is not None else '','%x'%pa if pa else '',tier,v,det])+'\n')
out.close()
for k,v in sorted(cnt.items()): print(k,v)
