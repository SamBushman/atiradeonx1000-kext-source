# j537: native plain typed-d a/b on head 6a22a35c for _glTexGeni_Comp and _gleLightExponentPow (fork H, G5 Dec 29 05:25-05:34)
Coordinator priority request after G's emulator observation (plain default args: stock st=0, rebuilt st=11 in all stock-normal trials).
Run: gleng_pt_real_nolc_legs.sh (no spec), image 6a22a35c, stock copy 02f4a285, 300 trials, typed d (mode 0/1 = 600 trials/row), tags h7_f537_plainhf_d_a/_b.
Input ledger: G's ledger_gleng_plain_d2.tsv (e9beb967) had OLD-image head addresses (b3a70, f0fd0; addrchk refused it: 2 mismatches); corrected to b1f10/eec40 (59c27e8e, addrchk 0 mismatch on 6a22a35c). Blocks 49e399e6 (G).
Result (native, a/b byte-identical head/same/rot, rc 0,0,0):
- head leg: 0 DT in 1200 trials; of 202 stock-normal AT lines, 0 had rebuilt not normal. NO native st=11 rebuilt regression.
- _glTexGeni_Comp: stock-normal 45, real DT 0, same DT 0, rot both-normal 15, blocks 3/3.
- _gleLightExponentPow: stock-normal 56, real DT 0, same DT 0, rot both-normal 4, blocks 6/6.
- Gate status: NOT a credit run (rot both-normal < 20 on both rows; plain args reach few normal exits). Ledger unchanged; no demotion.
The emulator observation is not reproduced natively (the native random plain args give rebuilt==stock status in every trial).
