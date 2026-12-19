import sys,collections,bisect
sys.path.insert(0,'isd')
import machoutil
from capstone import Cs,CS_ARCH_PPC,CS_MODE_32,CS_MODE_BIG_ENDIAN
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN); md.skipdata=True
ST={'GLEngine':'gleng_GLEngine','GLDriver':'gld_ATIRadeonX1000GLDriver','libGLProgrammability':'libGLProgrammability.dylib','GA':'ga_ATIRadeonX1000GA','VA':'va_ATIRadeonX1000VADriver','libGL':'libGL.dylib'}
CL=('PROVEN','VERIFIED','DOCUMENTED','INTEGRATION')
rows=collections.defaultdict(list)
for l in open('wt/Userspace/PROOF_LEDGER.tsv'):
    p=l.rstrip('\n').split('\t')
    if p[0]=='#corpus' or len(p)<16: continue
    try: rows[p[0]].append((int(p[2],16),int(p[3]),p[1],p[5]))
    except: pass
true={}
AUD={}
for l in open('wt/Userspace/proof_inputs/extent_audit_dec19.tsv'):
    p=l.rstrip('\n').split('\t')
    try: AUD[(p[0],int(p[2],16))]=(int(p[3]),int(p[4]),p[5])
    except: pass
for l in open('wt/Userspace/proof_inputs/extent_check.tsv'):
    p=l.rstrip('\n').split('\t')
    try: true[(p[0],int(p[1],16))]=int(p[3])
    except: pass
out=[]; cnt=collections.Counter()
for c,L in rows.items():
    p='stock_dir/'+ST[c]
    try: m=machoutil.load(p)
    except Exception as e: print('skip',c,e); continue
    L.sort(); starts=[x[0] for x in L]
    def _e(i):
        a_=L[i][0]; au=AUD.get((c,a_))
        if au and au[2]=='TRUNCATED': return au[1]
        return min(L[i][1],(L[i+1][0]-a_) if i+1<len(L) and L[i+1][0]>a_ else 1<<30)
    EXT=[_e(i) for i in range(len(L))]
    _unused=[min(max(L[i][1],true.get((c,L[i][0]),0)), (L[i+1][0]-L[i][0]) if i+1<len(L) and L[i+1][0]>L[i][0] else 1<<30) for i in range(len(L))]
    def owner(t):
        i=bisect.bisect_right(starts,t)-1
        if i>=0 and L[i][0]<=t<L[i][0]+EXT[i]: return L[i]
        return None
    for a,s,n,st in L:
        if not st.startswith(CL): continue
        cnt[(c,'closed')]+=1
        _i=starts.index(a); sz=EXT[_i]; end=a+sz
        try: code=m.read(a,sz)
        except Exception: cnt[(c,'unreadable')]+=1; continue
        ins=[i for i in md.disasm(code,a) if i.mnemonic!='.long']
        tgts=set()
        for i in ins:
            if i.mnemonic in('b','ba') or (i.mnemonic.startswith('b') and i.mnemonic not in('bl','bla','blr','blrl','bctr','bctrl','bdnzl','bcl') and i.op_str.split(',')[-1].strip().startswith('0x')):
                try: t=int(i.op_str.split(',')[-1].strip(),16)
                except: continue
                if not(a<=t<end): tgts.add((i.mnemonic=='b',t))
        for uncond,t in sorted(tgts):
            o=owner(t)
            kind=('OWNED-closed' if o and o[3].startswith(CL) else 'OWNED-open' if o else 'UNOWNED')
            cnt[(c,kind,'tail' if uncond else 'cond')]+=1
            out.append((c,n,hex(a),sz,'b' if uncond else 'bc',hex(t),kind,(o[2]+' '+o[3]) if o else ''))
        last=ins[-1] if ins else None
        if last and last.mnemonic not in('blr','b','bctr','trap','tw','twi','ba'):
            nb=m.read(end,16); pad=all(w in(b'\0\0\0\0',b'\x60\0\0\0') for w in [nb[k:k+4] for k in range(0,16,4)]); o=owner(end)
            if pad: cnt[(c,'FALLTHROUGH-into-padding')]+=1; continue
            cnt[(c,'FALLTHROUGH', 'owned' if o else 'unowned')]+=1
            out.append((c,n,hex(a),sz,'fallthrough:'+last.mnemonic,hex(end),'OWNED' if o else 'UNOWNED',(o[2]+' '+o[3]) if o else ''))
open('tailscan_out.tsv','w').write('corpus\trow\taddr\tsize\tkind\ttarget\tclass\towner\n'+''.join('\t'.join(map(str,x))+'\n' for x in out))
for k,v in sorted(cnt.items(),key=str): print(k,v)
