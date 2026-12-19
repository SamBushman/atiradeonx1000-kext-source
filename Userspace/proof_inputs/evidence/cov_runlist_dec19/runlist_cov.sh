#!/bin/sh
# runlist_cov.sh LISTFILE OUTDIR : cols fn addr type nm cmd tag. Like runlist.sh but records block coverage (fork H Dec 19).
# Preflight: unique tag.mode per command. Smoke (2 trials) of first+last: out has AT/DT AND covout written non-empty. Post-run: .out count == N and
# covout count == N and every covout non-empty, else POSTCHECK FAIL (no DONE marker, INVALID marker written).
cd $HOME/rung3/fnf_F || exit 1
L=$1; O=$2; mkdir -p $O/smoke $O/cov
awk -F'\t' '{n=split($5,a," "); k=$6"."a[n]; if(k in s){print "DUP OUTPUT NAME " k; bad=1} s[k]=1} END{exit bad}' $L > $O/preflight.txt 2>&1 || { echo "PREFLIGHT FAIL: duplicate output names" >> $O/preflight.txt; : > $O/INVALID; exit 1; }
N=$(wc -l < $L)
for pick in 1 $N; do
  sed -n "${pick}p" $L | while IFS="	" read fn addr ty nm cmd tag; do
    m=$(echo "$cmd" | awk '{print $NF}'); sc=$(echo "$cmd" | sed 's/ - 100 / - 2 /')
    SC=$O/smoke/$tag.$m.covout; rm -f $SC
    FNFUZZ_COVBLOCKS=$PWD/blocks_${ty}h.tsv FNFUZZ_COVOUT=$PWD/$SC sh -c "$sc" < /dev/null > $O/smoke/$tag.$m.digest 2>&1
    if [ -s d_solver/out/$fn.$m.out ] && grep -aq "^AT\|^DT" d_solver/out/$fn.$m.out && [ -s $SC ]; then echo "smoke ok (out+covout) $tag.$m" >> $O/preflight.txt; rm -f d_solver/out/$fn.$m.out d_solver/out/$fn.$m.err d_solver/out/$fn.$m.tsv
    else echo "SMOKE FAIL $tag.$m (out or covout missing/empty)" >> $O/preflight.txt; exit 1; fi
  done || { : > $O/INVALID; exit 1; }
done
grep -q "SMOKE FAIL" $O/preflight.txt && { : > $O/INVALID; exit 1; }
while IFS="	" read fn addr ty nm cmd tag; do
  m=$(echo "$cmd" | awk '{print $NF}')
  FNFUZZ_COVBLOCKS=$PWD/blocks_${ty}h.tsv FNFUZZ_COVOUT=$PWD/$O/cov/$tag.$m.covout sh -c "$cmd" < /dev/null > $O/$tag.$m.digest 2>&1
  for e in out err tsv; do mv d_solver/out/$fn.$m.$e $O/$tag.$m.$e 2>/dev/null; done
done < $L
c=$(ls $O/*.out 2>/dev/null | wc -l); cv=$(ls $O/cov/*.covout 2>/dev/null | wc -l)
empty=0; for f in $O/cov/*.covout; do [ -s "$f" ] || empty=$((empty+1)); done
if [ "$c" -eq "$N" ] && [ "$cv" -eq "$N" ] && [ "$empty" -eq 0 ]; then echo "POSTCHECK ok out $c/$N covout $cv/$N empty 0" >> $O/preflight.txt; : > $O/DONE
else echo "POSTCHECK FAIL out $c covout $cv of $N, empty covout $empty" >> $O/preflight.txt; : > $O/INVALID; fi
