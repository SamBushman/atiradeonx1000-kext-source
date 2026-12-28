# j303-j307 GLDriver sibling-partner groups g00-g17 (fork H, Dec 28)
18 groups, head (fnfuzz_cov)+same-copy+rot, 150 trials, SEEDOFF 8800, rz LISTCTX, image 20782dd9; all rc 0. eval_all_groups.tsv = gle_eval.py output per group (column 11 verdict).
PASS rows: 8. Credited (typed i): Arena__allocZeroed (CCP -> strict), pairIndex (NO-EVIDENCE -> strict), run gld_h7_f304_sib_g07.
PASS but typed v, NOT credited (typed-v rows cannot be strict): WriteMask__fromSelectWord, KhanPs__vslot96_installHardwareTables, ilRecordDefinedConstantPrimary, ilRecordDefinedConstantSecondary, KhanPs__vslot21_appendRegisterBinding (already strict), gld_setFragmentShaderConstants (already strict). Need a typed-i ledger (G job 10 style) for any credit.
All other rows fail rot both-normal and/or coverage; not moved.
