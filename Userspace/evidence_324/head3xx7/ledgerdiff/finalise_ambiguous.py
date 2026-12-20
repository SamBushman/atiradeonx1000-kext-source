#!/usr/bin/env python3
"""Resolve `ambiguous` rows by whole-extent argument (coordinator ruling Dec 20): the row's corpus-order anchor extent is classed identical /
displacement-normalised-identical in the strict extent comparison, AND every nm text extent of the whole image that is not identical/disp-norm
is listed in coverage.py output (all attributed to named changed rows), so no ambiguous row can hide in changed code except inside those extents,
none of which is an anchor of an ambiguous row. Class gets suffix -by-extent (weaker than a per-row split: membership is by corpus order)."""
import sys,re
for t in('gld','glprog','va'):
    p=f'/home/sam/g5logs/g181/h7/ledgerdiff/ledgerdiff_{t}.tsv'
    L=open(p).read().split('\n');out=[L[0]];n=0
    for l in L[1:]:
        if not l: continue
        f=l.split('\t')
        if f[1]=='ambiguous':
            m=re.match(r'extent class would be (identical|displacement-normalised-identical);',f[5])
            if m:
                f[1]=m.group(1)+'-by-extent';f[5]='whole-extent argument (corpus-order member of extent at h6 %s; row not individually placed): '%f[2]+f[5].split(';',1)[1].strip();n+=1
        out.append('\t'.join(f))
    open(p,'w').write('\n'.join(out)+'\n');print(t,'resolved by extent',n)
