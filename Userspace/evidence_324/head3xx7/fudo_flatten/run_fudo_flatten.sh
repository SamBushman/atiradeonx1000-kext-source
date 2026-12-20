#!/bin/sh
# FudoPs__vslot69_shouldFlattenIf, stock vs head3xx7 (fork G Dec 20; NOT RUN: G5 run owned by H). Replaces the j85 spec that gave no trials.
# Needs the stubfn fnfuzz (Tests/userspace/catchframe/fnfuzz_stubfn_cov17.c build, as H's solver_run uses) and a listing led_fudo.tsv containing the anchor line,
# the target row and the two stubbed rows (lines below). Stubs by ledger address pair stock=head3xx7 (the ledger address space of the listing):
#   IfHeader__armsAreSimple stock e9294 / head fae20 -> 1 ; Program__hasKillTexture stock 12c0e4 / head 141084 -> 0
cd $HOME/rung3/fnf_F
FZ=${FZ:-$PWD/fnfuzz_stubfn}; S=/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver; H=${H7_IMG:?head3xx7 GLDriver image}
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_PROFILE=graph
export FNFUZZ_STUBFN=e9294=fae20:1,12c0e4=141084:0
for n in 0 1 2 5; do FNFUZZ_GRAPHSPEC=$PWD/fr_fudo_flatten_n$n.spec $FZ led_fudo.tsv $S $H ${TRIALS:-200} > ff_n$n.out 2> ff_n$n.err; done
grep -aE '^(DIFF|UNINF|ND|fnfuzz:|RESULT)' ff_n*.out | cut -c1-300 | head -60
