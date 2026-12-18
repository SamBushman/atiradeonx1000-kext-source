# mkled.py KIND OUT_PREFIX name_or_substring... : ledgers (b7 offsets, d230ada0 offsets via nm symbol at the b7 offset)
import sys
kind,pref=sys.argv[1],sys.argv[2]; want=sys.argv[3:]
nb={}; 
for l in open('nm_b7.txt'):
    f=l.split()
    if len(f)==3 and f[1] in 'tT': nb[int(f[0],16)]=f[2]
nd={}
for l in open('nm_d2.txt'):
    f=l.split()
    if len(f)==3 and f[1] in 'tT': nd[f[2]]=int(f[0],16)
L=[l.rstrip('\n').split('\t') for l in open('../full_glprogb7_%s.tsv'%kind)]
b7=[];d2=[]
for r in L:
    if r[0].startswith('#'):
        b7.append(r); x=list(r); x[3]='%x'%nd['_AddAtom']; d2.append(x); continue
    if any(r[1]==w or (w.endswith('*') and r[1].startswith(w[:-1])) or (w.startswith('~') and w[1:] in r[1]) for w in want):
        b7.append(r); x=list(r); sym=nb[int(r[3],16)]; x[3]='%x'%nd[sym]; d2.append(x); print(r[1],r[0],r[3],'->',x[3],sym[:50],file=sys.stderr)
open(pref+'.tsv','w').write('\n'.join('\t'.join(r) for r in b7)+'\n')
open(pref+'_d2.tsv','w').write('\n'.join('\t'.join(r) for r in d2)+'\n')
