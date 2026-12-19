import re,sys,collections
name,imgdis,lo,hi,reg=sys.argv[1],sys.argv[2],int(sys.argv[3],16),int(sys.argv[4],16),sys.argv[5]
sys.argv=['x',imgdis,'/dev/null',imgdis,'/dev/null']
src=open('/home/sam/g5logs/g181/wt_fix/Tools/userspace/argreg_livein_diff.py').read().split("led = ledger")[0]
exec(src)
I=Img(imgdis); I.funcs[lo]=hi
bit=[b for b in range(21) if rname(b)==reg][0]
par={lo:None}; q=collections.deque([lo]); hit=None
while q:
    a=q.popleft(); u,d,k=I.sem[a]
    if u>>bit&1: hit=a; break
    if d>>bit&1: continue
    base,t=I.branches(a)
    if base in('blr','bctr'): continue
    nxt=[]
    if t is not None and lo<=t<hi: nxt.append(t)
    if not (base=='b' and t is not None): nxt.append(a+4)
    for n in nxt:
        if n not in par and n in I.ins and lo<=n<hi: par[n]=a; q.append(n)
if hit is None: print(name,reg,'no path'); sys.exit()
path=[]; x=hit
while x is not None: path.append(x); x=par[x]
path.reverse()
print('==',name,reg,'first unwritten read at %x: %s %s'%(hit,*I.ins[hit]))
prev=None
for a in path:
    op,ar=I.ins[a]
    if prev is not None and a!=prev+4: print('   (jump %x -> %x)'%(prev,a))
    if op.startswith(('b','cmp','fcmp','cror','crand','crnor','cr','lbz','lwz','lha','lhz','lfs','lfd','fmr','mtspr','bctr','bl')) and not op.startswith('bl') or True:
        pass
    prev=a
# print compact: all instructions of the shortest path, limited
for a in path: print('   %x\t%s\t%s'%(a,*I.ins[a]))
