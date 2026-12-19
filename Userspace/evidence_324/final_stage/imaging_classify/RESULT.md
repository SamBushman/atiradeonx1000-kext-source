# GLEngine 11fe9981: classification of the 5 imaging ctx30 DIFF rows (fork G, Dec 19)
Method (gleng_classify_imaging.sh): each row alone, 100 trials, STACKFILL none / 0 / 01010101 / ffffffff, plus the stock-vs-byte-copy control (no fill); binary F344b md5 1d1160c37beaefadfd963dc206694cbb. Outputs here (`*.out`, `row.*.tsv`).

| row | none | 0 | 01010101 | ffffffff | same-copy control |
|---|---|---|---|---|---|
| _gleImagingUnpackData | 56 differ | PASS | PASS | PASS | 56 differ |
| _gleImagingPackData | 55 differ | PASS | PASS | PASS | 56 differ |
| _gleConvolutionFilter1D | 9 | 49 | 23 | 10 | 100 differ |
| _gleConvolutionFilter2D | 21 | 35 | 32 | 28 | 100 differ |
| _gleSeparableFilter2D | 23 | 26 | 19 | 16 | 71 differ |

* **PackData / UnpackData: stack residue (harness artifact).** The DIFF disappears under every stack fill, and without a fill the byte-copy control differs as often (56/56, 55/56) as the head run.
* **ConvolutionFilter1D / 2D / SeparableFilter2D: uninitialised-stack read on an invalid-enum path, present in both images (harness-driven, not a rebuilt code defect).** (Supersedes the "not established" text of the first version.) Proven by gdb on the G5 (F344b, STACKFILL=0, FNFUZZ_ONE):
  1. 1D trial 1 (rebuilt SIGBUS-class fault; stock status 0): the fault is in the system library: `glgProcessColor` `lbz r29,0(r25)` with r25=5 (1D) / 0 (2D), reached `glgProcessPixels <- gleImagingUnpackData <- gleConvolutionFilter1D|2D|SeparableFilter2D` (bt in gdb_R1.txt, gdb4_R.txt, gdb5_3.txt; Separable trial R:3 same chain; trials R:1, R:2 exit normally).
  2. At the `glgProcessPixels` call both images build the same 0x38-byte descriptor (same field layout: stock stores 0x50..0x80 in `gleImagingUnpackData`, rebuilt 0x48..0x78; `uS.txt`, `uR.txt`). The only differing words are descriptor +0x18/+0x1c: stock 0x00000000 / 0x0021de08, rebuilt 0xbfffccf0 / 0x00000000 (gdb2_S.txt, gdb2_R.txt).
  3. Those words are the output slots of the second `glgConvertType(type, format, &out0, &out1)` call. Trial 1 passes type 0xb23: `glgConvertType` returns 0x500 (GL_INVALID_ENUM) and writes nothing; the slots are identical before and after the call (gdb6.txt/gdb7.txt: 0xbfffccf0 0x0 both). `gleImagingUnpackData` ignores the return value in BOTH images (stock code d27a4/d27b8 has no test of r3), so the descriptor carries whatever the frame held: stack residue of earlier frames, which differs between the images because the frames differ.
  4. Causal swap: rebuilt with the two words set to the stock's values (0, 0x21de08) at the `glgProcessPixels` breakpoint exits normally (gdb3_R.txt); stock with the two words set to the rebuilt's values (0xbfffccf0, 0) faults at the same pc 0x94561244, fault address 0x5 (gdb3_S.txt).
  So the rows fail only where the random format/type is not a valid enum; real callers (GL entry points) validate before. The stock-vs-copy control faulting on the copy side is the same effect (the copy has again different residue). Not a rebuilt defect, not fixable by guard (the stock has the same unvalidated read); classification: stack-residue artifact of the harness's invalid-enum arguments, caught by the same swap proof. The SIGALRM (14) trials are the stock's slow-path too (stock 14 in several trials of the same runs). Not yet done: a ledger variant that restricts format/type to valid enums, to show 0 DIFF for these three rows (offered as a verification of the classification).
