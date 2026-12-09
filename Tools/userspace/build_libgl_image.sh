#!/bin/sh
# build_libgl_image.sh - build ONLY the renamed libGL image (the OpenGL entry point stubs) from the CURRENT corpus on the Tiger G5.
#   sh Tools/userspace/build_libgl_image.sh [ssh-host=G5] [out-dir-on-dev=~/g5logs/us_images]   (run from the repository root)
# Result: ~/rung3/us_<sha>/libgl/libGL.dylib (stock install name; use through DYLD_LIBRARY_PATH) - same steps as the libgl arm of build_userspace_images.sh.
H=${1:-G5}; EV=${2:-$HOME/g5logs/us_images}; SHA=$(git rev-parse --short HEAD) || exit 2
TIGER=${TIGER:-$HOME/Documents/ATI-X1900-Decomp/tiger-hd-pull}; LINK=${LINK:-$HOME/Documents/ATI-X1900-Decomp/work-bugwf/link}
GLH=${GLH:-$EV/glhdr}; mkdir -p "$EV" "$GLH"
[ -f "$GLH/gl.h" ] || scp -q $H:/System/Library/Frameworks/OpenGL.framework/Headers/gl.h $H:/System/Library/Frameworks/OpenGL.framework/Headers/glext.h "$GLH/" || exit 2
export GL_HEADERS=$GLH SCRATCH_LINK=$LINK
n=libgl; d="$EV/${n}_link"; out=libGL.dylib; rm -rf "$d"
python3 Tools/userspace/link_corpus.py Userspace/libGL/ppc "$TIGER/libGL.dylib" "$LINK/libgl_data.tsv" "$d" --config Tools/userspace/link_config/libGL.json > "$EV/$n.link.log" 2>&1 || { echo "link_corpus FAILED"; tail -8 "$EV/$n.link.log"; exit 1; }
python3 Tools/userspace/fix_link_tree.py "$d" >> "$EV/$n.link.log" 2>&1 || { echo "fix_link_tree FAILED"; tail -5 "$EV/$n.link.log"; exit 1; }
tar czf "$EV/$n.tgz" -C "$EV" "${n}_link" && scp -q "$EV/$n.tgz" $H:rung3/us_$SHA.$n.tgz || { echo "ship FAILED"; exit 1; }
ssh $H "cd rung3 && mkdir -p us_$SHA && cd us_$SHA && rm -rf $n ${n}_link && tar xzf ../us_$SHA.$n.tgz && mv ${n}_link $n && cd $n && (PATH=/usr/local/opt/ld64/bin:\$PATH sh build.sh $out > ../$n.build.log 2>&1; echo \$? > ../$n.build.rc) </dev/null"
if [ "$(ssh $H cat rung3/us_$SHA/$n.build.rc)" = 0 ] && ssh $H "test -s rung3/us_$SHA/$n/$out"; then echo "BUILT $n: ~/rung3/us_$SHA/$n/$out"; else echo "$n: host build FAILED"; ssh $H "tail -8 rung3/us_$SHA/$n.build.log"; exit 1; fi
