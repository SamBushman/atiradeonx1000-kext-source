cd $HOME/rung3/fnf_E/gl326
S=/Library/ATIRadeonX1000-Rebuilt/stock/gleng_GLEngine
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_ARENA_KB=512 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_STACKREC=glgProcessPixels:1:13 FNFUZZ_ADDRDEP=_gleOptimizeDisplayListCreateHashTable FNFUZZ_NANMODE=1
FZ=$HOME/rung3/fnf_F/fnfuzz_F
r() { FNFUZZ_DATA=$4 $FZ $2 $S $3 100 < /dev/null > r155_$1.txt 2>&1; echo done > r155_$1.done; }
r new   led155_new.tsv $HOME/rung3/gleng_m326/gleng_link/GLEngine_rebuilt $HOME/rung3/fnf_F/data_addrs_m326.tsv
r ctl   led155_ctl.tsv $HOME/rung3/fnf_E/gl326/stockcopy $HOME/rung3/fnf_F/data_addrs_F.tsv
r old   led155_old.tsv $HOME/rung3/gleng_09b6c51f/gleng_link/GLEngine_rebuilt $HOME/rung3/fnf_F/data_addrs_F.tsv
r bada  led155_ctl.tsv $HOME/rung3/fnf_E/gl326/bad_a $HOME/rung3/fnf_F/data_addrs_F.tsv
echo all > r155_all.done
