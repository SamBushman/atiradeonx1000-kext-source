# usage: regchunk.sh KIND(ctx|imp) WHICH(old|v4) NEWSHA - sliced regression: 8 rows per chunk, own output file, 1.5 s watchdog, per-chunk 20 min cap (kill by PID)
cd $HOME/rung3/fnf_F || exit 1
K=$1; W=$2; FZ=$PWD/fnfuzz_F22; S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; P=d_f_r1/f13; O=$P/regc; mkdir -p $O
if [ $W = old ]; then IMG=$HOME/rung3/us_k325/sbs/libGLProgrammability.dylib; L=$P/sub_$K.tsv; else IMG=$HOME/rung3/us_$3/sbs/libGLProgrammability.dylib; L=$P/sub_${K}_${W}.tsv; fi
export FNFUZZ_ALARM_US=1500000 FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=1
if [ $K = imp ]; then export FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv; fi
N=$(grep -ac . $L); f=0
while [ $f -lt $N ]; do
  F=$O/${K}_${W}_$f.txt
  $FZ $L $S $IMG 300 @$f,8 > $F.raw 2>&1 &
  PID=$!; n=0
  while kill -0 $PID 2>/dev/null && [ $n -lt 240 ]; do sleep 5; n=$((n+1)); done
  if kill -0 $PID 2>/dev/null; then for c in $(ps -ax -o pid,ppid | awk -v p=$PID "\$2==p{print \$1}"); do kill $c; done; kill $PID; echo "CHUNKTIMEOUT $f" >> $F.raw; fi
  grep -a "^DIFF\|^UNINF\|^fnfuzz:\|^RESULT\|^ND \|CHUNKTIMEOUT" $F.raw | sed -e "s/ f1=[0-9a-f]*//" -e "s/ | args.*//" | cut -c1-300 > $F
  f=$((f+8))
done
echo CHUNKSDONE > $O/${K}_${W}.done
