# retreg v7 (Dec 19)
retreg_def_diff.py now follows tail jumps into shared epilogue blocks (non-function-start) and adds classes RETCURSOR_R3 (rebuilt r3 = pointer/counter bump `addi/addis r3,rN,k`, stock none) and RETCURSOR_REV_R3 (stock bumps, rebuilt returns entry r3).
cand.tsv = stock-without-X rows + all REV rows; cand_E.tsv = stock returns the entry r3 untouched. 76 gleng rows are void `_Exec/_Comp` dispatch entries (exempt). Counters (`addi r3,r3,1` loop index) also trigger P: _EstablishVertexFormat is a counter (returns loopIndex), not a defect.
Confirmed so far: #386 (4 GLDriver helpers), #387 (VA ava_clear_list_marker).
