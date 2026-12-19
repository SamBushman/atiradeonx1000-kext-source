import sys,collections,bisect
sys.path.insert(0,'isd')
import machoutil
from capstone import Cs,CS_ARCH_PPC,CS_MODE_32,CS_MODE_BIG_ENDIAN
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN); md.skipdata=True
ST={'GLEngine':'gleng_GLEngine','GLDriver':'gld_ATIRadeonX1000GLDriver','libGLProgrammability':'libGLProgrammability.dylib','GA':'ga_ATIRadeonX1000GA','VA':'va_ATIRadeonX1000VADriver'}
rows=[l.rstrip('\n').split('\t') for l in open('tailscan_out.tsv')][1:]
want=collections.defaultdict(list)
for r in rows:
    if len(r)>=8 and r[6]=='OWNED-open' and r[4]=='b': want[r[0]].append(r)
led=collections.defaultdict(list)
for l in open('wt/Userspace/PROOF_LEDGER.tsv'):
    p=l.rstrip('\n').split('\t')
    if p[0]=='#corpus' or len(p)<16: continue
    try: led[p[0]].append((int(p[2],16),int(p[3]),p[1],p[5]))
    except: pass
res=[]; cnt=collections.Counter()
for c,W in want.items():
    m=machoutil.load('stock_dir/'+ST[c]); t=[s for s in m.secs if s['name']=='__text'][0]
    # all branch sources to each target
    code=m.read(t['addr'],t['size']); callers=collections.defaultdict(set)
    L=sorted(led[c]); starts=[x[0] for x in L]
    def fnof(a):
        i=bisect.bisect_right(starts,a)-1
        return L[i][2] if i>=0 else '?'
    for i in md.disasm(code,t['addr']):
        if i.mnemonic in('bl','b','bla') and i.op_str.startswith('0x'):
            try: tg=int(i.op_str,16)
            except: continue
            callers[tg].add((fnof(i.address),i.mnemonic))
    import struct
    dref=collections.Counter()
    for sc in m.secs:
        if sc['name'] in ('__text',) or sc['size']<4 or sc['seg'] in ('__TEXT',) and sc['name'] not in ('__const','__literal4'): continue
        try: d=m.read(sc['addr'],sc['size'])
        except Exception: continue
        for k in range(0,len(d)-3,4): dref[struct.unpack('>I',d[k:k+4])[0]]+=1
    for r in W:
        T=int(r[5],16); row=r[1]; own=r[7].rsplit(' ',1)[0]
        ent=next((x for x in L if x[2]==own),None)
        isentry= ent is not None and ent[0]==T
        others={f for f,mn in callers.get(T,()) if f!=row}
        if dref.get(T,0): others.add('<data-ptr x%d>'%dref[T])
        if not isentry: cls='mid-function' + ('-with-other-callers' if others else '-NO-other-caller')
        elif others: cls='a-entry-with-other-callers'
        else: cls='b-entry-no-other-caller'
        cnt[(c,cls)]+=1
        res.append((c,row,r[2],r[5],own,cls,len(others),sorted(others)[:3]))
open('ownedopen_out.tsv','w').write('corpus\trow\trowaddr\ttarget\towner\tclass\tothercallers\tsample\n'+''.join('\t'.join(map(str,x))+'\n' for x in res))
for k,v in sorted(cnt.items()): print(k,v)
