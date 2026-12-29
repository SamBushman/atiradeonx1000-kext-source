export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
. $HOME/rung3/fnf_F/h7/preflight_arena.inc; need_retneed
cd $HOME/rung3/gleng_pt || exit 1; U=$HOME/rung3; H=$U/fnf_F/h7; C=$H/c439; W=$H/tp451
I=$U/gleng_ca8c5050/gleng_link/GLEngine_rebuilt
[ "$(md5 -q $I)" = 6a22a35c55f91e4cd1e4fb8a4831b442 ] || { echo wrong-image; exit 1; }
[ "$(md5 -q $C/ledger.tsv)" = 945772a4af4f13859bef1f7c5e2fd2fa ] || { echo wrong-ledger; exit 1; }
mkdir -p $W; export IMG=$I
mk() { # NAME "rows+partners" ; makes $W/NAME.ledger/.blocks
  awk -F'\t' -v p="$2" 'BEGIN{n=split(p,a," ");for(i=1;i<=n;i++)s[a[i]]=1} /^#anchor/||($2 in s)' $C/ledger.tsv > $W/$1.ledger
  awk -F'\t' 'NR==FNR{if(!/^#anchor/)id[$1]=1;next} ($1 in id)' $W/$1.ledger $C/blocks.tsv > $W/$1.blocks; }
# section 1 (thin credits, 300 trials): rows + explicit partners
mk thin "_glVertexAttrib4fvARB_ListExec _glTexEnviv_ListExec _gleCreateBufferObject _gleCreateFramebufferObject _glLightfv_ListExec _glLightiv_ListExec _gleAllocFunctions _gleAllocVertexArrays"
printf '_glVertexAttrib4fvARB_ListExec\t_glLightfv_ListExec\n_glTexEnviv_ListExec\t_glLightiv_ListExec\n_gleCreateBufferObject\t_gleAllocFunctions\n_gleCreateFramebufferObject\t_gleAllocVertexArrays\n_glLightfv_ListExec\t_glVertexAttrib4fvARB_ListExec\n_glLightiv_ListExec\t_glTexEnviv_ListExec\n_gleAllocFunctions\t_gleCreateBufferObject\n_gleAllocVertexArrays\t_gleCreateFramebufferObject\n' > $W/thin.map
# section 2 (j445 leftovers, new partners)
mk part "_LFSStreamChunkCreateFromChunk _glPopName_ListExec _glPushMatrix_ListExec _gleCreateFenceObject _glLightfv_ListExec _glDepthRange_ListExec"
printf '_LFSStreamChunkCreateFromChunk\t_gleCreateFenceObject\n_glPopName_ListExec\t_glLightfv_ListExec\n_glPushMatrix_ListExec\t_glDepthRange_ListExec\n_gleCreateFenceObject\t_LFSStreamChunkCreateFromChunk\n_glLightfv_ListExec\t_glPopName_ListExec\n_glDepthRange_ListExec\t_glPushMatrix_ListExec\n' > $W/part.map
echo "$(date "+%b %d %H:%M:%S") pid=$$ j451 H: coordinator capacity run: (thin) 300-trial reruns of thin credits _glVertexAttrib4fvARB_ListExec(stock 29/rot 22) _glTexEnviv_ListExec(rot 36) _gleCreateBufferObject(rot 29) _gleCreateFramebufferObject(rot 34) with new partners; (part) j445 leftovers _LFSStreamChunkCreateFromChunk(rot 18) _glPopName_ListExec _glPushMatrix_ListExec(rot DT 0) with new partners; ledger c439 945772a4, head 6a22a35c, rotmap legs, equal-length tags 451ta/tb 451pa/pb" >> $U/inflight.txt
for S in thin part; do
  sh $U/fnf_F/retchk.sh $W/$S.ledger GLEngine >> $W/retchk.out 2>&1 || { tail -2 $W/retchk.out >> $U/inflight.txt; exit 1; }
done
for T in ta tb; do sh gleng_pt_rotmap_legs.sh h7_f451_$T $I $W/thin.ledger $W/thin.blocks 300 $W/thin.map > h7_f451_$T.log 2>&1; chk99 h7_f451_$T; done
for T in pa pb; do sh gleng_pt_rotmap_legs.sh h7_f451_$T $I $W/part.ledger $W/part.blocks 300 $W/part.map > h7_f451_$T.log 2>&1; chk99 h7_f451_$T; done
echo "$(date "+%b %d %H:%M:%S") j451 done" >> $U/inflight.txt
