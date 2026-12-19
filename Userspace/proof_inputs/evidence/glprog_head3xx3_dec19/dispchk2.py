import sys; sys.path.insert(0,'/home/sam/atiradeonx1000-kext-source/Tools/userspace')
import machoutil, struct, collections
A=machoutil.load(sys.argv[1]); B=machoutil.load(sys.argv[2])
def ext(m):
    s=sorted((x['value'],x['name']) for x in m.syms if x['value']); d={}
    for i,(a,n) in enumerate(s):
        if n not in d: d[n]=(a,(s[i+1][0] if i+1<len(s) else a))
    return d
EA=ext(A); EB=ext(B)
same=0; out=[]
for n,(a0,a1) in EA.items():
    if n not in EB: out.append((n,'MISSING-IN-B')); continue
    b0,b1=EB[n]
    if a1-a0!=b1-b0: out.append((n,'SIZE %d->%d'%(a1-a0,b1-b0))); continue
    try:
        ra=A.read(a0,a1-a0); rb=B.read(b0,b1-b0)
        wa=struct.unpack('>%dI'%(len(ra)//4),ra[:len(ra)//4*4]); wb=struct.unpack('>%dI'%(len(rb)//4),rb[:len(rb)//4*4])
    except Exception: out.append((n,'UNREADABLE')); continue
    if len(wa)!=len(wb): out.append((n,'SIZE-READ')); continue
    nd=0; imm=0; bad=[]; delta=collections.Counter()
    for i,(x,y) in enumerate(zip(wa,wb)):
        if x==y: continue
        nd+=1
        if (x>>16)==(y>>16): imm+=1; delta[((y&0xffff)-(x&0xffff))&0xffff]+=1
        else: bad.append(i)
    if nd==0: same+=1
    else: out.append((n,'imm16-only' if not bad else 'OTHER', nd, imm, len(bad), dict(delta.most_common(3)), bad[:4]))
print('identical',same,'differing',len(out))
for o in out:
    if o[1]!='imm16-only': print(o)
print('imm16-only',sum(1 for o in out if o[1]=='imm16-only'))
dd=collections.Counter()
for o in out:
    if o[1]=='imm16-only':
        for k in o[5]: dd[k]+=1
print(dd.most_common(6))
