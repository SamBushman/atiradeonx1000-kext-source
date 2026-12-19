# helpers copied from H's ~/g5logs/proof_ledger/t13/disp_f360b.py + disp_verify2.py (Dec 19); A = reb/glprog_355b.dylib, B = reb/glprog_f360.dylib
import sys, struct
sys.path.insert(0,'/home/sam/wt_perf_p2/Tools/userspace')
import machoutil, capstone
from capstone import *
A=machoutil.load('/home/sam/g5logs/proof_ledger/reb/glprog_355b.dylib'); B=machoutil.load('/home/sam/g5logs/proof_ledger/reb/glprog_f360.dylib')
md=Cs(CS_ARCH_PPC, CS_MODE_32|CS_MODE_BIG_ENDIAN)
def sym(m,n):
    c=[s for s in m.syms if s['name'] in (n,'_'+n) and (s['type']&0xe)==0xe]
    return c
def funcs(m):
    t=sorted(s['value'] for s in m.syms if (s['type']&0xe)==0xe and s['sect']>0)
    return t
def body(m,s):
    fs=sorted(set(funcs(m)))
    i=fs.index(s['value']); end=fs[i+1] if i+1<len(fs) else s['value']+0x400
    return s['value'], m.read(s['value'], end-s['value'])
def secname(m,a):
    for x in m.secs:
        if x['addr']<=a<x['addr']+x['size']: return x['seg']+','+x['name'],a-x['addr']
    return None,a
def dsyms(m):
    return sorted((s['value'],s['name']) for s in m.syms if s['sect']>0)
import bisect
def near(m,ds,a):
    ks=[v for v,_ in ds]; i=bisect.bisect_right(ks,a)-1
    return (ds[i][1],a-ds[i][0]) if i>=0 else None
def trace(m,name):
    cand=[s for s in m.syms if s['name'] in (name,'_'+name,'__'+name) and (s['type']&0xe)==0xe]
    if not cand: return None
    base,code=body(m,cand[0]); ds=dsyms(m)
    ins=list(md.disasm(code,base)); regs={}; out=[]; pic=0
    for k,i in enumerate(ins):
        o=i.op_str.replace(' ','').split(',')
        mn=i.mnemonic
        killreg=o[0] if (o and o[0] in regs and mn not in ('addis','addi','la','mflr') and not mn.startswith(('st','cmp','b','mt'))) else None
        killold=regs.get(killreg) if killreg else None
        if mn in ('bl','bdnzl','bcl'):
            try:
                nx=int(i.op_str.split(',')[-1],0)
                if nx==i.address+4: pic=nx
            except Exception: pass
        elif mn=='mflr' and 'pic' in dir() and pic:
            regs[o[0]]=pic
        elif mn=='addis' and o[1] in regs and o[1]!='r0':
            regs[o[0]]=(regs[o[1]]+(int(o[2],0)<<16))&0xffffffff; 
        elif mn=='addis' and o[1]=='0':
            regs[o[0]]=(int(o[2],0)<<16)&0xffffffff
        elif mn in('addi','la') and len(o)==3 and o[1] in regs:
            regs[o[0]]=(regs[o[1]]+ (int(o[2],0) if int(o[2],0)<0x8000 else int(o[2],0)-0x10000))&0xffffffff
            out.append((k,mn,i.op_str,regs[o[0]]))
        if mn in('lwz','lbz','lhz','lfs','lfd','stw','stb','sth','stfs','stfd','lha') and '(' in o[1]:
            d,r=o[1].rstrip(')').split('('); d=int(d,0)
            if r in regs:
                ea=(regs[r]+d)&0xffffffff; out.append((k,mn,i.op_str,ea))
                if mn=='lwz':
                    sn=secname(m,ea)[0]
                    if sn and 'nl_symbol_ptr' in sn:
                        try:
                            w=struct.unpack('>I',m.read(ea,4))[0]
                            if w: regs[o[0]]=w
                        except Exception: pass
        if killreg and regs.get(killreg)==killold: regs.pop(killreg,None)
    return base,ins,out

import sys,struct,bisect
sys.path.insert(0,'/home/sam/wt_perf_p2/Tools/userspace')
dsa,dsb=dsyms(A),dsyms(B)
def cstr(m,ea,n=240):
    try: b=m.read(ea-200,200+n)
    except Exception: return None
    pre=b[:200]; j=pre.rfind(b'\0'); st=j+1 if j>=0 else 0
    post=b[200:]; i=post.find(b'\0'); en=200+(i if i>=0 else n)
    return (b[st:en], 200-st)
def norm_word(m,ds,w):
    if w==0: return 0
    s=secname(m,w)
    if s[0] is None: return w
    nb=near(m,ds,w); return ('S',nb[0],nb[1]) if nb else w
def words(m,ds,ea,n=8):
    try: b=m.read(ea,4*n)
    except Exception: return None
    return [norm_word(m,ds,struct.unpack('>I',b[i:i+4])[0]) for i in range(0,4*n,4)]
