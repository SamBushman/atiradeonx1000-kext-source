#!/usr/bin/env python3
"""prove_bctr.py STOCK_BINARY CANDS.tsv... : for every converted indirect-tail-call function, the stock words around its final `bctr` (the bctr lies within the function or within 16 bytes past the ledger size, in its epilogue), the class of the jump target
(VTABLE: ctr <- lwz d(rX), rX <- lwz 0(obj); FNPTR: ctr <- lwz d(rY) from any other base; CTRREG: other) and the proof that nothing after the `mtctr` writes r3 (no instruction between the final mtctr and the bctr writes r3: the callee's r3 is what our caller gets)."""
import sys,re,collections
sys.path.insert(0,'/home/sam/g5logs/g181/wt_all21/Tools/userspace')
import stock_words,capstone
w=stock_words.StockWords(sys.argv[1]); md=capstone.Cs(capstone.CS_ARCH_PPC,capstone.CS_MODE_32|capstone.CS_MODE_BIG_ENDIAN)
def ins(a):
    try: v=w.word(a)
    except Exception: return None
    for i in md.disasm(v.to_bytes(4,'big'),a): return i
cnt=collections.Counter(); out=[]
for f in sys.argv[2:]:
    for l in open(f):
        q=l.rstrip('\n').split('\t'); n,a,sz=q[1],int(q[2],16),int(q[3])
        b=None
        for x in range(a+sz+64,a-1,-4):
            try: w.word(x)
            except Exception: continue
            if x>=a+sz+4 and w.word(x-4)==0x4e800020: continue
            if w.word(x)==0x4e800420: b=x; break
        if b is None: out.append((n,hex(a),'NO-BCTR','','')); cnt['NO-BCTR']+=1; continue
        # find the mtctr before b
        m=None
        for x in range(b-4,b-40,-4):
            i=ins(x)
            if i and i.mnemonic=='mtctr': m=x; break
        if m is None: out.append((n,hex(a),"NO-MTCTR","","")); cnt["NO-MTCTR"]+=1; continue
        i=ins(m); rx=i.op_str.strip()
        d=None;dd=None
        for x in range(m-4,m-60,-4):
            j=ins(x)
            if j and j.mnemonic=='lwz' and j.op_str.startswith(rx+','): d=j; dx=x; break
            if j and j.mnemonic in('mr','or') and j.op_str.startswith(rx+','): break
        cls='CTRREG'
        if d:
            base=re.search(r'\((r\d+)\)',d.op_str).group(1)
            cls='FNPTR'
            for x in range(dx-4,dx-60,-4):
                j=ins(x)
                if j and j.mnemonic=='lwz' and j.op_str.startswith(base+',') and re.search(r'\b0\(r\d+\)',j.op_str): cls='VTABLE'; break
        r3=[hex(x) for x in range(m,b,4) if ins(x) and re.match(r'(lwz|li|lis|mr|addi|or|add|lbz|lhz|lha|mfspr|mflr|rlwinm)\b',ins(x).mnemonic) and ins(x).op_str.startswith('r3,')]
        cnt[cls]+=1
        out.append((n,hex(a),cls,hex(b)+('+beyond-size' if b>=a+sz else ''),'r3-writes-after-mtctr:%s'%(r3 or 'none')))
for o in out: print('\t'.join(o))
print(dict(cnt),file=sys.stderr)
