# GLDriver Program family, spec gen4_Program.spec, emulator (fork G, Dec 28)
The single specdev run (105 rows, 100 trials) hung for 6h53m with two workers spinning at 99% CPU (raw.txt empty); killed (own PIDs logged). Rerun per row (one specdev per row, timeout 120 s, 10 in parallel): 101 rows produced tables (table_101rows.tsv), 4 timed out (rc=124): Program__storeDominatorOrder, Program__renumberExportInsts, Program__bindLinkRecordsToSlots, Program__detachRegion - the emulator never finished 100 trials in 120 s, i.e. runaway loops under this spec (natively these would be SIGALRM/status 14 trials; they need a loop bound in the spec, not a credit).
Result: 13 of 101 rows reach >=20 stock-normal trials (g3p spec: 11). 87 LOW-INFORMATIVE, 11 COVERAGE-GAP, 2 ROT-WEAK, 1 DIFF. Emulator only, not a credit. Rows (>=20 stock-normal) below.
- Program__countUsedInterpolatorSlots COVERAGE-GAP 98 12/24
- Program__ctor_edd98 ROT-WEAK 100 23/23
- Program__ctor_ee29c ROT-WEAK 100 23/23
- Program__findOrInsertEquivalentInst COVERAGE-GAP 99 4/27
- Program__forwardMulOperandToUsers COVERAGE-GAP 70 4/67
- Program__freeWorkArrays COVERAGE-GAP 100 4/10
- Program__isPreassignedHwReg COVERAGE-GAP 99 3/5
- Program__isTrivialBranchRegion COVERAGE-GAP 100 4/18
- Program__lowerDestinationToken COVERAGE-GAP 99 21/159
- Program__pinInputRegisters COVERAGE-GAP 84 2/36
- Program__splitExports COVERAGE-GAP 100 7/46
- Program__trimOutputChain COVERAGE-GAP 74 1/4
- Program__tryEliminateRedundantCopy COVERAGE-GAP 100 4/53

## Dec 28 ~10:15 G5: gen4_Program_pw.spec (freeWorkArrays, isPreassignedHwReg)
spec md5 deece604743a92cd4ef02b955d0141d8 (gen4_Program header types + PW_*/PH_* overlay; lint ok), ledger led_pw.tsv md5 02e3bba77956759f7c8c86157636d368, blocks_pw.tsv (ledger-size blocks; regenerate with --extent).
Emulator (not a credit, 100 trials): isPreassignedHwReg stock-normal 81, rot DT 81, rot both-normal 81, 5/5 blocks (partner freeWorkArrays; model: prog+0x430 -> bitset, inst+0x14 has 0x40, inst+0x94 = register index). freeWorkArrays 10/10 blocks, sn 100, but with partner isPreassignedHwReg rot both-normal only 7 (the partner needs a second arg; faults), with partners ctor_ee29c / isTrivialBranchRegion / pinInputRegisters rot DT 0 in the emulator (the free path memsets the shared arena only on the first free of each pointer; model: arena share PW_ARENA with self 0x14 0 and flag 0x28 = 1, +0x394/+0x398/+0x39c ptr PW_ARENA). Try ledger orders on the native G5; do not expect credit for freeWorkArrays without a partner that shares the arg shape.
