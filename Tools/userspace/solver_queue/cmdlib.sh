# fork H: the ONE command builder shared by run_all10.sh and preflight.sh. build_cmd FIELD5 TRIALS [MODE]  (FIELD5 = the tsv's 5th column only; never the 6th class column)
build_cmd() {
  _c=$(echo "$1" | sed 's#FNFUZZ_BIN=[^ ]* ##; s#solver_run.sh#solver_run_d230s.sh#; s# [0-9][0-9]*$# '"$2"'#')
  case "$_c" in *" $2") ;; *) echo "BUILD_CMD FAIL: trials not set: $_c" >&2; return 1;; esac
  if [ -n "$3" ] && [ "$3" != real ]; then echo "$_c $3"; else echo "$_c"; fi
}
# count_trials OUTFILE -> number of AT/DT trial lines
count_trials() { grep -ac '^AT\|^DT' "$1" 2>/dev/null || echo 0; }
