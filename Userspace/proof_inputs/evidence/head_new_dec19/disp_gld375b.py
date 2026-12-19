import sys,re,bisect
sys.path.insert(0,'/home/sam/g5logs/proof_ledger/wt/Tools/userspace')
import machoutil, capstone
md=capstone.Cs(capstone.CS_ARCH_PPC, capstone.CS_MODE_32|capstone.CS_MODE_BIG_ENDIAN)
A=machoutil.load(sys.argv[1]); B=machoutil.load(sys.argv[2]); names=sys.argv[3:]
def syms(m): return sorted((s['value'],s['name']) for s in m.syms if s['sect']>0)
SA,SB=syms(A),syms(B)
def near(S,a):
    ks=[v for v,_ in S]; i=bisect.bisect_right(ks,a)-1; return (S[i][1],a-S[i][0]) if i>=0 else None
def sec(m,a):
    for x in m.secs:
        if x['addr']<=a<x['addr']+x['size']: return x['seg']+','+x['name']
def find(m,n):
    c=[s for s in m.syms if s['name'] in (n,'_'+n) and (s['type']&0xe)==0xe]; return c[0]['value'] if c else None
def body(m,a):
    fs=sorted({s['value'] for s in m.syms if (s['type']&0xe)==0xe and s['sect']>0}); i=fs.index(a); end=fs[i+1]
    return list(md.disasm(m.read(a,end-a),a))
def eas(ins):
    """absolute EAs from lis/addi/ori/lwz pairs (non-PIC)"""
    hi={}; out=[]
    for k,i in enumerate(ins):
        o=[x.strip() for x in i.op_str.split(',')]
        if i.mnemonic=='lis': hi[o[0]]=(int(o[1],0)&0xffff)<<16
        elif i.mnemonic in('addi',) and o[1] in hi:
            lo=int(o[2],0); lo=lo-0x10000 if lo>=0x8000 else lo; out.append((k,i.mnemonic,(hi[o[1]]+lo)&0xffffffff))
        elif i.mnemonic in('lwz','stw','lfs','lfd','lbz') and '(' in o[1]:
            d,r=o[1].rstrip(')').split('('); 
            if r in hi:
                d=int(d,0); d=d-0x10000 if d>=0x8000 else d; out.append((k,i.mnemonic,(hi[r]+d)&0xffffffff))
        if o and i.mnemonic not in('lis','addi','stw','stb','sth','cmpwi') and o[0] in hi and i.mnemonic not in ('mr',): hi.pop(o[0],None)
    return out
for n in names:
    a,b=find(A,n),find(B,n)
    if a is None or b is None: print(n,'NOT FOUND'); continue
    ia,ib=body(A,a),body(B,b)
    if len(ia)!=len(ib): print(n,'LEN',len(ia),len(ib)); continue
    # all non-EA-bearing instructions must be textually identical except branch targets
    ea,eb=eas(ia),eas(ib); eak={k for k,_,_ in ea}
    other=[(k,x.mnemonic,x.op_str,y.op_str) for k,(x,y) in enumerate(zip(ia,ib)) if (x.mnemonic!=y.mnemonic or x.op_str!=y.op_str) and k not in eak and not x.mnemonic.startswith('b')]
    bad=0; rows=[]
    for (k,m1,e1),(k2,m2,e2) in zip(ea,eb):
        if e1==e2: continue
        na,nb=near(SA,e1),near(SB,e2); s1,s2=sec(A,e1),sec(B,e2)
        same=(na==nb and s1==s2)
        try: ca,cb=A.read(e1,16),B.read(e2,16)
        except Exception: ca=cb=None
        if not same: bad+=1
        rows.append((k,m1,hex(e1),hex(e2),na,nb,s1,s2,same,ca==cb))
    print('==',n,'diff-EAs',len(rows),'EA-object mismatches',bad,'other differing insns',len(other),other[:2])
    for r in rows[:3]: print('   ',r)
