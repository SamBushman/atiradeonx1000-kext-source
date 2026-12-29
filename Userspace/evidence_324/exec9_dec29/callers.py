import sys,struct,bisect,re
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
rows=[('_glViewport_Exec',0x15f6c,0x15520),('_glBlendFunc_Exec',0x1b5fc,0x1e250),('_glBlendEquationSeparateEXT_Exec',0x58430,0x618c0),('_glMapGrid1f_Exec',0x75750,0x84650),('_glMapGrid1d_Exec',0x75920,0x846f0),('_glMapGrid2f_Exec',0x75b58,0x847e0),('_glActiveStencilFace_Exec',0x9039c,0xa1790),('_glDisableVertexAttribARB_Exec',0xb0880,0xc7820),('_glGetVertexAttribPointervARB_Exec',0xb175c,0xc7f00)]
def names(nm):
    L=[]
    for l in open(nm):
        p=l.split()
        if len(p)>=3 and p[1] in 'tT': L.append((int(p[0],16),p[2]))
    return sorted(L)
for lab,path,col,nm in (('stock','/home/sam/g5logs/g181/emu/j137/GLEngine_stockcopy',1,'../void_scan_dec29/nm/GLEngine.nm'),('head','/home/sam/g5logs/g181/emu/j137/GLEngine_rebuilt',2,'../void_scan_dec29/nm/GLEngine.nm')):
    I=e.Img(path,0); T=[s for s in I.sects if s[0]=='__text'][0]; lo,sz=T[1],T[2]
    w=struct.unpack('>%dI'%(sz//4),bytes(I.mem[lo:lo+sz]))
    NM=[(a,n) for a,n in names(nm)] if lab=='head' else sorted((v,n) for n,t,v in I.syms if (t&0xe)==0xe)
    A=[a for a,n in NM]
    def fn(p):
        k=bisect.bisect_right(A,p)-1; return (NM[k][1],hex(NM[k][0])) if k>=0 else ('?',0)
    for r in rows:
        tgt=r[col]
        for k,x in enumerate(w):
            if (x>>26)==18 and (x&2)==0:
                off=x&0x3fffffc
                if off&0x2000000: off-=0x4000000
                p=lo+4*k
                if p+off!=tgt: continue
                nxt=[]
                if x&1:
                    for q in range(1,7):
                        i=list(md.disasm(struct.pack('>I',w[k+q]),p+4*q))
                        nxt.append('%s %s'%(i[0].mnemonic,i[0].op_str) if i else '??')
                        if i and (i[0].mnemonic.startswith('b')): break
                print(lab,r[0],hex(p),'bl' if x&1 else 'b',fn(p),'|',' ; '.join(nxt))
