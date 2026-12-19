# D15 documented-behaviour tests: TGenericLinker::getActiveUniform / getActiveAttrib (fork F, Dec 18, head354 sbs e548fc14)

D15 deviations close by testing the DOCUMENTED behaviour (head source g324-fix-lAddToTree part_009.c getActiveUniform/getActiveAttrib + part_027.c gl2_* helpers; backport 0a369066, 86115f33), not by differential equality.
Real binding-table graphs are built (no stubbing; gl2_reportedUniformAt/AttribAt, gl2_splitColumn, gl2_matrixReportedSize, gl2_matrixGLType run natively): TBL (+0xc attr list, +0x14 uniform list, +0x1c/+0x20 counts) -> Binding chain (+0 next, +8 name, +0x10 len, +0x1c size, +0x20 active index, u16 +0x24 GL type).
Out cell OUTS (one shared node: lengthOut=+4, sizeOut=+8, typeOut=+0xc preset 0xdeadbeef, name buffer +0x10 preset '~'x64, marker 0x0badf00d at +0).

* `gen_d15_tests.py` (Tools/userspace/emu) wrote `specs/d15_<case>.spec`, `expect.tsv` (expected r3,len,size,type,str) and `d15_cmds.tsv`.
* 27 cases: uniform mat2x3 (name "m", type 0x8b65, size 1, len 1), array of 2 mat2x3 ("m[0]", size 2, one uniform), index counting through gl2_reportedUniformAt (a, m, z; idx 3 -> 0), bufSize 0 (len 0, no copy), truncation (bufSize 1/3/4/5 on "m[0]"), NULL lengthOut/sizeOut/typeOut; attrib mat3x4 (name "mm" from _bka3_mm_J, len 2, type 0x8b68), attrib counting, truncation, bufSize 0, all-NULL; stock-equal classes: ordinary non-matrix uniform/attrib, bufSize-1 plain attrib, empty tables (early exit, returns 0 with out cells untouched).
* Commands (`d15_cmds.tsv`, cols case func type cmd class): one `real` (stock vs head354) and one `sc` (stock vs byte copy of stock) row per case, rz rows, cov8, `FNFUZZ_VERBOSE=1 FNFUZZ_DUMPTRIAL=0 FNFUZZ_DUMPARENA=$HOME/rung3/fnf_F/d_solver/out/d15_<case>.<mode>` so the arena of trial 0 (both sides) is dumped as `d15_<case>.<mode>.<func>.S|R`. 5 trials each (the graph has no random fields). Uses solver_run_h354.sh and H's ledger rows (rz listing). The spec files must be copied to $SPECDIR (d_solver/specs).
* Check: `python3 Tools/userspace/emu/check_d15_dumps.py DUMPDIR expect.tsv [--mode real|sc] [--wrong]`. R = head354 (or the stock copy in sc mode), S = stock. r3 is INFERRED (found = some out field or the name buffer changed): the harness prints r3 only for differing trials.

## Controls
1. Wrong expectation (`--wrong`: type/size/len +1, r3 flipped, name + 'X') must FAIL every case: emulator 27/27 FAIL (emu_head354_wrongcontrol.txt). Run it on the real dumps too.
2. Stock as the system under test: S column in the real run = stock behaviour; it must FAIL the matrix/array/count/attrib-split cases (stock reports each column as its own uniform "m._bk2c0" type 0x8b51 / "_bka3_mm_0") and PASS the stock-equal classes (emu_stock.txt: 5 pass = plain, empty classes; 22 fail) so the cases discriminate.
3. Stock-copy control (`sc` rows): S==R for every case (0 differ).
4. Stock-equal classes (u_plain, u_empty, a_plain, a_plain_b1, a_empty) and early-exit rows (idx out of range) must satisfy S==R in the real run. G's glp_activeq_spec (b4fca943, 0 differ, imp, 300) may be reused for the ordinary non-matrix table on head354 if it applies; not rerun here.

## Emulator prediction (head354 sbs, unicorn; NOT real-run evidence)
emu_head354.txt: 27/27 PASS. The emulator needed native strlen/strncpy/strcmp/memcmp models (added to selfcheck_specs.py) and field kinds str/u8/u16/u32.
Real G5 evidence pending (H queues).
