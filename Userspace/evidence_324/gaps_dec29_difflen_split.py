#!/usr/bin/env python3
"""G Dec 29: split the DIFF-LEN static class for GLDriver NOT-ESTABLISHED rows. Uses proof_static (stock/head Img, norm, resolve) unchanged; extra step: ALL nops (not only trailing) are removed from both bodies and internal branch targets are re-indexed to the nop-free instruction numbering before comparing norm() keys.
usage: gaps_dec29_difflen_split.py  (paths hard-coded to the G worktree/ledger worktree; no arguments)"""
import sys,collections,bisect
sys.path.insert(0,'/home/sam/g5logs/proof_ledger/wt/Tools/userspace')
import proof_static as ps
NOP=ps.NOP
PL='/home/sam/g5logs/proof_ledger/wt/Userspace/'
st=[l.rstrip('\n').split('\t') for l in open(PL+'proof_inputs/static/GLDriver.tsv') if not l.startswith('#')]
st=[q for q in st if q[0]=='GLDriver']
S=ps.Img('/home/sam/g5logs/proof_ledger/stock_dir/gld_ATIRadeonX1000GLDriver'); H=ps.Img('/home/sam/g5logs/g181/emu/gld/h7_gld')
nm=ps.load_nm('/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/void_scan_dec29/nm/GLDriver.nm')
htext=H.text[0]; hlo,hhi=htext['addr'],htext['addr']+htext['size']
addrs=sorted({x[0] for x in nm if hlo<=x[0]<hhi}); nxt={addrs[i]:(addrs[i+1] if i+1<len(addrs) else hhi) for i in range(len(addrs))}
hfun={}
for ad,ty,name in nm:
    if ty in('t','T') and hlo<=ad<hhi: hfun.setdefault(name,ad)
H.set_funcs([(ad,nxt[ad],n) for n,ad in hfun.items()])
S.set_funcs([(int(q[2],16),int(q[2],16)+int(q[3]),q[1]) for q in st])
def nopfree_key(ws,start,img):
    """norm key list of the body with every nop removed; internal branch targets re-indexed"""
    keep=[i for i,w in enumerate(ws) if w!=NOP]
    newidx={}; k=0
    for i in range(len(ws)):
        newidx[i]=k
        if ws[i]!=NOP: k+=1
    end=start+4*len(ws); out=[]
    for n,i in enumerate(keep):
        w=ws[i]; pc=start+4*i; br=ps.decode_branch(w,pc)
        if br is None: out.append(w); continue
        kind,tgt,lk=br
        if start<=tgt<end and not lk:
            out.append((kind,'in',newidx[(tgt-start)//4],w&0xffff0003 if kind=='bc' else w&0xfc000003)); continue
        r=img.resolve(tgt)
        if r is None: out.append(('unresolved',tgt,n)); continue
        out.append((kind,r[0],r[1],w&0xffff0003 if kind=='bc' else w&0xfc000003))
    return out
ne={}
for l in open(PL+'PROOF_LEDGER.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[0]=='GLDriver' and q[5]=='NOT-ESTABLISHED': ne[q[1]]=q
c=collections.Counter(); res=[]
for q in st:
    if q[1] not in ne or q[7]!='DIFF-LEN': continue
    sa,ss,ha,hs=int(q[2],16),int(q[3]),int(q[4],16),int(q[5])
    sw=S.words(sa,ss); hw=H.words(ha,hs)
    if sw is None or hw is None: c['no-bytes']+=1; res.append((q[1],'no-bytes',0,0)); continue
    ka=nopfree_key(list(sw),sa,S); kb=nopfree_key(list(hw),ha,H)
    if len(ka)==len(kb):
        diffs=[i for i,(x,y) in enumerate(zip(ka,kb)) if x!=y or (isinstance(x,tuple) and x[0]=='unresolved')]
        if not diffs: cls='NOP-ONLY'
        else: cls='SAME-LEN-AFTER-NOPS(%s diffs)'%('1-4' if len(diffs)<=4 else '5+')
    else:
        d=abs(len(ka)-len(kb)); cls='LEN-DIFF-AFTER-NOPS(%s)'%('1-2' if d<=2 else '3-8' if d<=8 else '>8')
    c[cls]+=1; res.append((q[1],cls,len(ka),len(kb)))
print('GLDriver NOT-ESTABLISHED DIFF-LEN rows:',sum(c.values()))
for k,v in sorted(c.items(),key=lambda x:-x[1]): print('%5d %s'%(v,k))
open('/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/gaps_dec29_difflen_rows.tsv','w').write(''.join('%s\t%s\t%d\t%d\n'%r for r in res))
