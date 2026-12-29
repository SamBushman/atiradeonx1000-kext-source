export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
. $HOME/rung3/fnf_F/h7/preflight_arena.inc; need_retneed
cd $HOME/rung3/gleng_pt || exit 1; U=$HOME/rung3; H=$U/fnf_F/h7; W=$H/rp445; C=$H/c439
I=$U/gleng_ca8c5050/gleng_link/GLEngine_rebuilt
[ "$(md5 -q $I)" = 6a22a35c55f91e4cd1e4fb8a4831b442 ] || { echo wrong-image; exit 1; }
mkdir -p $W
P='_LFSStreamChunkCreateFromChunk _LFSStreamCreate _glPopName_ListExec _gleCreateBufferObject _LFSParserCreate _glDepthRange_ListExec _glPushMatrix_ListExec _gleCreateFramebufferObject'
awk -F'\t' -v p="$P" 'BEGIN{n=split(p,a," ");for(i=1;i<=n;i++)s[a[i]]=1} /^#anchor/||($2 in s)' $C/ledger.tsv > $W/ledger.tsv
awk -F'\t' -v p="$P" 'BEGIN{n=split(p,a," ");for(i=1;i<=n;i++)s[a[i]]=1} {print}' $C/blocks.tsv > $W/blocks_all.tsv
awk -F'\t' 'NR==FNR{if(!/^#anchor/)id[$1]=1;next} ($1 in id)' $W/ledger.tsv $C/blocks.tsv > $W/blocks.tsv
printf '_LFSStreamChunkCreateFromChunk\t_glDepthRange_ListExec\n_LFSStreamCreate\t_LFSParserCreate\n_glPopName_ListExec\t_glPushMatrix_ListExec\n_gleCreateBufferObject\t_gleCreateFramebufferObject\n_LFSParserCreate\t_LFSStreamCreate\n_glDepthRange_ListExec\t_LFSStreamChunkCreateFromChunk\n_glPushMatrix_ListExec\t_glPopName_ListExec\n_gleCreateFramebufferObject\t_gleCreateBufferObject\n' > $W/rot.map
need_arena $W/ledger.tsv
export IMG=$I
echo "$(date "+%b %d %H:%M:%S") pid=$$ j445 H: partner-rot rerun of the 4 j439 rows that failed rot gates (_LFSStreamChunkCreateFromChunk rotDT 0, _LFSStreamCreate both-normal 14, _glPopName_ListExec rotDT 0, _gleCreateBufferObject both-normal 5) with explicit rot map to partners that gave 100 both-normal in j439; 100 trials, equal-length tags 445a/b; head 6a22a35c" >> $U/inflight.txt
sh $U/fnf_F/retchk.sh $W/ledger.tsv GLEngine > $W/retchk.out 2>&1; tail -2 $W/retchk.out >> $U/inflight.txt
for T in h7_f445_pa h7_f445_pb; do
  sh gleng_pt_rotmap_legs.sh $T $I $W/ledger.tsv $W/blocks.tsv 100 $W/rot.map > $T.log 2>&1
  chk99 $T
done
echo "$(date "+%b %d %H:%M:%S") j445 done" >> $U/inflight.txt
