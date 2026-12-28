import sys,re,struct,collections
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN); md.detail=True
from capstone.ppc import *
IM={'GLEngine':'j137/GLEngine_stockcopy','GLDriver':'gld/stock_gld'}
def rw(ins):
    """(reads r3?, writes r3?) via capstone operand access; calls clobber r3"""
    rd=wr=False
    regs_r,regs_w=ins.regs_access()
    return (PPC_REG_R3 in regs_r),(PPC_REG_R3 in regs_w)
rows=[l.rstrip('\n').split('\t') for l in open('vexit_classes.tsv')]
bycorp=collections.defaultdict(list)
for r in rows: bycorp[r[0]].append(r)
out=[]
for c,rs in bycorp.items():
    I=e.Img(IM[c],0); lo,hi=I.text[0] if isinstance(I.text,list) else I.text
    import gc
    ins=list(md.disasm(bytes(I.mem[lo:hi]),lo)); idx={i.address:k for k,i in enumerate(ins)}
    words=struct.unpack('>%dI'%((hi-lo)//4),bytes(I.mem[lo:hi]))
    # all data words incl. other segments not scanned: text only (tables are usually in data; note limit)
    for r in rs:
        a=int(next(x for x in open('vexit_out.tsv') if x.split('\t')[1]==r[1]).split('\t')[2],16)
        kinds=collections.Counter()
        for k,i in enumerate(ins):
            if i.mnemonic in('bl','b') and i.op_str.startswith('0x') and int(i.op_str,16)==a:
                tail=(i.mnemonic=='b')
                if tail: kinds['tail']+=1; continue
                res='falls-off'
                for j in ins[k+1:k+40]:
                    rd,wr=rw(j)
                    if rd and j.mnemonic not in('blr',): res='READ'; break
                    if j.mnemonic=='blr': res='returned(r3 left)'; break
                    if wr or j.mnemonic in('bl','bctrl'): res='overwritten'; break
                    if j.mnemonic in('b','bctr','bc','beq','bne','bgt','blt','bge','ble') : 
                        pass
                kinds[res]+=1
        out.append((c,r[1],r[2],dict(kinds)))
for o in out: print('\t'.join(map(str,o)))
