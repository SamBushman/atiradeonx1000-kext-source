import re,sys,collections
def cls(path,name):
    c=collections.Counter(); n=0
    for l in open(path,errors='replace'):
        if not l.startswith('DT '+name+' '): continue
        m=re.search(r'stock st=(\d+) r3=([0-9a-f]+) dg=([0-9a-f]+) \| rebuilt st=(\d+) r3=([0-9a-f]+) dg=([0-9a-f]+)',l)
        if not m: c['unparsed']+=1; continue
        ss,sr,sd,rs,rr,rd=m.groups(); sr=int(sr,16); rr=int(rr,16)
        k=('st%s/%s'%(ss,rs), 'dg_eq' if sd==rd else 'dg_DIFF', 'stock_r3=0x%x'%sr if sr>0xff else 'stock_r3small', 'head=stock+0x%x'%(rr-sr) if (rr-sr)==0x48 else ('head_small' if rr<0x100 else 'head_other'))
        c[k]+=1; n+=1
    return n,c
if __name__=='__main__':
    n,c=cls(sys.argv[1],sys.argv[2]); print(n)
    for k,v in sorted(c.items(),key=lambda x:-x[1]): print(v,k)
