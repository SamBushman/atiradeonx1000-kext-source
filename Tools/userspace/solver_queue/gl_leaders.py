import sys,re,csv
sys.path.insert(0,'Tools/userspace')
import machoutil
from capstone import *
img=machoutil.load(sys.argv[1]); md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
COND=('beq','bne','blt','ble','bgt','bge','bdnz','bdz','bso','bns','bdnzl','bdzl','bc','bdnzt','bdnzf','bdzt','bdzf')
def leaders(a,gap):
    end=a+gap; L={a}
    for i in md.disasm(img.read(a,gap),a):
        m=i.mnemonic; t=re.findall(r'0x[0-9a-f]+',i.op_str)
        if m in ('bl','bla','bctrl','blrl'):
            if i.address+4<end: L.add(i.address+4)
            continue
        if m in ('b','ba') or m in COND or m.startswith(('bdnz','bdz')):
            if t and a<=int(t[-1],16)<end: L.add(int(t[-1],16))
        if m in COND or m.startswith(('bdnz','bdz')):
            if i.address+4<end: L.add(i.address+4)
    return sorted(L)
ext={}
for l in open('Userspace/proof_inputs/extent_all.tsv'):
    f=l.rstrip('\n').split('\t')
    if f[0]=='GLEngine': ext[f[2]]=(int(f[1],16),int(f[4]))
known={}
for l in open(sys.argv[2]):
    f=l.rstrip('\n').split('\t'); known[f[0]]=f[1]
ok=bad=0; out=[]
for l in open(sys.argv[3]):
    if l.startswith('#'): continue
    f=l.rstrip('\n').split('\t'); i,n,ad=f[0],f[1],f[2]
    a,gap=ext[n]
    L=','.join('%x'%x for x in leaders(a,gap))
    out.append((i,n,L,known.get(i)))
for i,n,L,k in out:
    if k is not None:
        if k==L: ok+=1
        else: bad+=1; print('DIFF',n,'known',k[:60],'calc',L[:60])
print('validated equal',ok,'different',bad,'new',sum(1 for o in out if o[3] is None))
open(sys.argv[4],'w').write(''.join(f'{i}\t{L}\n' for i,n,L,k in out))
