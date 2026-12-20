#!/bin/sh
# legrun.sh LEGFILE BIN ARGS...  (Tiger/Leopard sh)
# Run one fnfuzz leg and record what produced it in LEGFILE (legs.env format, one file per leg: head.legs / same.legs / rot.legs):
#   binary=<path>   md5=<md5 of the binary>   seedoff_support=<count of FNFUZZ_SEEDOFF strings in the binary>
#   env FNFUZZ_*=value lines, sorted (the environment the binary actually sees, so wrap with `env $ENV ... legrun.sh ...`)
#   args: the ledger/stock/head image/trials argument list
#   spec_md5=<md5 of the FNFUZZ_GRAPHSPEC file the leg read>; the file itself is copied to LEGFILE.spec
# then exec the binary. Coordinator gate Dec 20 (SEEDOFF leg mismatch). No FNFUZZ knob is interpreted here.
LEG=$1; BIN=$2; shift 2
{
  echo "binary=$BIN"
  echo "md5=$(md5 -q "$BIN" 2>/dev/null || md5sum "$BIN" | cut -d' ' -f1)"
  echo "seedoff_support=$(strings -a "$BIN" 2>/dev/null | grep -c FNFUZZ_SEEDOFF)"
  SP=$(env | grep '^FNFUZZ_GRAPHSPEC=' | cut -d= -f2-)
  if [ -n "$SP" ] && [ -f "$SP" ]; then echo "spec_md5=$(md5 -q "$SP" 2>/dev/null || md5sum "$SP" | cut -d' ' -f1)"; else echo "spec_md5="; fi
  env | grep '^FNFUZZ_' | sort
  echo "args=$*"
} > "$LEG"
[ -n "$SP" ] && [ -f "$SP" ] && cp "$SP" "$LEG.spec"   # the spec actually used, kept in the run dir (Dec 20 spec-pin gate)
exec "$BIN" "$@"
