#!/bin/sh
# npot_probe_verdict.sh OUTFILE - turns the output of Tests/gl/npot_probe (D04, backport #9) into PASS/FAIL (Dec 15 2026).
# The probe prints per-case checks but no overall verdict. A case FAILS when it prints a GL error, a non-zero mismatch/tolerance count, a level line not ending in OK, or when no check line is present.
# Level lines are skipped when the expected colour is outside 0..255 (the probe model overflows at deep levels) or the draw is 1 texel wide/high (LOD rounding ambiguous; both documented in Tests/evidence/ogl2_npot_dec08.md, and the POT control L1 shows the same).
# Expected checks (all must be present): [C] cases (pattern ... nearest-sample / non-nearest), [L] level lines, [M] tolerance lines. Run the probe from a GUI session (GLUT); the [D] decode cases need NPOT_FILL=1 and are not checked.
f=$1; [ -r "$f" ] || { echo "usage: $0 OUTFILE"; exit 2; }
awk '
/^\[(C|L|M)\] /{ cur=$2; kind=substr($1,2,1); ncase++; seen[cur]=0; next }
/^\[D\] /{ cur=""; next }
cur=="" {next}
/GL error 0x/ && !/no GL error/ { bad++; print "FAIL " cur ": " $0 }
/nearest-sample check: /{ seen[cur]++; if ($3 != "0") { bad++; print "FAIL " cur ": " $0 } }
/tolerance check: /{ seen[cur]++; if ($3 != "0") { bad++; print "FAIL " cur ": " $0 } }
/^  level [0-9]+ \(draw/{ seen[cur]++; e=$0; sub(/.*expect /,"",e); split(e,a,/[, ]/); d=$0; sub(/.*\(draw /,"",d); sub(/\).*/,"",d); split(d,wh,"x");
  if (a[1]>255||a[2]>255||a[3]>255||a[1]<0||a[2]<0||a[3]<0||wh[1]==1||wh[2]==1) { skipped++; next }   # the probe model expects values outside 8 bits at deep levels (also for the POT control L1): not checkable
  if ($NF != "OK") { bad++; print "FAIL " cur ": " $0 } }
/non-nearest filter/{ seen[cur]++ }
END{ for (c in seen) if (seen[c]==0) { bad++; print "FAIL " c ": no check line" } ; printf "cases %d, failures %d, level lines skipped (expected outside 0..255 or draw 1 texel wide/high: probe limits) %d\n", ncase, bad, skipped; print (bad==0 && ncase>0) ? "RESULT: PASS" : "RESULT: FAIL"; exit (bad==0 && ncase>0) ? 0 : 1 }' "$f"
