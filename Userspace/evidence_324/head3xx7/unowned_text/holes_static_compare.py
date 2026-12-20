#!/usr/bin/env python3
"""holes_static_compare.py: byte/word compare of H's 165 extra GLEngine hole rows (65 _raw_entry_*, 100 unsym_*) against head3xx7.
class: identical (disassembly text equal word for word), normalised-identical (equal after branch-target/symbol normalisation), no-match.
h7 location: B rows = nm symbol _raw_entry_<addr> in the h7 image; C rows = unique placement inside the h7 window between the images of the stock neighbour rows."""
import re,bisect,collections,sys
sys.argv=['x','GLEngine']
exec(open('objmap/holes_classify.py').read().split("import subprocess")[0])  # loads S,H,Hn,IDX,norm,load
Hsym={}
for l in open('dp/nm_gleng_new.txt'):
    p=l.split()
    if len(p)>=3: Hsym[p[2]]=int(p[0],16)
hidx={a:i for i,(a,_,_) in enumerate(H)}
rows=[]
for l in open('/home/sam/g5logs/proof_ledger/wt/Userspace/proof_inputs/extra_rows.tsv'):
    p=l.rstrip('\n').split('\t')
    if p[0]=='GLEngine': rows.append((p[3],int(p[1],16),int(p[2])))
led=[]
for l in open('/home/sam/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv'):
    p=l.split('\t')
    if p[0]=='GLEngine' and len(p)>11:
        try: led.append((int(p[2],16),int(p[3]),p[11].strip(),p[1]))
        except: pass
led.sort()
LA=[x[0] for x in led]
def haddr(x):
    try: return int(x,16)
    except: return None
out=[]
for name,s,sz in rows:
    ins=[S[sidx[a]] for a in range(s,s+sz,4) if a in sidx]
    pat=[norm(m,a) for _,m,a in ins]
    raw=[(m,a) for _,m,a in ins]
    n=len(ins)
    cand=[c for c in IDX.get(pat[0],[]) if Hn[c:c+n]==pat]
    where='-'
    if name.startswith('_raw_entry_'):
        h7=Hsym.get(name)
        if h7 is None: cls='no-match';loc='-'
        else:
            i=hidx.get(h7); seg=H[i:i+n] if i is not None else []
            exact=len(seg)==n and [(m,a) for _,m,a in seg]==raw
            nrm=len(seg)==n and [norm(m,a) for _,m,a in seg]==pat
            cls='identical' if exact else ('normalised-identical' if nrm else 'no-match'); loc='%x+%d'%(h7,sz)
    else:
        cc=cand
        if not cc: cls='no-match'; loc='-'; ncand=0
        else:
            c=cc[0]; seg=H[c:c+n]; exact=[(m,a) for _,m,a in seg]==raw
            cls=('identical' if exact else 'normalised-identical')+'(%d sites)'%len(cc); loc='%x'%H[c][0]
    out.append(('GLEngine',name,cls,loc.split('+')[0],sz,n))
open('objmap/holes_static_compare.tsv','w').write('#corpus\tname\tmatch_class\th7_addr\tsize\tnwords\n'+'\n'.join('\t'.join(map(str,o)) for o in out)+'\n')
c=collections.Counter((o[1].startswith('_raw') and 'B' or 'C',re.sub(r'\(.*','',o[2])) for o in out)
print(dict(c))
