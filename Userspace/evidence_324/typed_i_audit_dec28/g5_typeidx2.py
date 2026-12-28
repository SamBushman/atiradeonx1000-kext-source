#!/usr/bin/env python3
# G5: like g5_typeidx.py but over ~/rung3/gld6/glp_*/ (j312, j335-j338 run dirs), any depth<=3
import os,hashlib
root=os.path.expanduser('~/rung3/gld6'); o=open(os.path.expanduser('~/rung3/g181_g1/typeidx2.tsv'),'w'); n=0
for dp,dn,fn in os.walk(root):
    if dp[len(root):].count('/')>4: dn[:]=[]; continue
    if not os.path.basename(dp) and False: continue
    for f in fn:
        if not f.endswith('.real.out'): continue
        fp=os.path.join(dp,f); h=hashlib.md5(open(fp,'rb').read()).hexdigest()
        t=fp[:-4]+'.tsv'; ty='NOTSV'; nm=''
        if os.path.exists(t):
            rows=[l.rstrip('\n').split('\t') for l in open(t,errors='replace') if not l.startswith('#') and l.strip()]
            if rows and len(rows[-1])>=7: ty=rows[-1][6]; nm=rows[-1][1]
            else: ty='BADTSV'
        o.write('\t'.join([h,dp[len(os.path.expanduser('~/rung3/')):],f[:-9],nm,ty])+'\n'); n+=1; o.flush()
print(n)
