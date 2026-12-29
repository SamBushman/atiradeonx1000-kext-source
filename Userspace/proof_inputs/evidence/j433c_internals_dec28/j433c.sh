export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
cd $HOME/rung3/gleng_pt || exit 1; H=$HOME/rung3/fnf_F/h7; U=$HOME/rung3
I=$U/gleng_ca8c5050/gleng_link/GLEngine_rebuilt
[ "$(md5 -q $I)" = 6a22a35c55f91e4cd1e4fb8a4831b442 ] || { echo wrong-image; exit 1; }
echo "$(date "+%b %d %H:%M:%S") pid=$$ j433c H typed rerun (RETNEED=ret_need_exact2.tsv) of the h7_f310 ledger/spec/blocks with the original job parameters, 100 trials, run + same-spec repeat; adds: r3/f1 compared for the REAL-RETURN rows demoted by d85ac4581 (fork H)" >> $U/inflight.txt
[ "$(md5 -q $H/specs28/fam_gleng_internals_v2.spec)" = 80cb58b174d24bbaf8757c0c058f210a ] || { echo wrong-spec; exit 1; }
export IMG=$I FNFUZZ_ARENA_KB=320
D=$H/led2310; mkdir -p $D
cp $H/rr11/int36u.tsv $D/gle310.tsv; cp $H/rr11/int36u_b.tsv $D/b310.tsv; cut -f1 $D/gle310.tsv | grep -v "^#" > $D/ids310.txt
echo "rows $(grep -vc '^#' $D/gle310.tsv) blocks $(wc -l < $D/b310.tsv)" >> $U/inflight.txt
# gate (F/H Dec 20): refuse a spec whose ptr/fnqp references an undefined type
python3 - $H/specs28/fam_gleng_internals_v2.spec <<'PYG' || { echo "j310 spec has undefined types" >> $U/inflight.txt; exit 1; }
import re,sys
t=open(sys.argv[1]).read(); d=set(re.findall(r'^type (\S+)',t,re.M))
u={m.group(1) for m in re.finditer(r'(?:ptr|share|fnqp\s+\S+\s+\S+)\s+([A-Z][A-Za-z0-9_]+)',t) if m.group(1) not in d and re.match(r'(EX|CX|FM)_',m.group(1))}
sys.exit(1 if u else 0)
PYG
RETNEED=$U/fnf_F/ret_need_exact2.tsv python3 $U/fnf_F/retchk.py $D/gle310.tsv GLEngine --fix $D/gle310_x2.tsv || exit 1
sh $U/fnf_F/retchk.sh $D/gle310_x2.tsv GLEngine || exit 1
sh gleng_pt_spec_nolc_legs.sh h7_f433c_310 $I $D/gle310_x2.tsv $D/b310.tsv $H/specs28/fam_gleng_internals_v2.spec next 100 > h7_f433c_310.log 2>&1
sh gleng_pt_spec_nolc_legs.sh h7_f433c_310rep $I $D/gle310_x2.tsv $D/b310.tsv $H/specs28/fam_gleng_internals_v2.spec next 100 > h7_f433c_310rep.log 2>&1
echo "$(date "+%b %d %H:%M:%S") j310 done" >> $U/inflight.txt
