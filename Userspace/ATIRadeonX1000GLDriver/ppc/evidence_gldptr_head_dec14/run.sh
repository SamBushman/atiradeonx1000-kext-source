cd $HOME/rung3/fnf_F; O=d_gsub; ST=/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver; R=$HOME/rung3
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_ALARM_US=30000000
for m in rz ctx imp; do
 if [ $m = imp ]; then export FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_gld.tsv; else unset FNFUZZ_INTERPOSE FNFUZZ_IMPORT_NARGS; fi
 for v in h r s; do
  case $v in h) B=$R/gld_f7ee837f/gld_link/ATIRadeonX1000GLDriver_renamed;; r) B=$R/gld_r3parity/gld_link/ATIRadeonX1000GLDriver_renamed;; s) B=$O/gld_stockcopy.bin;; esac
  ./fnfuzz_F $O/sub_${m}_$v.tsv $ST $B 150 > $O/out_${m}_${v}_plain.full 2>&1; echo "$m $v plain rc $? `date`" >> $O/log
  FNFUZZ_NANMODE=1 ./fnfuzz_F $O/sub_${m}_$v.tsv $ST $B 50 > $O/out_${m}_${v}_nan.full 2>&1; echo "$m $v nan rc $? `date`" >> $O/log
 done
done
echo done > $O/done
