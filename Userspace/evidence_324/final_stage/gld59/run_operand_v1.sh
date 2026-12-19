#!/bin/sh
# run_operand_v1.sh (fork G, Dec 18): differential of the getOperandSource chain on the head353 image 2f9b2c2f (all functions SAME vs bb5744bd; nn addresses by symbol): IRInst__getOperandRecord (1054ec/118db0) + getOperandSource (105594/118e70) with the callee Vector__elementRefGrow (19423c/1ab3b4) stubbed identically (fresh Data node per call);
# Vector__elementRefGrow with Arena__free stubbed (193cc0/1aad6c, constant 0) and the REAL Arena__alloc (VERIFIED-DIFFERENTIAL); Arena__free itself (callee memset). Controls: same-copy (SADDR=SADDR) and rot with a partner row (swap heads: Record<->Source, elementRefGrow<->insertAt, Arena__free<->allocZeroed).
ulimit -u 280; U=$HOME/rung3; D=$U/gld59; O=$D/out_operand; mkdir -p $O; cd $D; S=$U/proof_h/stockcopy_gld; N=$U/gld_nne4ec8d07/gld_link/ATIRadeonX1000GLDriver_renamed; B=$U/g181_g1/fnfuzz_stubfn_cov10
$D/image_identity $S $N gldAllocVertexBuffer > $O/identity.txt 2>&1 || { echo INVALID > $O/INVALID; exit 3; }
md5 -q $B > $O/binary_md5.txt; md5 -q $N > $O/image_md5.txt; cp $S $O/stockcopy2
A='#anchor\t_gldAllocVertexBuffer\t1b1e0\t1b0e0\n'; AS='#anchor\t_gldAllocVertexBuffer\t1b1e0\t1b1e0\n'
printf "$A"'100\tIRInst__getOperandRecord\t1054ec\t118db0\t168\tpnnn\ti\n101\tIRInst__getOperandSource\t105594\t118e70\t56\tpnnn\ti\n' > $O/g1.head.tsv
printf "$AS"'100\tIRInst__getOperandRecord\t1054ec\t1054ec\t168\tpnnn\ti\n101\tIRInst__getOperandSource\t105594\t105594\t56\tpnnn\ti\n' > $O/g1.same.tsv
printf "$A"'100\tIRInst__getOperandRecord\t1054ec\t118e70\t168\tpnnn\ti\n101\tIRInst__getOperandSource\t105594\t118db0\t56\tpnnn\ti\n' > $O/g1.rot.tsv
printf "$A"'102\tVector__elementRefGrow\t19423c\t1ab3b4\t152\tpnnn\ti\n103\tVector__insertAt\t1942d4\t1ab450\t160\tpnnn\ti\n' > $O/g2.head.tsv
printf "$AS"'102\tVector__elementRefGrow\t19423c\t19423c\t152\tpnnn\ti\n103\tVector__insertAt\t1942d4\t1942d4\t160\tpnnn\ti\n' > $O/g2.same.tsv
printf "$A"'102\tVector__elementRefGrow\t19423c\t1ab450\t152\tpnnn\ti\n103\tVector__insertAt\t1942d4\t1ab3b4\t160\tpnnn\ti\n' > $O/g2.rot.tsv
printf "$A"'104\tArena__free\t193cc0\t1aad6c\t88\tpnnn\ti\n105\tArena__allocZeroed\t193e74\t1ab12c\t104\tpnnn\ti\n' > $O/g3.head.tsv
printf "$AS"'104\tArena__free\t193cc0\t193cc0\t88\tpnnn\ti\n105\tArena__allocZeroed\t193e74\t193e74\t104\tpnnn\ti\n' > $O/g3.same.tsv
printf "$A"'104\tArena__free\t193cc0\t1ab12c\t88\tpnnn\ti\n105\tArena__allocZeroed\t193e74\t1aad6c\t104\tpnnn\ti\n' > $O/g3.rot.tsv
# resume: same-copy runs are redone with the stock anchor (first pass used the nn anchor: invalid); head/rot with an .rc are kept
rm -f $O/g?.same.out $O/g?.same.rc $O/g?.same.err $O/all.done
for g in g1 g2 g3; do for L in head same rot; do [ $L != same ] && [ -f $O/$g.$L.rc ] && continue; case $L in same) I=$O/stockcopy2;; *) I=$N;; esac
  case $g in g1) if [ $L = same ]; then ST="19423c=19423c:0:*Data"; else ST="19423c=1ab3b4:0:*Data"; fi;;
             g2) if [ $L = same ]; then ST="193cc0=193cc0:0"; else ST="193cc0=1aad6c:0"; fi;; g3) ST="";; esac
  sh $U/gleng_fz/rotate_crashlogs.sh 2>/dev/null
  env FNFUZZ_STUBFN="$ST" FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$D/gld_operand_v1.spec FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG=$O/$g.$L.trials $B $O/$g.$L.tsv $S $I 100 > $O/$g.$L.out 2> $O/$g.$L.err; echo $? > $O/$g.$L.rc
done; done; touch $O/all.done
