import sys,os,re
sys.path.insert(0,os.path.expanduser('~/wt_perf_p2/Tools/userspace'))
import callflow as C
path,lo,n,stub=sys.argv[1],int(sys.argv[2],16),int(sys.argv[3],16),int(sys.argv[4],16)
img=C.Img(path,'stock' in path); d=C.decode(img,lo,lo+n)
R={}; out=[]
def val(x): return R.get(x)
for a in sorted(d):
    i=d[a]; m=i.m; o=i.ops
    try:
        if m=='bdnzl': R['LR']=a+4
        elif m=='mflr' and 'LR' in R and o[0]!='r0': R[o[0]]=R['LR']
        elif m=='addis':
            hi=int(o[2],0)
            base=0 if o[1]=='0' else R.get(o[1])
            R[o[0]]=None if base is None else (base+(hi<<16))&0xffffffff
        elif m=='addi':
            base=0 if o[1]=='0' else R.get(o[1]); lo_=int(o[2],0)
            R[o[0]]=None if base is None else (base+lo_)&0xffffffff
        elif m=='li': R[o[0]]=int(o[1],0)&0xffffffff
        elif m=='mr': R[o[0]]=R.get(o[1])
        elif m=='bl':
            if int(o[0],0)==stub: out.append(R.get('r3'))
        elif m in ('lwz','lbz','lhz','lmw','lwzx','mflr'): 
            R[o[0]]=None
    except Exception as e: pass
import json;json.dump(out,open("stockguards.json","w"))
