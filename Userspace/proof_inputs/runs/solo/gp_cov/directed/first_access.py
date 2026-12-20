import sys,os,struct,re
sys.path.insert(0,'Tools/userspace')
import machoutil
img=machoutil.load('/home/sam/Documents/ATI-X1900-Decomp/tiger-hd-pull/libGLProgrammability.dylib')
I='Userspace/evidence_solo_dec15/inproc/'
LD={32:'lwz',34:'lbz',40:'lhz',42:'lha',33:'lwzu',35:'lbzu',36:'stw',38:'stb',44:'sth',37:'stwu',48:'lfs',50:'lfd',52:'stfs',54:'stfd'}
out=[]
for k in ('rz','ctx','imp'):
    led={l.split('\t')[1]:l.rstrip('\n').split('\t') for l in open('../gp/real_%s.tsv'%k) if not l.startswith('#')}
    for l in open(I+'glprogb7_%s_always_signal.txt'%k):
        n=l.split('\t')[0]; sig=l.split('\t',1)[1].strip()
        r=led.get(n)
        if not r: out.append((k,n,sig,'?','no ledger row'));continue
        ad=int(r[2],16); sz=int(r[4]); args=r[5]
        ws=struct.unpack('>%dI'%(min(sz,400)//4),img.read(ad,min(sz,400)//4*4))
        kind={}  # reg -> origin
        for i in range(3,11): kind[i]='arg%d'%(i-3)
        res=None
        for i,w in enumerate(ws):
            op=w>>26; rt=(w>>21)&31; ra=(w>>16)&31; d=w&0xffff; d=d-0x10000 if d&0x8000 else d
            pc=ad+4*i
            if op in LD:
                base=kind.get(ra,'?') if ra else 'zero'
                res=(pc,LD[op],ra,d,base); break
            if op==15: kind[rt]='lis' if ra==0 else kind.get(ra,'?')+'+hi'
            elif op==14: kind[rt]=kind.get(ra,'?') if ra else 'imm'
            elif op==31 and ((w>>1)&0x3ff)==339 and (((w>>16)&0x3ff)==8): kind[rt]='lr'
            elif op==31 and ((w>>1)&0x3ff)==444: kind[ra]=kind.get(rt,'?')  # or (mr)
            elif op in (16,18): 
                if (w&1) : res=(pc,'call/branch-with-link',0,0,'?'); break
        out.append((k,n,sig,args,'%s'%(('%x %s r%d%+d base=%s'%res) if res else 'none in 100 words')))
for o in out: print('\t'.join(o))
