# glprog head 355b (610e3a50) -> t13 (778fba0b), Dec 19 (fork H)
- changed_names.txt: G's image diff (yyparse, executeInitializer code; 4 data-displacement-only).
- disp_check.py/.out: for the 4 data-displacement functions, tracks pic-relative addis/addi/lwz effective addresses in both images: every resolved EA is the same section/symbol+offset/bytes; the 106 differing words in __DATA const/data are code pointers to the same function+offset. => semantically identical; evidence kept.
- G5 listings d_inproc/ip_glprogt13_*: head offsets regenerated from the new image's symbols by address->name->address (1695 rows, 506 moved, 0 missing); runners solver_run_t13.sh, solver_run_gcall_t13.sh; gate_t13.sh (sc 0, rot 3), pf_t13.sh (md5 778fba0b).
