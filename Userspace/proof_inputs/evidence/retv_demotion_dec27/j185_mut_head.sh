ulimit -u 280; export PATH=/usr/local/bin:$PATH
U=$HOME/rung3; F=$U/fnf_F; O=$U/gld6/mutglp_head; mkdir -p $O; cd $F || exit 1
SB=$U/us_f7e3be71/sbs/libGLProgrammability.dylib
m=$(md5 -q $SB); [ "$m" = 17b6fbb0583d1ae108e00a0e9f4421c4 ] || { echo "GATE FAIL $m" > $O/INVALID; exit 1; }
echo "$(date "+%b %d %H:%M:%S") pid=$$ j185 glprog mutation controls on the HEAD sbs image 17b6fbb0 (coordinator ruling Dec 27; j73_mut0 ran on old eb5673b6): the 20 functions with a working mutant, same mutpatch2 order, head addresses remapped from sbs/nm.txt by name (fork H)" >> $U/inflight.txt
export FNFUZZ_BIN=$U/g181_g1/fnfuzz_stubfn_cov17 IMG=$SB
for t in rz ctx imp; do
  mkdir -p d_inproc/ip_glprogh4_${t}H
  python3 - $U/us_f7e3be71/sbs/nm.txt d_inproc/ip_glprogh4_${t}R/real.tsv d_inproc/ip_glprogh4_${t}H/real.tsv <<'PY'
import sys
nm={}
for l in open(sys.argv[1]):
    p=l.split()
    if len(p)==3 and p[1] in 'tT': nm[p[2]]=p[0].lstrip('0') or '0'
out=[]
for l in open(sys.argv[2]):
    f=l.rstrip('\n').split('\t')
    if l.startswith('#anchor'):
        if f[1] in nm: f[3]=nm[f[1]]
        out.append('\t'.join(f)); continue
    if l.startswith('#'): out.append(l.rstrip('\n')); continue
    if f[1] in nm: f[3]=nm[f[1]]; out.append('\t'.join(f))
open(sys.argv[3],'w').write('\n'.join(out)+'\n')
PY
done
: > $O/summary0.tsv
mi=$O/mut_head.dylib
awk 'NR==FNR{n[$1]=1;next} ($1 in n)' $U/gld6/mutglp2/rows20.txt $U/gld6/mutglp2/pairs_even.txt | while read nm t; do
  L=d_inproc/ip_glprogh4_${t}H/real.tsv; export LISTTYPE=${t}H
  row=$(awk -F'\t' -v n=$nm '$2==n{print $4" "$5; exit}' $L); [ -n "$row" ] || { echo "$nm NOROW" >> $O/summary0.tsv; continue; }
  set -- $row; ra=$1; sz=$2; i=0; res=""
  while [ $i -lt 6 ]; do
    p=$(python3 $F/mutpatch2.py $SB $ra $sz $mi $i 2>&1) || { res="$res NOCAND[$p]"; break; }
    MUTIMG=$mi sh solver_run_mut_h4.sh $nm $t - - 100 mut < /dev/null > $O/$nm.digest 2>&1
    for e in out err tsv; do mv d_solver/out/$nm.mut.$e $O/$nm.mut.$i.$e 2>/dev/null; done
    f=$O/$nm.mut.$i.out
    dt=$(grep -a -c "^DT " $f); bd=$(grep -a "^DT " $f | grep -a "stock st=0 " | grep -a -c "rebuilt st=0 ")
    s0=$(grep -a "^\(DT\|AT\) " $f | grep -a -c "stock st=0 ")
    res="$res try$i[$p] DT=$dt DTbothnormal=$bd stocknormal=$s0;"
    if [ $dt -ge 20 ] && [ $bd -ge 20 ] && [ $s0 -ge 20 ]; then res="$res PASS"; break; fi
    i=$((i+1))
  done
  echo "$nm $t $res" >> $O/summary0.tsv
done
touch $O/DONE0
echo "$(date "+%b %d %H:%M:%S") j185 done" >> $U/inflight.txt
