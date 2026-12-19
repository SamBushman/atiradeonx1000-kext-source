# site_ea: effective addresses of H's 29 data-reference sites (glprog 355b -> f360, Dec 19)
Tool: Tools/userspace/site_ea.py (helpers in site_ea_common.py, copied from H's t13 scripts). A = reb/glprog_355b.dylib, B = reb/glprog_f360.dylib.
Method: whole-function disassembly (skipdata, because jump tables sit inline: H's trace stopped at the first table word, e.g. yylex at 166 insns), CFG with
decoded switch tables (lwzx+add+bctr, entries bounded by the cmplwi) and vtable tail calls (no successor), forward set-valued constant propagation over EVERY path
(lis/addis/addi/li/mr/ori/add, PIC base via bl+4/mflr, nl/la_symbol_ptr loads, r1 stack slots, volatile regs killed at calls, set size cap 16 -> unresolved).
EA = resolved base + displacement; compared per image: section, nearest symbol+offset, and content (C string or normalised words). A site is IDENTICAL only if every EA on every path in A has a same-symbol/same-content partner in B and vice versa.
Result: 29/29 IDENTICAL (H's 5 unresolved + 11 mismatch + the OK rows). In every pair the two images compute the SAME absolute EA (the displacement change compensates the shifted base), same symbol+offset, same bytes.
Control: describe/same on EA vs EA+0x10 returns False.
H's earlier 'MISMATCH' rows came from its linear def finder taking one def of a multi-def base (e.g. compileNode 231: slot 0x154(r1) spill of addis r31,9; arrayErrorCheck 264/589; MergeCompilers; assignOperands; OptimizeFunctionIO).
Verdicts: site_ea_verdicts.tsv (function, site, insns, EA_A, EA_B, symbols, content, verdict); sites.txt = input.
