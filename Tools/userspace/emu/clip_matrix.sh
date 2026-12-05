#!/bin/sh
# clip_matrix.sh OUTDIR STOCK REBUILT_IMAGE REBUILT_NM STOCK_SYMS NARGS - issue #312 criterion 2: _gleExecuteClippedVertexArray (the software vertex-array draw, reachable only with ctx+0x7580 == 0,
# which no live scenario on the X1900 produces) under Unicorn with a POPULATED vertex-array state: GC_CLIPSTATE (stride, clip-flag table at A+0x30000, index stack, draw hook stand-in at ctx+0x11b9,
# clip hook stand-in at ctx+0x1271), GC_IDXFILL (indices 0,1,2.. of 1/2/4 bytes), GC_CLIPFLAGS (per-vertex clip-code pattern). 10 primitive modes x 4 index types (0x1401/0x1403/0x1405/0x14ff) x 6 clip
# patterns x counts 3/6/9 = 720 scenarios. Run from the repository root; summarise with Tools/userspace/emu/clip_matrix_filter.py OUTDIR/matrix.out
OUT=$1; ST=$2; RB=$3; NM=$4; SYMS=$5; NARGS=$6
mkdir -p "$OUT"; echo _gleExecuteClippedVertexArray > "$OUT/names.txt"; : > "$OUT/matrix.out"
for mode in 0 1 2 3 4 5 6 7 8 9; do
 for ty in "5121 1" "5123 2" "5125 4" "5375 4"; do
  set -- $ty
  for pat in "0" "0,0x41,0" "0x41,0x41,0x42" "0x01,0x80,0,0x40" "0,0,0,0x03,0x81" "0x04,0,0x01,0x20"; do
   for cnt in 3 6 9; do
    tag="m${mode}_t${1}_c${cnt}_p$(echo $pat | tr ',' '_')"
    GC_CLIPSTATE=1 GC_IDXFILL=$2 GC_CLIPFLAGS=$pat GC_ROWARGS="_gleExecuteClippedVertexArray=$mode,0,$cnt,$1,P" GC_WILDCTX=1 TD_WILDCALL=1 GC_FPRS=1 GC_PTRARGS=2 TD_HEAP=1 TD_ENTRYARGS=1 TD_BIND_SELF=1 \
      python3 Tools/userspace/emu/gleng_ctx_diff.py "$ST" "$RB" Userspace/GLEngine/ppc/ledger.tsv --symmap "$SYMS" --nm "$NM" --funcs Userspace/GLEngine/ppc/ledger.tsv --nargs "$NARGS" --names "$OUT/names.txt" --out "$OUT/cov_$tag" 2>&1 | grep -v preinit | sed "s/^/$tag /" >> "$OUT/matrix.out"
   done
  done
 done
done
