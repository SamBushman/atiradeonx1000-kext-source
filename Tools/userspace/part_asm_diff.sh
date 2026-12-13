#!/bin/sh
# part_asm_diff.sh <corpus> <tree_before> <tree_after> <part_NNN.c>... (issue #324 batch gate)
# Compiles the named parts of BOTH trees to assembly (-S, gcc 4.0.1 with the build's CFLAGS, nothing assembled/linked/installed) on the host and
# compares per function: instruction count, stfd/stmw/lmw/stwu counts (the #313 frame lesson). Prints one line per changed function; exit 1 on any function that gained a frame or stfd/lmw.
which=${1:?corpus}; A=$(cd "${2:?before}" && pwd); B=$(cd "${3:?after}" && pwd); shift 3; H=${H:-G5}
TIGER=${TIGER:-$HOME/Documents/ATI-X1900-Decomp/tiger-hd-pull}; LINK=${LINK:-$HOME/Documents/ATI-X1900-Decomp/work-bugwf/link}
EV=$HOME/g5logs/pad_$$; mkdir $EV || exit 3; GLH=${GLH:-$HOME/g5logs/us_images/glhdr}; export GL_HEADERS=$GLH SCRATCH_LINK=$LINK
case $which in
 glprog) dir=libGLProgrammability; stock=$TIGER/libGLProgrammability.dylib; data=$LINK/glprog_data.tsv; cfg=glprog.json;;
 *) echo "corpus $which not wired"; exit 2;; esac
for side in A B; do
  eval T=\$$side; d=$EV/${side}_link
  ( cd "$T" && python3 Tools/userspace/link_corpus.py "Userspace/$dir/ppc" "$stock" "$data" "$d" --config "Tools/userspace/link_config/$cfg" > "$EV/$side.log" 2>&1 && python3 Tools/userspace/fix_link_tree.py "$d" >> "$EV/$side.log" 2>&1 ) || { echo "link $side failed: $EV/$side.log"; exit 1; }
  tar czf "$EV/$side.tgz" -C "$EV" ${side}_link && scp -q "$EV/$side.tgz" $H:rung3/pad_$$_$side.tgz || exit 1
  ssh $H "cd rung3 && mkdir pad_$$_$side && cd pad_$$_$side && tar xzf ../pad_$$_$side.tgz && cd ${side}_link && CFL=\$(sed -n 's/^CFLAGS=//p' build.sh | head -1 | sed 's/^\"//; s/\"\$//') && for f in $*; do XF=; grep -qw vec16 \$f && XF=-maltivec; nice gcc \$CFL \$XF -S -o \$f.s \$f 2>>../cc.err || echo COMPILEFAIL \$f; done; tar czf ../out.tgz *.s" </dev/null && scp -q $H:rung3/pad_$$_$side/out.tgz $EV/$side.out.tgz && mkdir $EV/$side.s && tar xzf $EV/$side.out.tgz -C $EV/$side.s || exit 1
done
python3 - "$EV" "$@" <<'PY'
import sys,re,os,glob
ev=sys.argv[1]; parts=sys.argv[2:]; bad=0
def load(side,p):
    fn={};cur=None
    for l in open(f'{ev}/{side}.s/{p}.s',errors='replace'):
        m=re.match(r'^(_?[A-Za-z0-9_$.]+):',l)
        if m and not m.group(1).startswith('L') : cur=m.group(1); fn[cur]=[]; continue
        if cur and l.startswith('\t') and not l.startswith('\t.'): fn[cur].append(l.split()[0])
    return fn
for p in parts:
    a=load('A',p); b=load('B',p)
    for k in sorted(set(a)|set(b)):
        x=a.get(k); y=b.get(k)
        if x is None or y is None: print(p,k,'ONLY-IN','A' if y is None else 'B'); bad+=1; continue
        if x==y: continue
        cnt=lambda L,o: sum(1 for i in L if i==o)
        d=len(y)-len(x); fr={o:(cnt(x,o),cnt(y,o)) for o in ('stfd','stmw','lmw','stwu')}
        flag='' if all(v[0]==v[1] for v in fr.values()) else ' FRAME/STFD CHANGE'
        if flag: bad+=1
        print(p,k,'delta',d,fr,flag)
print('functions-checked parts',len(parts),'flagged',bad)
sys.exit(1 if bad else 0)
PY
