import sys,re,bisect,pickle,struct
sys.path.insert(0,'/home/sam/g5logs/g181/wt_fix/Tools/userspace')
import machoutil
from capstone import Cs,CS_ARCH_PPC,CS_MODE_32,CS_MODE_BIG_ENDIAN
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
def headcalls(img,fn):
    m=machoutil.load(img); t=[s for s in m.secs if s['name']=='__text'][0]
    d=open(img,'rb').read()
    syms=sorted((s['value'],s['name']) for s in m.syms if s['sect'] and t['addr']<=s['value']<t['addr']+t['size'])
    ka=[a for a,_ in syms]
    def nm(a):
        i=bisect.bisect_right(ka,a)-1; return syms[i][1]+('' if a==syms[i][0] else '+%x'%(a-syms[i][0]))
    i=[k for k,(a,n) in enumerate(syms) if n==fn][0]; a=syms[i][0]; b=syms[i+1][0]
    out=[]
    for off in range(0,b-a,4):
        w=d[t['off']+(a-t['addr'])+off:][:4]
        if len(w)<4: break
        v=struct.unpack('>I',w)[0]
        if v>>26==18 and v&1 and not v&2:   # bl
            disp=v&0x03fffffc
            if disp&0x02000000: disp-=0x04000000
            out.append((off,nm(a+off+disp)))
        elif v==0x4e800421: out.append((off,'bctrl'))
    return b-a,out
if __name__=='__main__':
    sz,H=headcalls(sys.argv[1],sys.argv[2]); print(sz,len(H)); pickle.dump(H,open('/tmp/headcalls.pkl','wb'))
