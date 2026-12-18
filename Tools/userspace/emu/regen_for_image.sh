#!/bin/sh
# regen_for_image.sh HEAD_SBS_IMAGE SPEC_DIR OUT_TSV [LEDGER_DIR]   (fork F, Dec 18; coordinator request for issue #353 head-set change)
# ONE command to regenerate every head-side mapping of the solver commands (FNFUZZ_STUBFN head offsets, `_raw_entry_<stock addr>` fallback, `_<stock addr>` duplicate-name suffix)
# against a given head image (the sbs build G publishes). Nothing is hard-coded to an image: the head symbols come from the Mach-O symbol table of HEAD_SBS_IMAGE itself.
# The emulator/selfcheck never loads the head image (stock only), so it is image-agnostic; forced_entry.py takes the head path as argument too.
# Prints the image md5 and the mapping counts; rows that no longer map get STUBFN-NOT-FORCEABLE in OUT_TSV.
set -e
H=$1; D=$2; O=$3; L=${4:-$SR_LEDGERS}
ST=${STOCK_IMG:-$HOME/Documents/ATI-X1900-Decomp/tiger-hd-pull/libGLProgrammability.dylib}
echo "head image: $H"; md5sum "$H"
here=$(dirname "$0")
SR_LEDGERS=$L python3 "$here/gen_stubfn_cmds.py" "$D" "$ST" "$H" "$L" "$O"
echo "rows: $(grep -vc '^#' "$O")  not-forceable: $(grep -c 'STUBFN-NOT-FORCEABLE' "$O")  raw-entry mapped: $(grep -c '_raw_entry' "$O")"
