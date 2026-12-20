#!/usr/bin/env python3
"""holeiso.py - batch isolation of the unreferenced GLEngine hole rows (H extra_rows.tsv: _raw_entry_* and unsym_*), stock vs head3xx7 (G, Dec 20).
Each hole is executed (unicorn PPC32 BE) from its first word in the stock image and, at its head3xx7 location, in the h7 image, with an identical seeded register/memory image, N trials.
Stops when pc leaves the hole, on blr/ctr-return into unmapped code, a fault, or an instruction limit. Compared: stop kind, instruction count, fault address, memory writes, final GPR/FPR/CR/CTR/XER, and
exit pc / address-valued registers resolved to (function name, offset) in each image (so layout differences do not count).  usage: holeiso.py OUT.tsv [trials]"""
import sys,re,struct,random,bisect
from unicorn import *
from unicorn.ppc_const import *
IMG=sys.argv[0].rsplit('/',1)[0]
def seg(path):
    b=open(path,'rb').read(); n=struct.unpack('>I',b[16:20])[0]; o=28; S=[]
    for _ in range(n):
        cmd,sz=struct.unpack('>II',b[o:o+8])
        if cmd==1:
            name=b[o+8:o+24].rstrip(b'\0').decode(); va,vs,fo,fs=struct.unpack('>IIII',b[o+24:o+40]); S.append((name,va,vs,fo,fs))
        o+=sz
    return b,S
class Img:
    def __init__(s,path,syms):
        s.b,s.S=seg(path); s.names=sorted(syms); s.A=[a for a,_ in s.names]
    def name(s,a):
        i=bisect.bisect_right(s.A,a)-1
        if i<0: return None
        n=s.names[i]; return (n[1],a-n[0])
    def inimg(s,a): return any(va<=a<va+vs for _,va,vs,_,_ in s.S)
def syms_h7(p):
    r=[]
    for l in open(p):
        q=l.split()
        if len(q)>=3 and re.match(r'^[0-9a-f]{8}$',q[0]): r.append((int(q[0],16),q[2]))
    return r
def syms_stock():
    r=[]
    for l in open('/home/sam/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv'):
        p=l.split('\t')
        if p[0]=='GLEngine':
            try: r.append((int(p[2],16),p[1]))
            except: pass
    return r
STK=Img('img/stock_gleng',syms_stock()); H7=Img('img/h7_gleng',syms_h7('dp/nm_gleng_new.txt'))
def mk(im):
    uc=Uc(UC_ARCH_PPC,UC_MODE_PPC32|UC_MODE_BIG_ENDIAN)
    for name,va,vs,fo,fs in im.S:
        if vs==0: continue
        a=va&~0xfff; e=(va+vs+0xfff)&~0xfff
        try: uc.mem_map(a,e-a)
        except UcError: pass
        uc.mem_write(va,im.b[fo:fo+fs])
    uc.mem_map(0x40000000,0x200000)
    return uc
REGS=[getattr(__import__('unicorn.ppc_const',fromlist=['x']),'UC_PPC_REG_%d'%i) for i in range(32)]
FPR=[getattr(__import__('unicorn.ppc_const',fromlist=['x']),'UC_PPC_REG_FPR%d'%i) for i in range(32)]
def init(uc,seed):
    r=random.Random(seed)
    data=bytes((i*2654435761>>13)&255 for i in range(0x10000)) 
    uc.mem_write(0x40000000,data*32)
    uc.reg_write(UC_PPC_REG_MSR,0x2000|0x8000|0x2000000)
    vals={}
    for i in range(32):
        k=r.random()
        if k<0.45: v=0x40100000+(r.randrange(0,0x8000)&~3)
        elif k<0.7: v=r.choice([0,1,2,3,4,8,0xffffffff,0x7fffffff,0x80000000,r.randrange(0,65536)])
        else: v=r.getrandbits(32)
        vals[i]=v
    vals[1]=0x401f0000
    for i in range(32): uc.reg_write(REGS[i],vals[i])
    for i in range(32): uc.reg_write(FPR[i],struct.unpack('>Q',struct.pack('>d',r.choice([0.0,1.0,-2.5,3.75,1e10,0.1,255.0,r.uniform(-1e3,1e3)])))[0])
    uc.reg_write(UC_PPC_REG_CR,r.getrandbits(32)); uc.reg_write(UC_PPC_REG_CTR,0x40100000+r.randrange(0,0x4000)&~3); uc.reg_write(UC_PPC_REG_LR,0xdead0000)
