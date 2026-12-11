# #323 evidence (fork E, Dec 10-11 2026)

Final state: main 676871c6 (+ this file). All 150 audit sites are in 61 functions; every one of the 61 now declares its stock frame as ONE `fr` struct and the image built from it is **byte-identical** to the image built without the change.

## Criterion 1 - each of the 150 sites classified (stock disassembly)
`Tools/userspace/stock_ptr_reach.py` -> `Userspace/ptrarg_stockreach_dec10.tsv`: callee reach read from the STOCK disassembly; all 150 CONFIRMED (stock reach > the local's size, i.e. the callee reads/writes neighbouring frame words). `frame_ptrarg_classify.py` -> `ptrarg_classify_dec10.tsv` places each site in the stock frame: 86 SPLIT, 45 SPLITGAP, 0 TAIL (131 unique rows). No site is benign.

## Criterion 2 - re-expressed as one object
`Tools/userspace/frame_to_struct.py --orig 4568344a^` (regenerates from the pre-conversion text) wrote, for each of the 61 functions, one struct `fr` with the stock slots at their stock offsets (members `<name>Slot`, padding as `pad_*`/`free_*`, a tail pad so that the object has the size of the link step's `ghidra_frame[N]` array, alignment 8 like that array, declared where that array was declared), and the slot names as `#define NAME (*((T *)((char *)&fr + K)))` views (the expression `rewrites.mirror_frame` writes), `#undef`'d at the end of the function; each function has a `mirror_skip` entry (gld 36, gleng 6, glprog 19). Time-shared slots are `/* alias */` comments over the host member (Inst__mergeAddWithSharedConstant_00152ea8, TParseContext__arrayErrorCheck); hand-merged separate objects (yyparse's yyvalFrame, _glePPParse's limitsFrame) stay separate, as in the baseline. link_corpus.py: the PIC-base pass skips the #define/#undef lines of a slot view and reads the slot type from it (without that yyparse's `picBase = 0xa7b8374c;` stayed a stale stock address).
* `frame_ptrarg_audit.py Userspace` (source): 150 hits before, **0** now.
* `frame_view_audit.py` (`frame_view_audit.txt`): for each of the 150 sites the address taken is a view into the single `fr` object and K + stock reach <= sizeof(fr) (host gcc -m32 -malign-double): 150 OK, 0 problems. These are the classified sites with their evidence; none is benign.
* `struct_offsets.txt` (struct member offsets vs stock offsets) is from the first conversion pass (v1 structs, 52 functions); the final layout is checked by identity below.

## Criterion 3 - audit on the six linked trees
Linked/built from main 676871c6 (`~/g5logs/final_eval/dec10/E/img_f323/*`): glprog 0, libGL 0, GA 0, VA 0, GLDriver 0, GLEngine 0.

## Equivalence of the conversion (why no fuzz is needed)
1. Compiler output (`asm_func_compare.py`, `gcc -S` of every part that differs, flags of the image build, local labels renumbered): the 61 functions assemble to the IDENTICAL text as the baseline: touched_functions_baseline_vs_new.txt; every function/label of the recompiled parts: GLDriver 1020/1020, GLEngine 272/272 (baseline = the b323 link trees, sources unchanged since), glprog 1217/1217 (baseline = the same main HEAD with the 19 glprog functions reverted to their pre-#323 text and mirror_skip emptied; this keeps fork G's #181 changes out of the comparison).
2. Images: GLDriver `gld_f323` md5 e949dab5c217af3837f768e73218e076 and GLEngine `gleng_f323` md5 6fce4f6120c9fc499cb0071e92732fe0 are the SAME bytes as the baseline images `gld_b323` / `gleng_b323` (md5 equal). glprog: the baseline tree (same HEAD, 19 functions reverted) builds to the same md5 as `us_f323`: install form ff794d3ab26ce6e5180035f949df53f2, sbs form 7d47418e4e3f8fdae8fb49f25976d49e. libGL/GA/VA unchanged (md5 equal to the earlier builds).
So the change cannot alter behaviour: the images do not change by one byte. (Earlier attempts - typed member access `fr.name`, aligned(16) - changed the code of 44 of the 52 functions; that is why the first version was not accepted. See git history: 4568344a, 76a11618.)

## Not established / limits
* This identity proves the *conversion*; it says nothing new about whether the rebuilt code equals the stock (that is the fnfuzz/trace_diff programme).
* `frame_ptrarg_audit.py` only sees declared locals, so on the converted source it is blind by construction; `frame_view_audit.py` is the check that replaces it for these 61 functions.
* The fnfuzz/trace_diff runs of the first version (fnfuzz_*_image.txt, trace_diff_*.txt) were taken on the v1 images (not the final ones, which are byte-identical to the baseline); GLEngine plain-profile DIFFs (4 functions) are pre-existing: see the issue comment.
