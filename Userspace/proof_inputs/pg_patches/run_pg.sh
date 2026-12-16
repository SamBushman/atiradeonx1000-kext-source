#!/bin/sh
# run_pg.sh - fork H, Dec 15: directed coverage with FNFUZZ_PATCHFILE (fnfuzz_cov_pf): per (group, round) the head differential + stock-copy control + rotated control under the SAME patch, 50 trials, seed offset 7000
ulimit -u 280; export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH; U=$HOME/rung3; P=$U/proof_h; D=$P/pg; O=$D/out; mkdir -p $O
CV=$U/fnf_F/fnfuzz_cov_pf
GS=$U/gleng_fz/GLEngine_stockcopy; GC=$U/gleng_fz/GLEngine_stockcopy2; GI=$U/gleng_f7ee837fgh/gleng_link/GLEngine_rebuilt
DS=$P/stockcopy_gld; DI=$U/gld_f7ee837f/gld_link/ATIRadeonX1000GLDriver_renamed
for t in gl_plain_r0 gl_plain_r1 gl_ctx_r0 gld_rz_r0 gld_rz_r1 gld_ctx_r0; do
  case $t in
    gl_*) S=$GS; C=$GC; I=$GI; case $t in gl_plain*) B=$D/gl_plain_blocks.tsv;; *) B=$D/gl_ctx_blocks.tsv;; esac
          export FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_SEEDOFF=7000; unset FNFUZZ_STACKFILL FNFUZZ_RUNINIT FNFUZZ_NANCANON FNFUZZ_LISTDIFFS FNFUZZ_LAZYSTOCK2 FNFUZZ_STACKFILL2;;
    gld_*) S=$DS; C=$DS; I=$DI; case $t in gld_rz*) B=$P/ext/gld_rz_blocks_true.tsv;; *) B=$P/ext/gld_ctx_blocks_true.tsv;; esac
          export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_LISTCTX=1 FNFUZZ_SEEDOFF=7000;;
  esac
  export FNFUZZ_PATCHFILE=$D/$t.patch
  echo "$(date '+%b %d %H:%M:%S') pid=$$ pg $t 50 trials (fork H directed coverage)" >> $U/inflight.txt
  FNFUZZ_COVBLOCKS=$B FNFUZZ_COVOUT=$O/${t}_hits.txt $CV $D/$t.tsv $S $I 50 > $O/${t}_cov.out 2> $O/${t}_cov.err
  $CV $D/${t}_same.tsv $S $C 50 > $O/${t}_same.out 2> $O/${t}_same.err
  $CV $D/${t}_rot.tsv $S $I 50 > $O/${t}_rot.out 2> $O/${t}_rot.err
  touch $O/$t.done
done
touch $O/all.done
