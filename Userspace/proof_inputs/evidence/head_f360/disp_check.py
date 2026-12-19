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
names=['_CPPpragma','_eval','yy_get_next_buffer','__ZN13TParseContext18addConstMatrixNodeEiP12TIntermTypedi','__Z18yy_get_next_bufferv']
for n in sys.argv[1:]:
    ta=trace(A,n); tb=trace(B,n)
    if not ta or not tb: print(n,'NOT FOUND'); continue
    (ba,ia,oa),(bb,ib,ob)=ta,tb
    print('==',n,'insns',len(ia),len(ib),'base',hex(ba),hex(bb))
    diffs=[(x.mnemonic,x.op_str,y.op_str) for x,y in zip(ia,ib) if x.mnemonic!=y.mnemonic or x.op_str!=y.op_str]
    # compare each non-branch diff
    print(' differing instrs (mnemonic/operands):',len(diffs))
    dsa,dsb=dsyms(A),dsyms(B)
    bad=0
    for (k1,m1,s1,ea1),(k2,m2,s2,ea2) in zip(oa,ob):
        na=near(A,dsa,ea1); nb=near(B,dsb,ea2); sa=secname(A,ea1); sb=secname(B,ea2)
        # content compare 16 bytes
        try: ca=A.read(ea1,16); cb=B.read(ea2,16)
        except Exception: ca=cb=None
        same = (na==nb) if na and nb else None
        flag='' if sa[0]==sb[0] and (sa[1]==sb[1] or True) else '  SECDIFF'
        print('  #%d %s %s  EA %08x [%s+%x] %s | %08x [%s+%x] %s | content %s'%(k1,m1,s1,ea1,sa[0],sa[1],na,ea2,sb[0],sb[1],nb,'EQ' if ca==cb else 'NE'))

def norm(m,ins,out,ds):
    eas={k:ea for k,_,_,ea in out}
    syms={}
    for s in m.syms:
        if s['sect']>0: syms.setdefault(s['value'],s['name'])
    res=[]
    for k,i in enumerate(ins):
        mn=i.mnemonic; o=i.op_str
        if mn in ('b','bl') :
            try: t=int(o,0); res.append((mn,'->',syms.get(t,hex(t)) if (t<ins[0].address or t>ins[-1].address) else 'INT+%d'%((t-ins[0].address)//4)))
            except: res.append((mn,o))
        elif mn=='addis' and ',r31,' in o.replace(' ','').replace(',r31',',r31,').replace(',,',','): res.append(('addis-pic',))
        elif k in eas: res.append((mn,'EA',eas[k]))
        elif mn.startswith('b'):
            res.append((mn,'brel'))
        else: res.append((mn,o))
    return res
print('\n#### normalised')
for n in sys.argv[1:]:
    ta=trace(A,n); tb=trace(B,n)
    if not ta or not tb: continue
    na=norm(A,ta[1],ta[2],None); nb=norm(B,tb[1],tb[2],None)
    nd=[(k,x,y) for k,(x,y) in enumerate(zip(na,nb)) if x!=y]
    print(n,'len',len(na),len(nb),'normalised diffs:',len(nd))
    for k,x,y in nd[:12]:
        if len(x)==3 and x[1]=='EA':
            sa=[s for s in A.syms if s['sect']>0 and s['value']<=x[2]]; sb=[s for s in B.syms if s['sect']>0 and s['value']<=y[2]]
            ea=max(sa,key=lambda s:s['value']); eb=max(sb,key=lambda s:s['value'])
            print('  #%d %s -> %s | %s+%x vs %s+%x | bytes %s vs %s'%(k,x,y,ea['name'],x[2]-ea['value'],eb['name'],y[2]-eb['value'],A.read(x[2],8).hex(),B.read(y[2],8).hex()))
        else: print('  #%d'%k,x,y)

print('\n#### EA object check')
dsa,dsb=dsyms(A),dsyms(B)
for n in sys.argv[1:]:
    ta=trace(A,n); tb=trace(B,n); bad=0; tot=0
    for (k1,m1,s1,e1),(k2,m2,s2,e2) in zip(ta[2],tb[2]):
        tot+=1
        sa=secname(A,e1); sb=secname(B,e2)
        na=near(A,dsa,e1); nb=near(B,dsb,e2)
        try: ca=A.read(e1,8); cb=B.read(e2,8)
        except Exception: ca=cb=b''
        ok=(sa==sb) and na==nb and ca==cb
        if not ok: bad+=1; print('  MISMATCH',n,k1,s1,'|',s2,hex(e1),hex(e2),sa,sb,na,nb,ca.hex(),cb.hex())
    print(n,'tracked EAs',tot,'mismatch',bad)
