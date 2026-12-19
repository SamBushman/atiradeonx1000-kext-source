# GLDriver plain-rz rerun kit for f358 (fork G, Dec 19)
Image: G5 ~/rung3/gld_f358/gld_link/ATIRadeonX1000GLDriver_renamed md5 7b1e5f114ff913ba942d148336be875e (branch fix-358-fpil-tempword). Stock: /Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver md5 5d63b5e3d86e770daa6aee657bc784c2 (gld59: ~/rung3/proof_h/stockcopy_gld, same md5).
Binaries (G5 ~/rung3/fnf_F/): fnfuzz_F344 md5 81bee386609aa0b006482ed1c6690ed1 (gld7.sh / the six closures), fnfuzz_F344b md5 1d1160c37beaefadfd963dc206694cbb (gld59).
Ledgers (rebuilt column 4 re-derived for f358 by Tools/userspace/gleng_ledger_retarget.py from the nm of the f358 image; 0 dropped; the f7ee837f-era ledgers are in G5 ~/rung3/g181/gldF/):
  gld_rz.f358.tsv (2801 rows), gldptr_rz.f358.tsv (1077 rows), six_f358.tsv (the six closures only, anchor + 6 rows), gld59_laneBytes_f358.tsv (laneBytes__mapTwoThreeToOne; the head image holds it anonymous, address 0x105e00 found by byte match of the 72-byte body in bb5744bd 0x106510 / 2f9b2c2f / f358, unique in each).
  G5 copies: ~/rung3/g181/gldF358/.
Plain rz run (no interposer) = gld7.sh with L=gldptr_rz side h and the f358 ledger/image: 
  ulimit -u 280; export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_ARENA_KB=512 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_FLOATARGS=1 FNFUZZ_ALARM_US=2000000 [FNFUZZ_TRIALLOG=<log> FNFUZZ_TRIALLOG_FULL=1]
  ~/rung3/fnf_F/fnfuzz_F344 <ledger> /Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver <image> 12     (trials=12 in gld7.sh; the _imp/_ctx variants add FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=~/rung3/fnf_F/nargs_gld.tsv; none is set for rz)
  gldchunks.sh = the chunked variant of the same (gld_rz in 8 chunks, gldptr_rz in 4: `awk` splits the ledger rows i%c==k, anchor kept).
gld59 run (gld59_run.sh in G5 ~/rung3/gld59): ENV FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG_EVERY=20 FNFUZZ_TRIALLOG=<f>; fnfuzz_F344b <ledger> <stock> <image> 100.
Checks done on f358 (short, gld7 env): six_f358.tsv 6 functions, 72 trials, 0 differ, 2 uninformative, RESULT PASS (chk/six_f358.out); gld59_laneBytes_f358.tsv 100 trials 0 differ RESULT PASS. These are validity checks of the ledgers, NOT the credited reruns.
Row ids in six_f358.tsv keep the original gldptr_rz ids (356 vsDisassemble, 90 fpilTranslateSourceWithSwizzle, 82 extvsBuildProgramSymbolEntries, 39 gld_drawPixelsAtRasterPos, 520 IRInst__storeInvertedDestMask, 867 ValueKey__computeSwizzleTo).