def run(im,lo,hi,seed,limit=300):
    uc=mk(im); init(uc,seed); W=[]; cnt=[0]; ex=[None]; RD=[0]
    def hc(u,a,sz,_):
        if not (lo<=a<hi) and cnt[0]>0: ex[0]=a; u.emu_stop(); return
        cnt[0]+=1
        if cnt[0]>limit: ex[0]='limit'; u.emu_stop()
    def hw(u,t,a,sz,v,_): W.append((a,sz,v&((1<<(8*sz))-1)))
    def hr(u,t,a,sz,v,_):
        if not (0x40000000<=a<0x40200000) and im.inimg(a) and not (lo<=a<hi): RD[0]+=1
    uc.hook_add(UC_HOOK_CODE,hc); uc.hook_add(UC_HOOK_MEM_WRITE,hw); uc.hook_add(UC_HOOK_MEM_READ,hr)
    fault=None
    try: uc.emu_start(lo,0xffffffff,0,limit+5)
    except UcError as e: fault=(str(e),)
    if fault and ex[0] is None: ex[0]='fault'
    pc=uc.reg_read(UC_PPC_REG_PC)
    regs=[uc.reg_read(REGS[i]) for i in range(32)]
    fpr=[uc.reg_read(FPR[i]) for i in range(32)]
    st=dict(kind=('exit' if isinstance(ex[0],int) else ex[0] or 'end'),exitpc=ex[0] if isinstance(ex[0],int) else pc,n=cnt[0],w=W,regs=regs,fpr=fpr,cr=uc.reg_read(UC_PPC_REG_CR),ctr=uc.reg_read(UC_PPC_REG_CTR),lr=uc.reg_read(UC_PPC_REG_LR),fault=fault,imgread=RD[0])
    return st
def norm(im,v):
    if im.inimg(v) and v>=0x1000 and not (0x40000000<=v<0x40200000):
        n=im.name(v); return ('A',n) if n else v
    return v
def eq(a,b): return a==b or norm(STK,a)==norm(H7,b)
def compare(ss,hh):
    d=[]
    if ss['kind']!=hh['kind']: d.append('kind %s/%s'%(ss['kind'],hh['kind']))
    if ss['n']!=hh['n']: d.append('count %d/%d'%(ss['n'],hh['n']))
    es,eh=norm(STK,ss['exitpc']),norm(H7,hh['exitpc'])
    if ss['kind']=='exit' and not eq(ss['exitpc'],hh['exitpc']): d.append('exit %s/%s'%(es,eh))
    if len(ss['w'])!=len(hh['w']) or any(a!=b or sa!=sb or not eq(v,w) for (a,sa,v),(b,sb,w) in zip(ss['w'],hh['w'])): d.append('writes')
    for i in range(32):
        if not eq(ss['regs'][i],hh['regs'][i]): d.append('r%d'%i)
        if ss['fpr'][i]!=hh['fpr'][i]: d.append('f%d'%i)
    if ss['cr']!=hh['cr']: d.append('cr')
    if not eq(ss['ctr'],hh['ctr']): d.append('ctr')
    if not eq(ss['lr'],hh['lr']): d.append('lr')
    return d
def _load_stock_text():
    D={}; L=[]
    for l in open('/home/sam/g5logs/g181/stock_gleng.dis',errors='replace'):
        m=re.match(r'([0-9a-f]{8})\t(\S+)\t?(.*)',l)
        if m: L.append((int(m.group(1),16),m.group(2),m.group(3).split(';')[0].strip()))
    return L
