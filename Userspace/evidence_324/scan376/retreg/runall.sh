cd ~/g5logs/g181; AD=audit_dis; W=wt_fix/Userspace; T=wt_fix/Tools/userspace/retreg_def_diff.py; H=/tmp/gm/ra/h6_
run() { n=$1; sd=$2; led=$3; hd=$4; nmf=$5; shift 5; RETREG_ALL=1 python3 $T $sd $led $hd $nmf "$@" > ra_out/$n.all.tsv 2> ra_out/$n.err; grep -v "^ALL" ra_out/$n.all.tsv > ra_out/$n.tsv; echo "$n: $(tail -1 ra_out/$n.err) ; $(cut -f4 ra_out/$n.tsv | sort | uniq -c | tr '\n' ' ')"; }
run ga $AD/stock_ga_ATIRadeonX1000GA.dis $W/ATIRadeonX1000GA/ppc/ledger.tsv ${H}ga_ATIRadeonX1000GA.dis ${H}ga_ATIRadeonX1000GA.nm
run va $AD/stock_va_ATIRadeonX1000VADriver.dis $W/ATIRadeonX1000VADriver/ppc/ledger.tsv ${H}va_ATIRadeonX1000VADriver.dis ${H}va_ATIRadeonX1000VADriver.nm
run libgl $AD/stock_libGL.dylib.dis $W/libGL/ppc/ledger.tsv ${H}libGL.dylib.dis ${H}libGL.dylib.nm
run gleng $AD/stock_gleng_GLEngine.dis $W/GLEngine/ppc/ledger.tsv ${H}gleng_GLEngine.dis ${H}gleng_GLEngine.nm $W/GLEngine/ppc/hand/ledger.tsv
run glprog ra_out/stock_glprog.dis $W/libGLProgrammability/ppc/ledger.tsv ${H}libGLProgrammability.dylib.dis ${H}libGLProgrammability.dylib.nm $W/libGLProgrammability/ppc/landing_pads/ledger.tsv
run gld ra_out/stock_gld.dis $W/ATIRadeonX1000GLDriver/ppc/ledger.tsv ${H}gld_ATIRadeonX1000GLDriver.dis ${H}gld_ATIRadeonX1000GLDriver.nm
echo RADONE
