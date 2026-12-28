import re,sys
R=re.compile(r'^(?:AT|DT)\s+(\S+)\s+trial (\d+) mode (\d+): stock st=(\S+) r3=(\S+) dg=(\S+) \| rebuilt st=(\S+) r3=(\S+) dg=(\S+)')
def ld(p):
    d={}
    for l in open(p,errors='replace'):
        m=R.match(l)
        if m: d.setdefault(m.group(1),{})[(int(m.group(2)),int(m.group(3)))]=m.groups()[3:]
    return d
dr=sys.argv[1]; h=ld(dr+'/head.out'); r=ld(dr+'/rot.out')
for row in (sys.argv[2:] or sorted(h)):
    a=h.get(row,{}); b=r.get(row,{}); k=set(a)&set(b)
    st=sum(a[t][0]==b[t][0] for t in k); r3=sum(a[t][1]==b[t][1] for t in k); dg=sum(a[t][2]==b[t][2] for t in k)
    n0=sum(1 for t in k if a[t][0]=='0' and b[t][0]=='0' and a[t][1]==b[t][1] and a[t][2]==b[t][2])
    print('%-45s trials %3d stock st eq %3d r3 eq %3d dg eq %3d identical-stock-normal %3d'%(row,len(k),st,r3,dg,n0))
