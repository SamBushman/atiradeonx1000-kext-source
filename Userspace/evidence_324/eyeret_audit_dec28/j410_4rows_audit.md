# Audit 697b5f989 (strict 2736->2740), G Dec 28
Rows ClearAccum_Comp, ProgramLocalParameter4fARB_Comp, Vertex4d_Comp, TexGeniv_Comp, run h7_f410_s24i, audit_runs.py from raw outs:
all 4: trials 200, real DT 0, same-copy DT 0, stock-normal 200, rot both-normal 200, blocks 6/6,6/6,6/6,3/3, typed i, ret_need need '-' -> OK.
D43 vs j408 (h7_f408_s46, same spec md5 61dd5bb5, image 6a22a35c): trials 0..99 stock st/r3/dg identical 100/100 on each row.
Return register: ret_need need is '-' (no return); r3 is the constant 0x50006a20 on all 200 stock trials and in rebuilt, i.e. an untouched/leftover scratch value (ctx+0x5a20-class), not a real return. Stock epilogues: `or. r3,r3,r3` only a compare (ClearAccum 0x59ad0, ProgLocal4f 0x7a400, Vertex4d 0xa1f4c), tail `b 0x8b68` epilogue; TexGeniv_Comp has no r3 write at all (ledger_ret d with L* leftover). The credit proves leftover equality only (typed-i credit is valid under the gate but not evidence of a returned value): annotate "r3 = constant leftover 0x50006a20, void API".
No demotion.
