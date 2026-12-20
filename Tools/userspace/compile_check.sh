#!/bin/sh
# compile_check.sh <gld|gleng|glprog|libgl|ga|va|all> <tree> [host=G5]   (issue #324/#335 standing requirement)
# COMPILE-ONLY check of one corpus (or all six) of the repository TREE before a commit goes into an image chain: generates the same link tree the image build uses
# (link_corpus.py + fix_link_tree.py, so the rewrites that unwrap `((int (*)())f)` casts etc. are applied), ships it to the host and compiles every part_*.c / x_*part_*.c
# with the build's own CFLAGS (gcc 4.0.1, -arch ppc, -maltivec for vec16 files) using -fsyntax-only: no assembling, no link, nothing is installed or run.
# Prints `OK <corpus> (<n> files)` or `FAIL <corpus>` with the compiler errors; exit 1 if any corpus fails. -fsyntax-only does not see errors that only the code generator
# reports (inline-asm constraints, register pressure): the image build remains the final check.
# Evidence/scratch: ~/g5logs/cc_<pid> (dev), ~/rung3/cc_<pid>_<corpus> (host). Needs the stock binaries and Ghidra data as build_*_image.sh does.
which=${1:?corpus}; T=$(cd "${2:?tree}" && pwd); H=${3:-G5}
TIGER=${TIGER:-$HOME/Documents/ATI-X1900-Decomp/tiger-hd-pull}; LINK=${LINK:-$HOME/Documents/ATI-X1900-Decomp/work-bugwf/link}
EV=$HOME/g5logs/cc_$$; mkdir $EV || exit 3; GLH=${GLH:-$HOME/g5logs/us_images/glhdr}; mkdir -p "$GLH"
[ -f "$GLH/gl.h" ] || scp -q $H:/System/Library/Frameworks/OpenGL.framework/Headers/gl.h $H:/System/Library/Frameworks/OpenGL.framework/Headers/glext.h "$GLH/" || exit 2
export GL_HEADERS=$GLH SCRATCH_LINK=$LINK
spec() { # name corpusdir stock data config
  case $1 in
    gld)    echo "ATIRadeonX1000GLDriver $TIGER/ATIRadeonX1000GLDriver.bundle.bin ${GLD_GHIDRA_DATA:-$LINK/gld_data.tsv} gld.json";;
    gleng)  echo "GLEngine $TIGER/GLEngine.bundle.bin ${GLENGINE_GHIDRA_DATA:-$EV/gleng_data.tsv} gleng.json";;
    glprog) echo "libGLProgrammability $TIGER/libGLProgrammability.dylib $LINK/glprog_data.tsv glprog.json";;
    libgl)  echo "libGL $TIGER/libGL.dylib $LINK/libgl_data.tsv libGL.json";;
    ga)     echo "ATIRadeonX1000GA $TIGER/ATIRadeonX1000GA.plugin.bin $LINK/ga_data.tsv ga.json";;
    va)     echo "ATIRadeonX1000VADriver $TIGER/ATIRadeonX1000VADriver.bundle.bin $LINK/va_data.tsv va.json";;
  esac; }
rc=0
for n in $([ "$which" = all ] && echo gld gleng glprog libgl ga va || echo $which); do
  set -- $(spec $n); dir=$1; stock=$2; data=$3; cfg=$4; d=$EV/${n}_link
  if [ $n = gleng ] && [ ! -f "$data" ]; then xz -dc "$T/Userspace/GLEngine/ppc/ghidra/gleng_data.tsv.xz" > "$EV/gleng_data.tsv" && xz -dc "$T/Userspace/GLEngine/ppc/ghidra/gleng_data.tsv.syms.xz" > "$EV/gleng_data.tsv.syms" || { echo "FAIL $n (no Ghidra data)"; rc=1; continue; }; fi
  if [ $n = gld ] && [ ! -f "$data" ]; then xz -dc "$T/Userspace/ATIRadeonX1000GLDriver/ppc/ghidra/gld_data.tsv.xz" > "$EV/gld_data.tsv" || { echo "FAIL $n (no Ghidra data)"; rc=1; continue; }; data=$EV/gld_data.tsv; fi
  ( cd "$T" && python3 Tools/userspace/link_corpus.py "Userspace/$dir/ppc" "$stock" "$data" "$d" --config "Tools/userspace/link_config/$cfg" > "$EV/$n.link.log" 2>&1 && python3 Tools/userspace/fix_link_tree.py "$d" >> "$EV/$n.link.log" 2>&1 ) || { echo "FAIL $n (link tree: see $EV/$n.link.log)"; tail -3 "$EV/$n.link.log"; rc=1; continue; }
  tar czf "$EV/$n.tgz" -C "$EV" ${n}_link && scp -q "$EV/$n.tgz" $H:rung3/cc_$$_$n.tgz || { echo "FAIL $n (ship)"; rc=1; continue; }
  out=$(ssh $H "cd rung3 && mkdir cc_$$_$n && cd cc_$$_$n && tar xzf ../cc_$$_$n.tgz && cd ${n}_link && CFL=\$(sed -n 's/^CFLAGS=//p' build.sh | head -1 | sed 's/^\"//; s/\"\$//') && cnt=0 && fail=0 && for f in part_*.c x_*part_*.c; do [ -f \$f ] || continue; cnt=\$((cnt+1)); XF=; grep -qw vec16 \$f && XF=-maltivec; nice gcc \$CFL \$XF -S -o /dev/null \$f 2>> ../cc.err || { echo \"COMPILE FAIL \$f\"; fail=\$((fail+1)); }; done; echo \"files=\$cnt fail=\$fail\"; ab=\$(grep -c 'will abort' ../cc.err); echo \"will_abort=\$ab\"; [ \$ab = 0 ] || { grep -B1 'will abort' ../cc.err | head -12; echo 'COMPILE FAIL will-abort'; }; grep -a 'error' ../cc.err | head -12" </dev/null 2>&1)
  if echo "$out" | grep -q "fail=0" && echo "$out" | grep -q "will_abort=0"; then echo "OK $n ($(echo "$out" | sed -n 's/^files=\([0-9]*\).*/\1/p') files)"; else echo "FAIL $n"; echo "$out"; rc=1; fi
done
exit $rc
