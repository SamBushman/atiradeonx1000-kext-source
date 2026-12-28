import sys,re
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
R='../retype216_dec28/'
I=e.Img('/home/sam/g5logs/g181/emu/j137/GLEngine_stockcopy',0)
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
none={l.split('\t')[0] for l in open(R+'spec_availability.tsv') if l.rstrip('\n').endswith('NONE')}
mem=re.compile(r'^(l|st)(bz|hz|ha|wz|fs|fd|mw|bzu|wzu|hzu|fsu|fdu)\w*$')
out=[]
for l in open(R+'ledger_retype216.tsv'):
    if l.startswith('#'): continue
    f=l.rstrip('\n').split('\t'); name=f[1]
    if name not in none or re.match(r'_gl[A-Z]',name): continue
    a=int(f[2],16); sz=int(f[4])
    first={}  # reg -> 'D' deref first, 'W' written first, 'U' used other
    calls=0; br=0; ninst=0
    for p in range(a,a+sz,4):
        for i in md.disasm(bytes(I.mem[p:p+4]),p):
            ninst+=1; m=i.mnemonic; ops=i.op_str
            if m in('bl','bla','bctrl','bdnzl'):
                if m!='bdnzl': calls+=1
            if m.startswith('b') and m not in('blr','mflr','bl','bctrl') : br+=1
            mm=re.match(r'.*?(-?0x[0-9a-f]+|-?\d+)\((r\d+)\)',ops)
            if mm and re.match(r'^(l|st)',m):
                b=mm.group(2)
                if b not in first: first[b]='D'
            # dest write: first operand reg for non-store ops
            toks=[t.strip() for t in ops.split(',')]
            if re.match(r'^(l|st)\w*x$',m) and len(toks)==3:
                for t in toks[1:]:
                    if t not in first and t!='r0': first[t]='X'
            if toks and toks[0].startswith('r') and not m.startswith('st') and not m.startswith('cmp') and not m.startswith('mt') and not m.startswith('b'):
                if toks[0] not in first: 
                    # check sources used first
                    first[toks[0]]='W'
            # sources used (non-dest) -> 'U'
            for t in toks[1:]:
                for r in re.findall(r'r\d+',t):
                    if r not in first: first[r]='U'
    der=[str(int(r[1:])-3) for r in ['r3','r4','r5','r6','r7','r8','r9','r10'] if first.get(r) in ('D','X')]
    out.append((name,f[3],sz,f[5],f[6],','.join(der),calls,br))
    print('\t'.join(map(str,out[-1])))
