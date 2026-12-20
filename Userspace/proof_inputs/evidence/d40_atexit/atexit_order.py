#!/usr/bin/env python3
"""Static registration-order check (#332/#334 method, re-run on head3xx7): the 253 function-static destructor registrations of stock Compiler__initStaticLocals
(`bl 0x2748` = crt3 atexit, argument = r31(0x115fa8)+addis+addi) vs the head3xx7 rebuilt (`bl _gld_atexit_shim`, argument lis/addi absolute), both mapped to ledger rows."""
import re,collections,sys
sys.path.insert(0,'/home/sam/g5logs/g181/h7');import disp_resolve as D
B='/home/sam/g5logs/g181/h7/'
dis={}
for l in open('/home/sam/g5logs/final_eval/fnfuzz/stock_gld.dis',errors='replace'):
    m=re.match(r'([0-9a-f]{8})\t(\S+)\t?(.*)',l)
    if m: dis[int(m.group(1),16)]=(m.group(2),m.group(3).split(';')[0].strip())
stock_addr={}
for l in open('/home/sam/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv'):
    p=l.rstrip('\n').split('\t')
    if p[0]=='GLDriver':
        try: stock_addr[int(p[2],16)]=p[1]
        except: pass
seqS=[]
for a in sorted(dis):
    if 0x115fa0<=a<0x11e6e8 and dis[a][0]=='bl' and int(dis[a][1],16)==0x2748:
        H=L=None
        for j in range(a-4,a-24,-4):
            o,ar=dis[j]
            m=re.match(r'r3,r3,0x([0-9a-f]+)$',ar)
            if o=='addi' and m and L is None: L=int(m.group(1),16)
            m=re.match(r'r3,r31,0x([0-9a-f]+)$',ar)
            if o=='addis' and m and H is None: H=int(m.group(1),16)
        if L>=0x8000: L-=0x10000
        t=(0x115fa8+(H<<16)+L)&0xffffffff
        seqS.append(stock_addr.get(t,'?%x'%t))
dn={}
for l in open(B+'ifd/ifd_gld_new.dis',errors='replace'):
    m=re.match(r'([0-9a-f]{8})\t(\S+)\t?(.*)',l)
    if m: dn[int(m.group(1),16)]=(m.group(2),m.group(3).split(';')[0].strip())
ex={};
for l in open(B+'objmap/final_gld.tsv').read().split('\n')[1:]:
    f=l.split('\t')
    if len(f)>3 and f[3].startswith('0x'): ex[int(f[3],16)]=f[0]
nm={x[1]:x[0] for x in D.load_nm(B+'dp/nm_gld_new.txt')}
seqR=[]
for a in range(0x129bc8,0x129bc8+39860,4):
    if dn.get(a,('',''))[0]=='bl' and dn[a][1].startswith('_gld_atexit_shim'):
        t=n=None
        for j in range(a-4,a-24,-4):
            o,ar=dn.get(j,('',''))
            m=re.match(r'r3,r3,(\S+)$',ar)
            if o=='addi' and m and n is None: n=m.group(1)
            m=re.match(r'r3,0x([0-9a-f]+)$',ar)
            if o=='lis' and m and t is None: t=int(m.group(1),16)
        L=int(n,16) if n.startswith('0x') else nm[n]
        L=L-0x10000 if L>=0x8000 else L
        addr=((t<<16)+L)&0xffffffff
        seqR.append(ex.get(addr) or '?%x'%addr)
S,R=seqS,seqR
print('stock registrations',len(S),'head3xx7 registrations',len(R))
print('position-wise equal',sum(1 for a,b in zip(S,R) if a==b),'of',min(len(S),len(R)),'| identical sequences:',S==R)
print('first mismatches',[(i,a,b) for i,(a,b) in enumerate(zip(S,R)) if a!=b][:6])
C1=R[:100]+R[101:];C2=R[:];C2[10],C2[11]=C2[11],C2[10];C3=R[:-1]+['gld_bogus']
print('control remove-one: sequences equal' if S==C1 else 'control remove-one: detected (differs)')
print('control swap-two: sequences equal' if S==C2 else 'control swap-two: detected (differs)')
print('control wrong-last: sequences equal' if S==C3 else 'control wrong-last: detected (differs)')
open(B+'objmap/atexit/stock_order_gld.txt','w').write('\n'.join(S)+'\n');open(B+'objmap/atexit/h7_order_gld.txt','w').write('\n'.join(R)+'\n')
