# fork H: strengthened rotated-control partner rule (coordinator Dec 18): for each undiscriminated row pick 3 partners from the same ledger table whose STOCK code differs most in stores and branches (so rotating the head onto them changes the observable effects), size 16..1500 bytes
import struct,sys,collections
sys.path.insert(0,'wt/Tools/userspace')
from capstone import *
P='/home/sam/Desktop/atiradeonx1000-stock-backup-2026-10-06/Libraries/libGLProgrammability.dylib'
d=open(P,'rb').read(); off=0
if d[:4]==b'\xca\xfe\xba\xbe':
    n=struct.unpack('>I',d[4:8])[0]
    for i in range(n):
        ct,cs,o,sz,al=struct.unpack('>5I',d[8+20*i:28+20*i])
        if ct==18: off=o;break
nc=struct.unpack('>I',d[off+16:off+20])[0]; p=off+28; segs=[]
for _ in range(nc):
    cmd,sz=struct.unpack('>II',d[p:p+8])
    if cmd==1:
        vm,vs,fo,fs=struct.unpack('>4I',d[p+24:p+40]); segs.append((vm,vs,off+fo))
    p+=sz
def rd(a,n):
    for vm,vs,fo in segs:
        if vm<=a<vm+vs: return d[fo+a-vm:fo+a-vm+n]
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
ST={'stb','sth','stw','stwu','stbu','sthu','stfs','stfd','stfsu','stfdu','stmw','stwx','stbx','sthx','stwux','stfsx','stfdx','stswi'}
def prof(a,size):
    raw=rd(a,size) or b''
    st=br=0
    for i in md.disasm(raw,a):
        m=i.mnemonic.rstrip('+-')
        if m in ST: st+=1
        elif m.startswith('b') and m not in ('b','bl','blr','bctr','bctrl','blrl','bla') and not m.endswith('l'): br+=1
    return st,br
tab={}
for t in ('rz','ctx','imp'):
    L=[]
    for l in open(f'partners/real_{t}.tsv'):
        if l.startswith('#'): continue
        q=l.rstrip('\n').split('\t')
        try: a=int(q[2],16); sz=int(q[4])
        except: continue
        L.append((q[1],a,sz)+prof(a,min(sz,4000)))
    tab[t]=L
cmd={}
rev={}
for l in open('wt/Userspace/proof_inputs/long_name_alias.map'):
    q=l.rstrip('\n').split('\t'); rev[q[0]]=q[1]
for f in ('cmds_v9s.tsv','cmds_long.tsv'):
    for l in open('partners/'+f):
        q=l.rstrip('\n').split('\t'); cmd[(q[0],q[1])]=q[2]
out=open('partners/partners.tsv','w')
for l in open('wt/Userspace/proof_inputs/v5_real_run_column.tsv'):
    p=l.rstrip('\n').split('\t')
    if len(p)<9 or p[8]!='rot-undiscriminated': continue
    row,addr=p[0],p[1]; real=row; row=rev.get(row,row)
    ral=row
    typ=cmd.get((row,addr))
    if typ is None:
        out.write(f'{row}\t{addr}\t-\tNOTYPE\n'); continue
    # ledger name of this row (alias for long names)
    me=[x for x in tab[typ] if x[0]==(real if len(real)>=96 else row)]
    if not me: out.write(f'{row}\t{addr}\t-\tNOSELF\n'); continue
    me=me[0]
    cand=[x for x in tab[typ] if x[0]!=real and len(x[0])<96 and 16<=x[2]<=1500]
    cand.sort(key=lambda x:-(abs(x[3]-me[3])+abs(x[4]-me[4])+(0 if x[3]!=me[3] else -5)))
    ps=[]; 
    for x in cand:
        if x[0] not in ps: ps.append(x[0])
        if len(ps)==3: break
    out.write(f'{row}\t{addr}\t{typ}\t{",".join(ps)}\t{me[3]},{me[4]}\n')
