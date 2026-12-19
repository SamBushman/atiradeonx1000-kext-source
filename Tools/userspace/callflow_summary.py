#!/usr/bin/env python3
"""Regenerate callflow_all.tsv, TALLY.txt, COUNT_TRIPLES.tsv, DIFFERENT_BY_CLASS.tsv, DIFFERENT_SAMPLES.txt from callflow_<corpus>.tsv (run in Userspace/callflow_dec19)."""
import collections
C=['GLEngine','GLDriver','libGLProgrammability','GA','VA']
allr=[]; hdr=None; tal=[]
for c in C:
    L=[l.rstrip('\n').split('\t') for l in open('callflow_%s.tsv'%c)]; hdr=L[0]; allr+=L[1:]
    k=collections.defaultdict(set)
    for r in L[1:]: k[r[2]].add(r[1])
    for v,s in k.items(): tal.append('%s %s %d'%(c,v,len(s)))
open('callflow_all.tsv','w').write('\t'.join(hdr)+'\n'+'\n'.join('\t'.join(r) for r in allr)+'\n')
open('TALLY.txt','w').write('\n'.join(tal)+'\n')
cnt=collections.OrderedDict(); cls=collections.defaultdict(set)
for r in allr:
    if r[2]!='DIFFERENT': continue
    r=r+['']*(7-len(r)); reg=r[4]
    k=reg.split(':')[0] if ':' in reg else ('COUNT' if reg=='' or reg.startswith('(') or reg.startswith('indirect') else reg)
    if r[3] in ('stock-store','head-store'): k='STORE'
    cls[(r[0],r[1])].add(k)
    if r[5]=='stock-only site' or r[6]=='head-only site':
        d=cnt.setdefault((r[0],r[1]),([],[])); (d[0] if r[5]=='stock-only site' else d[1]).append(r[4]+'@'+r[3])
with open('COUNT_TRIPLES.tsv','w') as f:
    f.write('corpus\tfunction\tstock_only_callees\thead_only_callees\n')
    for (c,n),(a,b) in cnt.items(): f.write('%s\t%s\t%s\t%s\n'%(c,n,','.join(a),','.join(b)))
by=collections.defaultdict(list); out=open('DIFFERENT_BY_CLASS.tsv','w'); out.write('corpus\trow\tclasses\n')
for (c,n),s in cls.items(): by['+'.join(sorted(s))].append((c,n)); out.write('%s\t%s\t%s\n'%(c,n,'+'.join(sorted(s))))
sm=open('DIFFERENT_SAMPLES.txt','w')
for k,v in sorted(by.items(),key=lambda x:-len(x[1])):
    sm.write('%s rows=%d\n'%(k,len(v)))
    for c,n in v[:3]: sm.write('   %s %s\n'%(c,n))
# final verdicts with hand overrides
hand={}
for l in open('HAND_VERDICTS.tsv').read().splitlines()[1:]:
    f=l.split('\t'); hand[(f[0],f[1])]=f[2]
fin=collections.Counter(); rows={}
for r in allr: rows.setdefault((r[0],r[1]),r[2])
with open('callflow_final.tsv','w') as f:
    f.write('corpus\trow\ttool_verdict\tfinal_verdict\n')
    for (c,n),v in rows.items():
        fv=v
        if (c,n) in hand and v in ('DIFFERENT','DIFFERENT-EXTRA','UNRESOLVED'): fv='SAME-HAND' if hand[(c,n)]=='SAME' else hand[(c,n)]
        fin[(c,fv)]+=1; f.write('%s\t%s\t%s\t%s\n'%(c,n,v,fv))
with open('FINAL_TALLY.txt','w') as f:
    for (c,v),k in sorted(fin.items()): f.write('%s %s %d\n'%(c,v,k))
print(open('FINAL_TALLY.txt').read())
print(len(cnt),'COUNT rows'); print(open('DIFFERENT_SAMPLES.txt').read())
# per-corpus class samples for DIFFERENT / DIFFERENT-EXTRA / UNRESOLVED
def rowclass(lines):
    ks = set()
    for r in lines:
        r = r + [''] * (7 - len(r)); reg = r[4]
        if r[3] in ('stock-store', 'head-store'): ks.add('STORE')
        elif ':' in reg: ks.add(reg.split(':')[0])
        else: ks.add('COUNT')
    return '+'.join(sorted(ks))
with open('CLASS_SAMPLES.txt', 'w') as f:
    for c in ['GLEngine', 'GLDriver', 'libGLProgrammability', 'GA', 'VA']:
        per = collections.OrderedDict()
        for r in allr:
            if r[0] == c and r[2] in ('DIFFERENT', 'DIFFERENT-EXTRA', 'UNRESOLVED'): per.setdefault((r[2], r[1]), []).append(r)
        by = collections.defaultdict(list)
        for (v, n), ls in per.items(): by[(v, rowclass(ls))].append(n)
        f.write('== %s\n' % c)
        for (v, k), ns in sorted(by.items(), key=lambda x: (x[0][0], -len(x[1]))):
            f.write('%s %s rows=%d: %s\n' % (v, k, len(ns), ', '.join(ns[:3])))
