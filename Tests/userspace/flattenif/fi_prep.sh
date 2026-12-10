# usage: fi_prep.sh SHA  -> sbs image + nm + one-row ledger for _FlattenIf on the G5
SHA=$1; cd ~/rung3/us_$SHA && mkdir -p sbs && cd glprog && PATH=/usr/local/opt/ld64/bin:/usr/local/Cellar/ld64/97.17_2/bin:/usr/local/bin:$PATH INSTALL=$HOME/rung3/us_$SHA/sbs/libGLProgrammability.dylib sh build.sh ../sbs/libGLProgrammability.dylib > ../glprog.sbs.log 2>&1 </dev/null
cd ~/rung3/fnf_C; nm ~/rung3/us_$SHA/sbs/libGLProgrammability.dylib > nm_glps_$SHA.txt
A=`grep " _AddAtom$" nm_glps_$SHA.txt | awk '{sub(/^0+/,"",$1); print $1}'`; F=`grep " _FlattenIf$" nm_glps_$SHA.txt | awk '{sub(/^0+/,"",$1); print $1}'`
printf '#anchor\t_AddAtom\t97b85cd8\t%s\n1000\t_FlattenIf\t97c0b938\t%s\t3384\tpppp\tv\n' $A $F > fi_$SHA.tsv; cat fi_$SHA.tsv; md5 ~/rung3/us_$SHA/sbs/libGLProgrammability.dylib ~/rung3/us_$SHA/glprog/libGLProgrammability.dylib
