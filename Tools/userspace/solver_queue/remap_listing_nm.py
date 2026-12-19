import sys,re,subprocess
# remap d230 ledger (col4 = head offset) to head354 offsets by nm symbol identity
def nm(p):
    d={}
    for l in open(p).read().splitlines():
        f=l.split()
        if len(f)==3 and f[1] in 'tT': d.setdefault(f[2],[]).append(int(f[0],16))
    return d
old=nm(sys.argv[1]); new=nm(sys.argv[2])
byaddr={}
for n,a in old.items():
    for x in a: byaddr.setdefault(x,[]).append(n)
miss=0; ok=0
for l in open(sys.argv[3]):
    l=l.rstrip('\n'); f=l.split('\t')
    if l.startswith('#anchor'): key=int(f[3],16)
    elif l.startswith('#'): print(l); continue
    else: key=int(f[3],16)
    ns=byaddr.get(key,[]); r=None
    for n in ns:
        if n in new and len(new[n])==1: r=new[n][0]; break
    if r is None: miss+=1; sys.stderr.write('MISS %s %s\n'%(f[1],f[3])); print(l); continue
    f[3]='%x'%r; ok+=1; print('\t'.join(f))
sys.stderr.write('ok %d miss %d\n'%(ok,miss))
