# usage: mkub.sh SHA - retarget the #336 ledgers (ctl3/ub_one.tsv, g336/ub2_mis.tsv) to the image us_SHA from its nm (code offsets are absolute in the ledger, only the anchor makes a UNIFORM shift harmless;
# a function whose preceding code changed size moves relative to the anchor, then every gate runs the wrong address: 600/600 SIGBUS on 108004e8 before this step).
SHA=$1; cd $HOME/rung3/fnf_F || exit 1; P=d_f_r1/f13; L=$P/final_$SHA; mkdir -p $L
nm $HOME/rung3/us_$SHA/sbs/libGLProgrammability.dylib > $L/nm.txt
off() { grep -a " $1\$" $L/nm.txt | awk '{print $1}' | sed 's/^0*//'; }
AN=$(off _AddAtom); FC=$(off __ZN12BindingTable38FindClientUniformBindingLocationByNameEPKc); FU=$(off __ZN12BindingTable24FindUniformBindingByNameEPc)
[ -n "$AN" ] && [ -n "$FC" ] && [ -n "$FU" ] || { echo "offsets missing AN=$AN FC=$FC FU=$FU"; exit 2; }
[ -f $P/ctl3/ub_one_k325.tsv ] || cp $P/ctl3/ub_one.tsv $P/ctl3/ub_one_k325.tsv
[ -f $P/g336/ub2_mis_k325.tsv ] || cp $P/g336/ub2_mis.tsv $P/g336/ub2_mis_k325.tsv
T=$(printf '\t')
printf "#anchor${T}_AddAtom${T}97b85cd8${T}$AN\n184${T}BindingTable__FindClientUniformBindingLocationByName${T}97bb181c${T}$FC${T}264${T}pp${T}v\n" > $P/ctl3/ub_one.tsv
printf "#anchor${T}_AddAtom${T}97b85cd8${T}$AN\n183${T}BindingTable__FindUniformBindingByName${T}97bb17a8${T}$FC${T}116${T}pp${T}v\n184${T}BindingTable__FindClientUniformBindingLocationByName${T}97bb181c${T}$FU${T}264${T}pp${T}v\n" > $P/g336/ub2_mis.tsv
cp $P/ctl3/ub_one.tsv $L/ub_one.tsv; cp $P/g336/ub2_mis.tsv $L/ub2_mis.tsv
echo "AN=$AN FC=$FC FU=$FU" > $L/offsets336.txt; cat $L/offsets336.txt
