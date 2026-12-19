#!/bin/sh
# preflight.sh CMDSFILE [TYPECOL=3]: refuse to launch a chain on a setup-failure class (fork H, Dec 19). Checks per cmds row: spec exists (specs or specs_cu), HELPERS file has numeric ids, listing row exists (LISTTYPE or type), name <96 chars (or aliased), ARENA/GMHEAP <=512/<=... , blocks files exist. Exit 1 + log on any failure.
cd $HOME/rung3/fnf_F || exit 1
F=${1:?}; BAD=0
while IFS="	" read row addr typ nm cmd rest; do
  spec=$(echo "$cmd" | sed -n "s/.* \([A-Za-z0-9_.]*\.spec\) - [0-9]*.*/\1/p")
  if [ -n "$spec" ] && [ ! -f d_solver/specs/$spec ] && [ ! -f d_solver/specs_cu/$spec ]; then echo "PREFLIGHT FAIL $F: spec $spec missing ($nm)"; BAD=1; fi
  h=$(echo "$cmd" | sed -n "s/.*HELPERS=\([^ ]*\).*/\1/p" | sed "s#\$HOME#$HOME#")
  if [ -n "$h" ]; then [ -f "$h" ] || { echo "PREFLIGHT FAIL $F: helpers $h missing"; BAD=1; }; awk -F"\t" "\$1 !~ /^[0-9]+\$/ && \$1 !~ /^#/{print \"PREFLIGHT FAIL non-numeric helper id \" \$1; bad=1} END{exit bad}" "$h" || BAD=1; fi
  lt=$(echo "$cmd" | sed -n "s/.*LISTTYPE=\([a-z]*\).*/\1/p"); [ -z "$lt" ] && lt=$typ
  L=d_inproc/ip_glprogh354_$lt/real.tsv; [ -f d_solver/alias.map ] && N=$(awk -F"\t" -v n="$nm" "\$1==n{print \$2}" d_solver/alias.map) ; [ -z "$N" ] && N=$nm
  { [ -n "$h" ] && awk -F"\t" -v n="$nm" "\$2==n{f=1} END{exit !f}" $h; } || awk -F"\t" -v n="$N" "\$2==n{f=1} END{exit !f}" $L || { echo "PREFLIGHT FAIL $F: listing row $N not in $L"; BAD=1; }
  [ ${#nm} -ge 96 ] && [ -z "$(awk -F"\t" -v n="$nm" "\$1==n" d_solver/alias.map)" ] && { echo "PREFLIGHT FAIL $F: name >=96 chars not aliased: $nm"; BAD=1; }
  for v in ARENA_KB GMHEAP_KB; do x=$(echo "$cmd" | sed -n "s/.*FNFUZZ_$v=\([0-9]*\).*/\1/p"); [ -n "$x" ] && [ "$x" -gt 512 ] && { echo "PREFLIGHT FAIL $F: $v=$x >512"; BAD=1; }; done
  bin=$(echo "$cmd" | sed -n "s/.*FNFUZZ_BIN=\([^ ]*\).*/\1/p" | sed "s#~#$HOME#"); [ -n "$bin" ] && { [ -x "$bin" ] || { echo "PREFLIGHT FAIL $F: binary $bin missing"; BAD=1; }; }
done < $F
[ $BAD = 0 ] && echo "PREFLIGHT OK $F" || exit 1
