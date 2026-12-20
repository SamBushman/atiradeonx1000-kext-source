#!/bin/sh
# build_glprog_image.sh - build ONLY the renamed libGLProgrammability image (the GLSL compiler) from the CURRENT corpus on the Tiger G5.
#   sh Tools/userspace/build_glprog_image.sh [ssh-host=G5] [out-dir-on-dev=~/g5logs/us_images]   (run from the repository root)
# Result: ~/rung3/us_<sha>/glprog/libGLProgrammability.dylib (stock install name; use through DYLD_LIBRARY_PATH) - same steps as the glprog arm of build_userspace_images.sh.
H=${1:-G5}; EV=${2:-$HOME/g5logs/us_images}; SHA=$(git rev-parse --short HEAD) || exit 2
TIGER=${TIGER:-$HOME/Documents/ATI-X1900-Decomp/tiger-hd-pull}; LINK=${LINK:-$HOME/Documents/ATI-X1900-Decomp/work-bugwf/link}
GLH=${GLH:-$EV/glhdr}; mkdir -p "$EV" "$GLH"
[ -f "$GLH/gl.h" ] || scp -q $H:/System/Library/Frameworks/OpenGL.framework/Headers/gl.h $H:/System/Library/Frameworks/OpenGL.framework/Headers/glext.h "$GLH/" || exit 2
export GL_HEADERS=$GLH SCRATCH_LINK=$LINK
n=glprog; d="$EV/${n}_link"; out=libGLProgrammability.dylib; rm -rf "$d"
python3 Tools/userspace/link_corpus.py Userspace/libGLProgrammability/ppc "$TIGER/libGLProgrammability.dylib" "$LINK/glprog_data.tsv" "$d" --config Tools/userspace/link_config/glprog.json > "$EV/$n.link.log" 2>&1 || { echo "link_corpus FAILED"; tail -8 "$EV/$n.link.log"; exit 1; }
python3 Tools/userspace/fix_link_tree.py "$d" >> "$EV/$n.link.log" 2>&1 || { echo "fix_link_tree FAILED"; tail -5 "$EV/$n.link.log"; exit 1; }
tar czf "$EV/$n.tgz" -C "$EV" "${n}_link" && scp -q "$EV/$n.tgz" $H:rung3/us_$SHA.$n.tgz || { echo "ship FAILED"; exit 1; }
ssh $H "cd rung3 && mkdir -p us_$SHA && cd us_$SHA && rm -rf $n ${n}_link && tar xzf ../us_$SHA.$n.tgz && mv ${n}_link $n && cd $n && (PATH=/usr/local/opt/ld64/bin:\$PATH sh build.sh $out > ../$n.build.log 2>&1; echo \$? > ../$n.build.rc) </dev/null"
if [ "$(ssh $H cat rung3/us_$SHA/$n.build.rc)" = 0 ] && ssh $H "test -s rung3/us_$SHA/$n/$out"; then sh Tools/userspace/warn_gate.sh $H rung3/us_$SHA/$n.build.log || exit 1; echo "BUILT $n: ~/rung3/us_$SHA/$n/$out"; else echo "$n: host build FAILED"; ssh $H "tail -8 rung3/us_$SHA/$n.build.log"; exit 1; fi
