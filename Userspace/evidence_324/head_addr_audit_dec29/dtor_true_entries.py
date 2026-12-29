#!/usr/bin/env python3
"""dtor_true_entries.py (G Dec 29): true 20782dd9 entries of the Loop* dtors / deleting dtors. Method: head preserves the stock function order, so bracket each stock function between its nearest stock neighbours that have a head symbol; enumerate head function pieces inside the bracket (a piece ends at blr / unconditional b / bctr, pieces separated by nop padding, 16-byte aligned starts); match a stock body to a piece by masked word equality (branch displacement masked), else by shape (word count, opcode sequence)."""
import sys,csv,struct
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
H=e.Img('/home/sam/g5logs/g181/emu/gld/h7_gld',0); S=e.Img('/home/sam/g5logs/proof_ledger/stock_dir/gld_ATIRadeonX1000GLDriver',0)
sym={}
for n,t,a in H.syms: sym.setdefault(n,a)
R=[r for r in csv.DictReader(open('/home/sam/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv'),delimiter='\t') if r['#corpus']=='GLDriver']
R.sort(key=lambda r:int(r['stock_addr'],16)); idx={r['function']:i for i,r in enumerate(R)}
def W(I,a,n): return struct.unpack('>%dI'%(n//4),bytes(I.mem[a:a+n]))
def mask(w):
    op=w>>26
    return w&0xfc000003 if op==18 else w&0xffff0003 if op==16 else w
def pieces(lo,hi):
    out=[]; a=lo
    ws=W(H,lo,hi-lo)
    i=0; start=None
    while i<len(ws):
        w=ws[i]
        if w==0x60000000 and start is None: i+=1; continue
        if start is None: start=i
        op=w>>26
        term=(w==0x4e800020) or (op==18 and not (w&1)) or (op==19 and ((w>>1)&0x3ff)==528 and not w&1)
        if term:
            # bc? no; unconditional b/blr/bctr ends a piece only if next is nop pad or end
            nxt=ws[i+1] if i+1<len(ws) else 0x60000000
            if nxt==0x60000000 or i+1>=len(ws):
                out.append((lo+4*start,lo+4*(i+1))); start=None
        i+=1
    if start is not None: out.append((lo+4*start,hi))
    return out
names=['LoopHeader__dtor','LoopHeader__deleting_dtor','LoopFooter__dtor','LoopFooter__deleting_dtor','LoopRegister__dtor','LoopRegister__deleting_dtor','LoopIndexedSet__dtor','LoopIndexedSet__deleting_dtor','LoopIndexedConstSet__dtor','LoopIndexedConstSet__deleting_dtor','LoopIndexedInputSet__dtor','LoopIndexedInputSet__deleting_dtor','LoopIndexedOutputSet__dtor','LoopIndexedOutputSet__deleting_dtor']
out=open('dtor_true_entries.tsv','w'); out.write('name\tstock_addr\tstock_size\tledger_head_addr\tbracket_lo\tbracket_hi\tcandidates_in_bracket\ttrue_head_entry\tmethod\n')
for n in names:
    i=idx[n]; r=R[i]; sa=int(r['stock_addr'],16); sz=int(r['size'])
    lo=hi=None
    for j in range(i-1,-1,-1):
        if R[j]['function'] in sym and R[j]['function'] not in names: lo=sym[R[j]['function']]; break
    for j in range(i+1,len(R)):
        if R[j]['function'] in sym and R[j]['function'] not in names: hi=sym[R[j]['function']]; break
    # extend lo past the function lo itself: start at lo+size of that symbol is unknown; use lo as start of its piece and skip first piece
    P=pieces(lo,hi)[1:]
    sw=[mask(w) for w in W(S,sa,sz)]
    while sw and sw[-1]==0x60000000: sw.pop()
    ex=[p for p in P if [mask(w) for w in W(H,p[0],p[1]-p[0])]==sw]
    out.write('\t'.join([n,hex(sa),str(sz),r['head_addr'],hex(lo),hex(hi),' '.join('%x-%x'%p for p in P),' '.join('%x'%p[0] for p in ex) or '',('exact masked match' if ex else 'no exact match')])+'\n')
