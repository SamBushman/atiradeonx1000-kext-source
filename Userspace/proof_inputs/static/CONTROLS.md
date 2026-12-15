# Controls for proof_static.py (Dec 15, GLEngine stock, 3382 functions)

* Positive control: stock vs a byte copy of itself (symbols synthesised from the ledger, plus a pseudo symbol at each function end): IDENT 1547 + IDENT-DATAREF 1704 = 3251 of 3382 identical; 104 DIFF and 27 DIFF-LEN are functions whose branches target addresses outside any ledger function (jump-table words in text decode as branches, raw blocks): the tool misses some equalities, it never invents one. Recall ceiling for IDENT is therefore about 46% of GLEngine (the rest forms a PIC/absolute address and is excluded on purpose).
* Mutation control: one bit flipped in 272 randomly chosen functions of the copy (word 3, non-branch): 0 of 272 still IDENT or IDENT-DATAREF.
* IDENT excludes any function with a PIC base setup (bcl 20,31) or an addis/lis, because identical words there do not show that both images read the same data object.
