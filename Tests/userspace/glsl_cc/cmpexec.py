import sys,os,re
def parse(p):
    d={};cur=None
    for l in open(p):
        l=l.rstrip('\n')
        if l.startswith('== '): cur=l.split()[1]; d[cur]=[]
        elif cur: d[cur].append(l)
    return d
S=parse('exec_stock.txt');H=parse('exec_head355b.txt');G=parse('exec_gl2x.txt')
def st(b):
    for x in b:
        if x.startswith('render'): return 'render'
        if x.startswith('skip'): return x
        if x.startswith('CRASH'): return 'CRASH'
    return 'none'
import collections;c=collections.Counter()
for f in sorted(S):
    ss,hh=st(S[f]),st(H[f])
    if ss=='render' and hh=='render':
        a=open('px_stock/%s.rgba'%f,'rb').read();b=open('px_head355b/%s.rgba'%f,'rb').read()
        nd=sum(1 for i in range(0,len(a),4) if a[i:i+4]!=b[i:i+4]); me=max(abs(x-y) for x,y in zip(a,b))
        c['both-render']+=1
        if nd: c['pixels-differ']+=1; print('PIXDIFF',f,'pixels',nd,'of 1024 maxerr',me, [x for x in S[f] if x.startswith('render')][0][:60],'|',[x for x in H[f] if x.startswith('render')][0][:60])
        else: c['pixels-identical']+=1
    elif ss!=hh: c['status %s -> %s'%(ss,hh)]+=1; print('STATUS',f,ss,'->',hh)
    else: c['same status '+ss.split()[0] if ss!='render' else 'x']+=1
print(dict(c))
gd=[f for f in H if st(H[f])=='render' and st(G[f])=='render' and open('px_head355b/%s.rgba'%f,'rb').read()!=open('px_gl2x/%s.rgba'%f,'rb').read()]
print('head355b vs gl2 installed pixel diffs:',gd)
