# #317: GLDriver apply_names --check, 263 stale rows -> 0 errors (Dec 7 2026)

Before: `0 renames pending, 104776 already applied, 263 errors` (`dec07_names317/check_before.txt`). After: `0 renames pending, 105019 already applied, 0 errors` (`check_after.txt`).

Cause: `use` rows anchor on Ghidra's original lines; later code fixes (#210 float typing, #237 NaN-sound compares, #247/#248 conversions, struct/frame edits) rewrote those lines, or removed the variable. The corpus text already carries the names, so no rename is pending; only the anchors and the segment text were stale.

Repair (`Tools/userspace/names_repair_anchors.py`; never touches part_*.c; only `names_*.tsv` columns 7/8 changed):
* 164 rows re-anchored where a line of the current function (renames taken back, as apply_names matches) is >= 0.7 similar to the stale anchor (pass 1, `repair_pass1.txt`, also the end-anchor rows).
* 79 rows re-anchored below 0.7 similarity (`repair_pass2.txt` lists each stale anchor and the line chosen): in all of them the OLD name no longer occurs anywhere in the function and the NEW name does, so the row is a record of where a segment began, not an instruction; the new anchor is the best-matching line that carries the new name. These anchors are approximate by construction.
* 20 rows commented out as `# STALE (#317 ...)` with the reason (evidence text kept): 18 where neither the old nor the new name occurs in the function any more (the variable was removed or renamed by a later round), 2 in `Inst__tryMix` (`iVar3` gone, the new names `checkResult2` / `isMovResult` are only declared, unused).
Total 263 rows: 243 `use` rows rewritten (note 243 + 20 = 263).

No change to the generated code:
* `git status`: only `Userspace/ATIRadeonX1000GLDriver/ppc/names_*.tsv` changed (61 files).
* `link_corpus.py` reads `local`/`use` rows only for the {new: old} map (not the anchors). Link trees before and after (`link_corpus.py` + `fix_link_tree.py`, image flags `-O2 -mtune=970 -fno-pic -mno-dynamic-no-pic`, `-Os` for the shader-compiler parts): 96 files each; 7 parts (009, 012, 018, 026, 028, 042, 048) differ ONLY in the generated comment `/* frame slots (real name = Ghidra name): ... */` (it no longer lists the names of variables that do not exist any more); same line count.
* Compiled both trees on the G5 with Apple gcc 4.0.1 (`build.sh`, the image's flags): 80 objects each, 0 compile failures, md5 of every object identical (`md5_before.txt` / `md5_after.txt`, `cmp` equal). The final link of this test failed on both sides (relocation overflow with the stock ld; the real build adds `-B ld64`); the link was not part of the comparison. No full image was built or run.
A first attempt of this comparison compiled nothing (BSD `sed -i` rejected my script) and printed a false "identical" for two empty lists; it was repeated and the 80/80 count checked.