BRX=re.compile(r'x')
def hnorm(m,a):
    if m.startswith('b') and not (m.endswith('lr') or m.endswith('ctr') or m.endswith('ctrl') or m.endswith('lrl')):
        p=a.split(','); p[-1]='T'; return (m,','.join(p))
    a=re.sub(r'(?<![A-Za-z0-9_])(?!r\d|f\d|cr\d|lr|ctr|0x)[A-Za-z_][A-Za-z_0-9\.\$]*','S',a)
    a=re.sub(r'0x[0-9a-f]{5,}','A',a); return (m,a)
SL=_load_stock_text(); SD=SL and {a:(a,m,o) for a,m,o in SL}; sidx={a:a for a in SD}; SD=SD
HD=[]
for l in open('ifd/ifd_gleng_new.dis',errors='replace'):
    m=re.match(r'([0-9a-f]{8})\t(\S+)\t?(.*)',l)
    if m: HD.append((int(m.group(1),16),m.group(2),m.group(3).split(';')[0].strip()))
HN=[hnorm(m,a) for _,m,a in HD]
import collections
HIDX=collections.defaultdict(list)
for i,x in enumerate(HN): HIDX[x].append(i)
if __name__=='__main__':
    out=open(sys.argv[1],'w'); N=int(sys.argv[2]) if len(sys.argv)>2 else 8
    cmp_={}
    for l in open('/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/head3xx7/unowned_text/holes_static_compare.tsv'):
        p=l.rstrip('\n').split('\t')
        if p[0]=='GLEngine': cmp_[p[1]]=p
    rows=[]
    for l in open('/home/sam/g5logs/proof_ledger/wt/Userspace/proof_inputs/extra_rows.tsv'):
        p=l.rstrip('\n').split('\t')
        if p[0]=='GLEngine': rows.append((p[3],int(p[1],16),int(p[2])))
    out.write('name\tstock_addr\tsize\th7_addr\tstatic_class\ttrials\tidentical_trials\tfaulted_both\tdifferences\n')
    for name,s,sz in rows:
        c=cmp_.get(name)
        if not c or not c[2].startswith(('identical','normalised')) or c[3]=='-':
            out.write('%s\t%x\t%d\t-\t%s\t0\t0\t0\tno h7 location (no static match): not run\n'%(name,s,sz,c[2] if c else '?')); continue
        if sz<8:
            out.write('%s\t%x\t%d\t%x\t%s\t0\t0\t0\tsingle word: a position-free site match, execution not informative (exit target is another function by construction): static compare only\n'%(name,s,sz,int(c[3],16),c[2])); continue
        sites=[int(c[3],16)]
        if name.startswith('unsym_'):
            ins=[SD[sidx[a]] for a in range(s,s+sz,4)]; pat=[hnorm(m,a) for _,m,a in ins]; n=len(pat)
            sites=[HD[ci][0] for ci in HIDX.get(pat[0],[]) if HN[ci:ci+n]==pat][:12] or sites
        best=None
        for h in sites:
            same=0; fl=0; diffs=set(); lay=0
            for t in range(N):
                ss=run(STK,s,s+sz,1000+t); hh=run(H7,h,h+sz,1000+t); d=compare(ss,hh)
                if ss['imgread'] or hh['imgread']:
                    lay+=1
                    if d: diffs.add('LAYOUT-DEP:'+d[0].split(' ')[0]); continue
                if not d: same+=1
                else: diffs.update(d)
                if ss['kind']=='fault' and hh['kind']=='fault': fl+=1
            sc=(same+lay-len([x for x in diffs if x.startswith('LAYOUT')]) if False else same,)
            if best is None or same>best[0]: best=(same,fl,diffs,lay,h)
        same,fl,diffs,lay,h=best
        c=list(c); c[2]=c[2]+' (%d candidate sites tried, best chosen)'%len(sites)
        out.write('%s\t%x\t%d\t%x\t%s\t%d\t%d\t%d\t%s\n'%(name,s,sz,h,c[2],N,same,fl,(','.join(sorted(diffs)))+(' [trials reading image data/text: %d]'%lay if lay else '')))
        out.flush()
