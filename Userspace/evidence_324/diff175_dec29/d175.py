#!/usr/bin/env python3
"""G Dec 29: classify the 175 GLDriver NOT-ESTABLISHED static-class DIFF rows (same instruction count after trailing-nop strip, word diffs)."""
import sys,struct,collections,csv
sys.path.insert(0,'/home/sam/g5logs/proof_ledger/wt/Tools/userspace')
src=open('/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/gaps_dec29_difflen_split.py').read().split("c=collections.Counter(); res=[]")[0]
exec(src)
NE={}
for l in open(PL+'PROOF_LEDGER.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[0]=='GLDriver': NE[q[1]]=q
rows=[q for q in st if q[7]=='DIFF' and NE.get(q[1],[0]*6)[5]=='NOT-ESTABLISHED']
print('DIFF NE rows',len(rows),file=sys.stderr)
def fields(w):
    return (w>>26,(w>>21)&31,(w>>16)&31,(w>>11)&31,w&0x7ff)
out=[]
for q in rows:
    n=q[1]; sa,ss,ha,hs=int(q[2],16),int(q[3]),int(q[4],16),int(q[5])
    sw=list(S.words(sa,ss)); hw=list(H.words(ha,hs))
    while sw and sw[-1]==NOP: sw.pop()
    while hw and hw[-1]==NOP: hw.pop()
    if len(sw)!=len(hw): out.append((n,ss,'LEN',len(sw),len(hw))); continue
    kinds=collections.Counter(); nd=0
    for i,(a,b) in enumerate(zip(sw,hw)):
        if a==b: continue
        nd+=1
        if a==NOP or b==NOP: kinds['nop-vs-insn']+=1; continue
        ba=ps.decode_branch(a,sa+4*i); bb=ps.decode_branch(b,ha+4*i)
        if ba and bb:
            ra=S.resolve(ba[1]); rb=H.resolve(bb[1])
            kinds['branch-same-target' if ra==rb else 'branch-diff-target']+=1; continue
        if (a>>26)!=(b>>26): kinds['opcode']+=1; continue
        fa,fb=fields(a),fields(b)
        op=a>>26
        if op in(14,15,24,25,26,27,28,29,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55) :
            # D-form: rD/rS, rA, imm
            if a&0xffff==b&0xffff: kinds['dform-regs-only']+=1
            elif fa[1]==fb[1] and fa[2]==fb[2]: kinds['dform-imm']+=1
            else: kinds['dform-regs+imm']+=1
        else:
            kinds['other-op%d'%op]+=1
    out.append((n,ss,'SAMELEN',len(sw),nd,dict(kinds)))
for o in out: print('\t'.join(map(str,o)))
