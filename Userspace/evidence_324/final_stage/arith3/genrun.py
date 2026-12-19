import sys
man,dirn,out,exe=sys.argv[1:5]
rows=[l.rstrip('\n').split('\t') for l in open(man) if not l.startswith('#') and l.strip()]
o=['#!/bin/sh','# generated from %s: one %s process per row; vs= in the vertex column sets GLSLEXEC_VS'%(man,exe),'cd $HOME/rung3/glslcc || exit 1; S=$1; mkdir -p out/%s_$S; O=out/%s_$S.txt; : > $O'%(dirn,dirn),'export GLSLEXEC_F2=1 GLSLEXEC_DIR=$HOME/rung3/glslcc/%s'%dirn]
for i,r in enumerate(rows):
    f,u,pix,tx,vt=r[0],r[1],r[6],r[7],r[8]; nm=f.split('/')[-1]
    u='' if u=='-' else u; tx='' if tx=='-' else tx; vt='' if vt=='-' else vt
    vs=''; parts=[]
    for k in vt.split(';'):
        if k.startswith('vs='): vs='$HOME/rung3/glslcc/%s/%s'%(dirn,k[3:])
        elif k: parts.append(k)
    vt=';'.join(parts)
    o.append("echo '## %d %s %s' >> $O; GLSLEXEC_UNI='%s' GLSLEXEC_PIXEL='%s' GLSLEXEC_TEXS='%s' GLSLEXEC_VERT='%s' GLSLEXEC_VS=\"%s\" ./%s out/%s_$S %s 2>&1 | grep -a '^render\\|^skip\\|^tex \\|texfile\\|override\\|unsupported\\|rror' | head -6 >> $O"%(i,nm,pix,u,pix,tx,vt,vs,exe,dirn,f))
open(out,'w').write('\n'.join(o)+'\n'); print(len(rows))
