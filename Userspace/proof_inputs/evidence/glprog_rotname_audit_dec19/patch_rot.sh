cd ~/rung3/fnf_F
G='[ "$M" = rot ] && [ -n "$ROTNAME" ] \&\& ! awk -F"\\t" -v n="$ROTNAME" '"'"'$2==n{f=1} END{exit !f}'"'"' $L \&\& { echo "FATAL ROTNAME $ROTNAME not in listing $L" >\&2; exit 3; }   # H Dec 19: fail loudly, no silent rotate'
for f in solver_run_*.sh d_solver/specs/solver_run_*.sh; do
  grep -q ROTNAME $f || continue
  grep -q 'FATAL ROTNAME' $f && continue
  grep -q "^grep '^#' \$L >" $f || { echo "SKIP(no anchor) $f"; continue; }
  cp -p $f $f.bak_prefatal
  sed "/^grep '^#' \$L >/i\\
$G" $f > $f.new && cat $f.new > $f && rm $f.new && echo patched $f
done
