#!/bin/sh
# runlist_cov2.sh LISTFILE OUTDIR : cols fn addr type nm cmd tag. runlist_cov.sh + GLOBAL REGISTRY (fork H Dec 19, coordinator order).
# All lists write to the shared d_solver/out/<fn>.<mode>.*, so two concurrently running lists must never share a <fn>.<mode> key.
# Registry ~/rung3/fnf_F/tag_registry.tsv: key<TAB>outdir<TAB>pid. Entries whose pid is dead are purged; a key registered by ANOTHER live outdir fails this run (INVALID).
# Smoke: out has AT/DT AND covout non-empty (first+last row). Post: .out count == N, covout count == N, none empty, else INVALID.
cd $HOME/rung3/fnf_F || exit 1
L=$1; O=$2; mkdir -p $O/smoke $O/cov
REG=$PWD/tag_registry.tsv; touch $REG
# purge dead entries
awk -F'\t' '{print $3}' $REG | sort -u | while read p; do [ -n "$p" ] && ! kill -0 $p 2>/dev/null && echo $p; done > $O/.dead
if [ -s $O/.dead ]; then grep -v -F -f $O/.dead $REG > $REG.tmp 2>/dev/null; mv $REG.tmp $REG; fi
awk -F'\t' '{n=split($5,a," "); k=$6"."a[n]; if(k in s){print "DUP OUTPUT NAME " k; bad=1} s[k]=1} END{exit bad}' $L > $O/preflight.txt 2>&1 || { echo "PREFLIGHT FAIL: duplicate output names" >> $O/preflight.txt; : > $O/INVALID; exit 1; }
awk -F'\t' '{n=split($5,a," "); print $1"."a[n]}' $L | sort -u > $O/.keys
CONF=$(awk -F'\t' -v o=$O 'NR==FNR{k[$1]=1;next} ($1 in k) && $2!=o {print $1" held by "$2" pid "$3}' $O/.keys $REG)
if [ -n "$CONF" ]; then echo "PREFLIGHT FAIL: cross-list <fn>.<mode> collision with a live list:" >> $O/preflight.txt; echo "$CONF" >> $O/preflight.txt; : > $O/INVALID; exit 1; fi
awk -v o=$O -v p=$$ '{print $1"\t"o"\t"p}' $O/.keys >> $REG
trap 'grep -v -F "	$O	$$" $REG > $REG.tmp.$$; mv $REG.tmp.$$ $REG' EXIT
N=$(wc -l < $L)
awk -F"\t" "{s=\"none\"; if (match(\$5, /FNFUZZ_STUBFN=[^ ]*/)) s=substr(\$5, RSTART, RLENGTH); print \$6\"\t\"s}" $L | sort -u > $O/stubs.txt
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
