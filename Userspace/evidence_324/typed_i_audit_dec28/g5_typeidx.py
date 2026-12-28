#!/usr/bin/env python3
# runs on the G5: index every *.real.out (md5) under fnf_F/d_*{,/out} modified since Dec 26 with the type column of the sibling <prefix>.real.tsv (the per-row listing solver_run wrote at run time)
import os,hashlib,time,sys
base=os.path.expanduser('~/rung3/fnf_F'); cut=time.mktime((2026,12,26,0,0,0,0,0,-1))
o=open(os.path.expanduser('~/rung3/g181_g1/typeidx.tsv'),'w'); n=0
for d in sorted(os.listdir(base)):
    for sub in ('out','.'):
        p=os.path.join(base,d,sub) if sub!='.' else os.path.join(base,d)
        if not os.path.isdir(p): continue
        for f in os.listdir(p):
            if not f.endswith('.real.out'): continue
            fp=os.path.join(p,f)
            if os.path.getmtime(fp)<cut: continue
            h=hashlib.md5(open(fp,'rb').read()).hexdigest()
            t=fp[:-len('.out')]+'.tsv'; ty='NOTSV'; nm=''
            if os.path.exists(t):
                rows=[l.rstrip('\n').split('\t') for l in open(t,errors='replace') if not l.startswith('#') and l.strip()]
                if rows and len(rows[-1])>=7: ty=rows[-1][6]; nm=rows[-1][1]
                else: ty='BADTSV'
            o.write('\t'.join([h,d+('/out' if sub=='out' else ''),f[:-len('.real.out')],nm,ty])+'\n'); n+=1
            o.flush()
o.close(); print(n)
