import sys
def load(f):
    a2s={}; s2a={}
    for l in open(f):
        p=l.split()
        if len(p)==3 and p[1] in 'TtSs':
            a=int(p[0],16); a2s.setdefault(a,p[2]); s2a[p[2]]=a
    return a2s,s2a
a2s,_=load(sys.argv[2]); _,s2a=load(sys.argv[3])
miss=0
for l in open(sys.argv[1]):
    if l.startswith('#') and not l.startswith('#anchor'): print(l,end=''); continue
    f=l.rstrip('\n').split('\t')
    a=int(f[3],16); s=a2s.get(a)
    if s is None or s not in s2a: sys.stderr.write('MISS '+l); miss+=1; continue
    f[3]='%x'%s2a[s]; print('\t'.join(f))
sys.stderr.write('misses %d\n'%miss)
