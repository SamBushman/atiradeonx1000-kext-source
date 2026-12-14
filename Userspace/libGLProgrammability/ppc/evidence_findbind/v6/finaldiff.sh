# usage (dev box, repo root): finaldiff.sh SHA PREV_SHA  - image_function_diff of the new image vs a previous one (both via G5 otool)
D=$HOME/g5logs/dec12_f/idiff; for s in $1 $2; do [ -s $D/$s.dis ] || ssh G5 "otool -tV ~/rung3/us_$s/sbs/libGLProgrammability.dylib" > $D/$s.dis; done
python3 Tools/userspace/image_function_diff.py $D/$2.dis $D/$1.dis --show 3
