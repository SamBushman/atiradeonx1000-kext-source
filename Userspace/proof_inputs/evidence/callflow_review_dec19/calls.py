import sys, csv, re
sys.path.insert(0,'/home/sam/atiradeonx1000-kext-source/Tools/userspace')
import machoutil, capstone
R='/home/sam/g5logs/proof_ledger/wt/Userspace/'
md=capstone.Cs(capstone.CS_ARCH_PPC, capstone.CS_MODE_32|capstone.CS_MODE_BIG_ENDIAN)
led={}
for l in open(R+'PROOF_LEDGER.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>5 and q[2].startswith('0x'):
        led[(q[0],int(q[2],16))]=q[1]
byname={(q[0],q[1]):int(q[2],16) for q in (l.rstrip('\n').split('\t') for l in open(R+'PROOF_LEDGER.tsv')) if len(q)>5 and q[2].startswith('0x')}
imgs={'libGLProgrammability':('/home/sam/Documents/ATI-X1900-Decomp/tiger-hd-pull/libGLProgrammability.dylib','head_f360.dylib'),
 'GLDriver':('/home/sam/Documents/ATI-X1900-Decomp/tiger-hd-pull/ATIRadeonX1000GLDriver.bundle.bin','head_gld_f358')}
def calls(path,addr,size,namer):
    m=machoutil.load(path); out=[]
    for i in md.disasm(m.read(addr,size),addr):
        if i.mnemonic in('bl','bla'):
            t=int(i.op_str,16); out.append((i.address,t,namer(m,t)))
        elif i.mnemonic=='b' and i.op_str.startswith('0x'):
            t=int(i.op_str,16)
            if not(addr<=t<addr+size): out.append((i.address,t,'TAIL '+namer(m,t)))
    return out
def main(corp,name):
    sp,hp=imgs[corp]
    sa=byname[(corp,name)]
    size=int([q for q in (l.split('\t') for l in open(R+'PROOF_LEDGER.tsv')) if q[0]==corp and q[1]==name][0][3])
    mh=machoutil.load(hp); hs={s['name']:s['value'] for s in mh.syms}
    hsr={v:k for k,v in hs.items()}
    pair={}
    for l in open(R+'proof_inputs/head_pairing.tsv'):
        q=l.rstrip('\n').split('\t')
        if len(q)>2: pair[(q[0],q[1])]=q[2]
    cand=[name,'_'+name,pair.get((corp,name),''),'_'+pair.get((corp,name),'')]
    ha=None
    for c in cand:
        if c in hs: ha=hs[c]; break
    if ha is None: print('no head symbol for',name); return
    print('==',corp,name,hex(sa),size,'head',hex(ha) if ha else None)
    sn=lambda m,t: led.get((corp,t),'?')
    hn=lambda m,t: hsr.get(t,'?')
    print('STOCK:'); [print('  %x -> %x %s'%c) for c in calls(sp,sa,size,sn)]
    # head size unknown: scan until next symbol
    nxt=min([v for v in hs.values() if v>ha] or [ha+size*3])
    print('HEAD:'); [print('  %x -> %x %s'%c) for c in calls(hp,ha,nxt-ha,hn)]
main(sys.argv[1],sys.argv[2])
