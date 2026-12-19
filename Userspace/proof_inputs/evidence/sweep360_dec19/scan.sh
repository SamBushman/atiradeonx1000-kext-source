cd ~/atiradeonx1000-kext-source/Userspace
for d in GLEngine ATIRadeonX1000GLDriver ATIRadeonX1000GA ATIRadeonX1000VADriver libGL libGLProgrammability; do
  [ -d $d/ppc ] || continue
  cd $d/ppc
  for f in part_*.c; do gcc -fsyntax-only -m32 -Wdouble-promotion $f 2>&1 | grep -a "when passing argument" | sed "s#^#$d/#" ; done > ~/g5logs/proof_ledger/sweep360/$d.txt 2>&1
  cd ../..
  echo "$d done $(wc -l < ~/g5logs/proof_ledger/sweep360/$d.txt)" >> ~/g5logs/proof_ledger/sweep360/progress.txt
done
