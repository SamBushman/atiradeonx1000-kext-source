#!/bin/sh
# build_batch2.sh OUTDIR : batched one-block-miss fixes (Dec 27) on the committed chunks 00/01/02/04 -> OUTDIR/fam_gleng_exec_NN.spec ; chunk 03 copied unchanged
D=$(dirname "$0"); O=${1:?outdir}; mkdir -p "$O"; T="$O/.t"
rf(){ python3 $D/rowfix.py "$1" "$2" "$3" "$4" "$5" || exit 1; }
cp $D/fam_gleng_exec_03.spec $O/fam_gleng_exec_03.spec
for c in 00 01 02 04; do python3 $D/onemiss.py $D/fam_gleng_exec_$c.spec $O/fam_gleng_exec_$c.spec || exit 1; done
c=00; f=$O/fam_gleng_exec_$c.spec
rf $f $T _glEndList_Exec 'set 0x5408 1' ''; mv $T $f
rf $f $T _glDrawRangeElements_VAR_Exec 'ptr 0x4a60 RFA_V' 'type RFA_V 0x400\n  randfill 0 0x360 0x40\n  ptr 0x35c RFB_V\ntype RFB_V 0x100\n  randfill'; mv $T $f
rf $f $T _glDrawRangeElements_VBO_Exec 'ptr 0x4a60 RFA_B' 'type RFA_B 0x400\n  randfill 0 0x360 0x40\n  ptr 0x35c RFB_B\ntype RFB_B 0x100\n  randfill'; mv $T $f
c=01; f=$O/fam_gleng_exec_$c.spec
rf $f $T _glEvalPoint1_Exec 'set 0x74a8 1' ''; mv $T $f
rf $f $T _glFlushRender_Exec 'u16 0x4a10 0x8000 0xffff' ''; mv $T $f
c=04; f=$O/fam_gleng_exec_$c.spec
for r in 1dARB 2dARB 3dARB 4dARB 4ubvARB 4usvARB; do rf $f $T _glVertexAttrib${r}_Exec 'set 0x4858 0x1000\n  set 0x485c 0x1000\n  fnq 0x4a0c 6 0 1' ''; mv $T $f; done
for c in 00 01 02 03 04; do python3 $D/typecheck.py $O/fam_gleng_exec_$c.spec | tail -1; done
