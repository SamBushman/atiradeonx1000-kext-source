import re,sys,glob
dis=open('initstatic_stock_full.dis (stock gld_stock.dis 0x115fa0..0x11e6e8, extracted on the G5)').read().split('\n')
# stock: pc-of-bcl+4 = 0x115fa8 is r31; target = r31 + (H<<16) + sext(L)
ins=[]
for l in dis:
    m=re.match(r'([0-9a-f]{8})\t(\S+)\t?(.*)',l)
    if m: ins.append((int(m.group(1),16),m.group(2),m.group(3)))
seq=[];nbl=0
for i,(a,op,args) in enumerate(ins):
    if op=='bl' and args.startswith('0x2748'):
        nbl+=1
        # look back for addis r3,r31,H ; addi r3,r3,L
        H=L=None
        for j in range(i-1,max(i-6,0),-1):
            o,ar=ins[j][1],ins[j][2]
            m=re.match(r'r3,r3,0x([0-9a-f]+)',ar)
            if o=='addi' and m and L is None: L=int(m.group(1),16); 
            m=re.match(r'r3,r31,0x([0-9a-f]+)',ar)
            if o=='addis' and m and H is None: H=int(m.group(1),16)
        if H is None or L is None: print('unparsed bl at %x'%a,file=sys.stderr); seq.append((a,None)); continue
        if L>=0x8000: L-=0x10000
        seq.append((a,0x115fa8+(H<<16)+L))
print('stock bl 0x2748 sites',nbl,file=sys.stderr)
# name map from rebuilt corpus: '/* name @ 0xADDR (n bytes) */'
nm={}
for f in glob.glob('/var/home/sam/atiradeonx1000-kext-source/Userspace/ATIRadeonX1000GLDriver/ppc/part_*.c'):
    for m in re.finditer(r'/\* (\S+) @ 0x([0-9a-f]+) \(',open(f).read()): nm[int(m.group(2),16)]=m.group(1)
stock=[nm.get(t,'?%x'%t) if t else '?' for a,t in seq]
# rebuilt: order of atexit( X ) calls in part_036 Compiler__initStaticLocals
src=open('/var/home/sam/atiradeonx1000-kext-source/Userspace/ATIRadeonX1000GLDriver/ppc/part_036.c').read()
i=src.index('int Compiler__initStaticLocals()'); j=src.index('\n}\n',i)
body=src[i:j]
reb=re.findall(r'\batexit\(\s*(\w+)\s*\)',body)
print('stock sites',len(stock),'rebuilt atexit calls',len(reb))
print('first 5 stock',stock[:5]); print('first 5 reb',reb[:5])
same=[a==b for a,b in zip(stock,reb)]
print('positionwise equal',sum(same),'of',min(len(stock),len(reb)))
import difflib
sm=difflib.SequenceMatcher(None,stock,reb,autojunk=False)
for tag,a1,a2,b1,b2 in sm.get_opcodes():
    if tag!='equal': print(tag,'stock',stock[a1:a2],'reb',reb[b1:b2])
print('same set',sorted(stock)==sorted(reb))
open('stock_order.txt','w').write('\n'.join(stock)+'\n'); open('rebuilt_order.txt','w').write('\n'.join(reb)+'\n')
