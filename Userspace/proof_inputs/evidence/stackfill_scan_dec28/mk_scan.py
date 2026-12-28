import collections,math
A=[l.rstrip('\n').split('\t') for l in open('covaudit/audit2.tsv') if not l.startswith('#')]
strict={l.split('\t')[1] for l in open('../wt/Userspace/PROOF_LEDGER.tsv') if l.startswith('GLEngine\t') and l.split('\t')[5] in ('VERIFIED-DIFFERENTIAL','DEVIATION-TESTED')}
by=collections.defaultdict(list)
for a in A:
    if a[1] in strict and 'superseded' not in a[0]: by[a[1]].append((int(a[3]),a[0]))
g=collections.OrderedDict(); miss=[]
for r in sorted(strict):
    c=by.get(r)
    if not c: miss.append(r); continue
    c.sort(key=lambda x:(-x[0],x[1])); g.setdefault(c[0][1],[]).append(r)
print('strict GLEngine rows',len(strict),'mapped',sum(len(v) for v in g.values()),'dirs',len(g),'unmapped',len(miss))
open('scan_unmapped.txt','w').write('\n'.join(miss)+'\n')
open('scan_dirs.tsv','w').write('\n'.join('%s\t%s'%(d,','.join(r)) for d,r in g.items())+'\n')
dirs=list(g.items()); K=6; per=math.ceil(len(dirs)/K)
HEAD=open('j318.sh').read().split('one() {')[0]
HEAD=HEAD.replace('stackfill318','scan%(N)s').replace('j318','jSCAN%(N)s').replace('STACKFILL reruns (G Dec 28 ~03:55, coordinator approved)','empirical STACKFILL exposure scan (coordinator Dec 28): stock-vs-stockcopy, plain, STACKFILL=0 vs 5a5a5a5a, original credit env/seeds/ledger rows')
BODY='''one() { # TAG SRCDIR ROWS
  T=$1; D=$GP/$2; ROWS=$3; P=$O/$T; mkdir -p $P
  [ -f $D/head.legs ] || { echo "no head.legs in $D" > $P/SKIP; touch $P/DONE; return; }
  N=$(sed -n 's/^args=.* \\([0-9][0-9]*\\)$/\\1/p' $D/head.legs)
  awk -F'\\t' -v rows=",$ROWS," '/^#/{print;next} index(rows, ","$2",")>0{print}' $D/ledger.tsv > $P/ledger.tsv
  awk -F'\\t' 'BEGIN{OFS="\\t"} /^#anchor/{$4=$3; print; next} /^#/{print;next}{$4=$3; print}' $P/ledger.tsv > $P/same.tsv
  awk -F'\\t' '/^#anchor/{if($3!=$4)bad=1;next} /^#/{next}{if($3!=$4)bad=1} END{exit bad}' $P/same.tsv || { echo same-addr-assert-failed > $P/INVALID; return; }
  grep '^FNFUZZ_' $D/head.legs | grep -v -E '^FNFUZZ_(COVBLOCKS|COVOUT|STACKFILL2?)=' | sed 's/^/export /' > $P/env.sh
  echo "rows=$ROWS trials=$N src=$D" > $P/info.txt
  . $P/env.sh
  for f in 0 5; do if [ $f = 0 ]; then FF="FNFUZZ_STACKFILL=0"; else FF="FNFUZZ_STACKFILL=5a5a5a5a"; fi
    env $FF FNFUZZ_LISTDIFFS=2 $U/fnf_F/legrun.sh $P/F$f.legs $C/fnfuzz_cov $P/same.tsv $ST $O/stockcopy $N > $P/F$f.out 2> $P/F$f.err; echo $? > $P/F$f.rc
  done
  touch $P/DONE
}
'''
for k in range(K):
    ch=dirs[k*per:(k+1)*per]
    s=HEAD%{'N':'%d'%(320+k),'OUT':'x'} if False else HEAD.replace('%(OUT)s','x')
    s=HEAD.replace('scan%(N)s','scan%d'%(320+k)).replace('jSCAN%(N)s','j%d'%(320+k))
    s+=BODY
    for i,(d,r) in enumerate(ch): s+='one s%02d %s %s\n'%(i,d,','.join(r))
    s+='echo "$(date "+%%b %%d %%H:%%M:%%S") j%d done" >> $U/inflight.txt\ntouch $O/DONE\n'%(320+k)
    open('j%d.sh'%(320+k),'w').write(s); print('j%d'%(320+k),len(ch),'dirs',sum(len(r) for d,r in ch),'rows')
