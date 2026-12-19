import sys; sys.path.insert(0,'/home/sam/atiradeonx1000-kext-source/Tools/userspace')
import machoutil, struct, collections
A=machoutil.load('/home/sam/g5logs/g181/imgs/new_gld.img'); B=machoutil.load('/home/sam/g5logs/g181/imgs/new2_gld.img')
names=[l.split('\t')[0] for l in open('/home/sam/g5logs/g181/d_gld_3xx2_vs_d8246b31.tsv') if '\tSTREAM\t' in l]
def ext(m):
    s=sorted((x['value'],x['name']) for x in m.syms if x['value']); d={}
    for i,(a,n) in enumerate(s):
        if n not in d: d[n]=(a,(s[i+1][0] if i+1<len(s) else a))
    return d
EA=ext(A); EB=ext(B)
for n in names:
    k=n if n in EA else '_'+n
    if k not in EA or k not in EB: print(n,'NOSYM'); continue
    (a0,a1),(b0,b1)=EA[k],EB[k]
    if a1-a0!=b1-b0: print(n,'SIZE'); continue
    wa=struct.unpack('>%dI'%((a1-a0)//4),A.read(a0,a1-a0)); wb=struct.unpack('>%dI'%((b1-b0)//4),B.read(b0,b1-b0))
    c=collections.Counter(); bad=0
    for x,y in zip(wa,wb):
        if x==y: continue
        if (x>>16)==(y>>16) and abs((x&0xffff)-(y&0xffff)) in (0x10,): c['imm16-0x10']+=1
        elif (x>>16)==(y>>16) and False: pass
        else: bad+=1; 
    print(n,'words',len(wa),'diff',sum(c.values())+bad,dict(c),'OTHER',bad)
