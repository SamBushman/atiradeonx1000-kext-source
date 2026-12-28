#!/usr/bin/env python3
"""mk_need2.py: ret_need_exact2.tsv = ret_need_exact.tsv columns 1-6 unchanged; column 7 need split by definiteness; column 8 = r3class,f1class.
r3/f1 class: D = defined with unresolved callees/indirect tail calls treated as NOT defining (retdef.py RETDEF_OPT=1: a real write or a resolved callee result reaches a return), U = defined only when unresolved callees/indirect tail calls are counted as defining (conservative mode), - = never.
need: i if r3 D; else d if f1 D; else iu if r3 U; else du if f1 U; else '-'."""
cons={};opt={}
for fn,d in(('retdef_all.tsv',cons),('retdef_opt.tsv',opt)):
    for l in open(fn):
        q=l.rstrip('\n').split('\t')
        if not l.startswith('#'): d[(q[0],q[1])]=q
out=open('ret_need_exact2.tsv','w'); out.write('#corpus\tname\tstate\tledger_ret\tr3\tf1\tneed\tclasses(r3,f1)   need: i/d definite, iu/du only via unresolved callee/indirect tail call; see mk_need2.py\n')
import collections; C=collections.Counter()
for l in open('ret_need_exact.tsv'):
    q=l.rstrip('\n').split('\t')
    if l.startswith('#'): continue
    k=(q[0],q[1]); c=cons.get(k); o=opt.get(k)
    if not c or not o: out.write('\t'.join(q+['?,?'])+'\n'); continue
    def cl(reg):
        i=4 if reg=='r3' else 6
        if c[i]=='never' or c[i]=='none': return '-'
        return 'D' if o[i] in('always','some') else 'U'
    r3,f1=cl('r3'),cl('f1')
    need='i' if r3=='D' else 'd' if f1=='D' else 'iu' if r3=='U' else 'du' if f1=='U' else '-'
    q[6]=need; C[need]+=1
    out.write('\t'.join(q+[r3+','+f1])+'\n')
print(dict(C))
