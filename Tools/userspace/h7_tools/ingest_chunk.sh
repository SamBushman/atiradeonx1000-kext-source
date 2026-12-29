#!/bin/bash
# ingest_chunk.sh TAG DIR LEDGER_REL ADDRCHK_LINE NOTE SPECDESC : GLEngine chunk native ingest + stale/CCP release + unlist (fork H Dec 28)
T=$1; X=$2; LED=$3; AC=$4; NOTE=$5; SD=$6; cd $HOME/g5logs/proof_ledger/h7
W=$HOME/g5logs/proof_ledger/wt/Userspace/proof_inputs
cp $W/../PROOF_LEDGER.tsv /tmp/PL_before_$T.tsv
echo "$AC" > $X/addrchk.txt
awk -F'\t' '$10=="PASS"{print $1}' $X/eval.tsv > /tmp/pass_$T.txt
awk -F'\t' '$10=="PASS"{print $1}' $X/eval.tsv | while read n; do echo "$n $(grep -P "^GLEngine\t$n\t" $W/../PROOF_LEDGER.tsv | cut -f6)"; done > $X/prior_state.txt
./ingest_gle3.sh $T $X $X/eval.tsv "$SD" "$NOTE" 2>&1 | tail -3 | cut -c1-120
python3 unlist.py GLEngine $X/eval.tsv
python3 - $T <<'PY'
import os,sys
W=os.path.expanduser('~/g5logs/proof_ledger/wt/Userspace/proof_inputs')
P=set(open('/tmp/pass_%s.txt'%sys.argv[1]).read().split())
for fn in ('image_stale.tsv','controls_pending.tsv','no_control_pair.tsv'):
    L=open(W+'/'+fn).read().split('\n')
    rm=[l for l in L if l.split('\t')[0]=='GLEngine' and len(l.split('\t'))>1 and l.split('\t')[1] in P]
    print(fn,'released',len(rm),[l.split('\t')[1] for l in rm])
    open(W+'/'+fn,'w').write('\n'.join(l for l in L if l not in rm))
PY
mkdir -p $W/runs/$T/launch_listing; cp $X/ledger.tsv $W/runs/$T/launch_listing/; cp $X/addrchk.txt $W/runs/$T/addrchk.txt; cp $X/head.legs $X/same.legs $X/rot.legs $X/spec.txt $W/runs/$T/
cd $HOME/g5logs/proof_ledger/wt; python3 Tools/userspace/proof_ledger.py 2>&1 | grep -E "^  strict .* = |COVERED-CONTROLS-PENDING +[0-9]|RETURN-UNVERIFIED \(credited|ERROR|refus|Traceback" | cut -c1-200
diff <(cut -f1,2,6 /tmp/PL_before_$T.tsv) <(cut -f1,2,6 Userspace/PROOF_LEDGER.tsv) | grep '^[<>]' | sed 's/GLEngine\t//'
