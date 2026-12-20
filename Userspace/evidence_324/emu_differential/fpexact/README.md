# FPEXACT (opt-in, env word FPEXACT) — exact G5 FP arithmetic in the emulator (Dec 20)
- fadd/fsub/fmul/fdiv/fmadd family (+s forms), fsqrt/fsqrts, frsp: exact model (fpexact.py); native_fp.txt 1600/1600; instruction path (fpx_unit.py) 32,000/0 bad.
- fres/frsqrte: tables derived from a native sweep on the G5 (native_sweep/fpsweep.c, 115,832 samples, rm0 full 14-bit-mantissa sweep at e=0x3ff/0x400, rm1..3 sample). fres depends on the top 7 mantissa bits, frsqrte on exponent parity + top 4. fres result is then rounded as a single result (denormal/overflow per rm). Held-out native_fp.txt (400 per rm, all rm): 0 mismatches; sweep: 0 mismatches (fpest_test.py).
- Not modelled: FPSCR status bits, Rc=1 FP ops (left unpatched).
- Cost: 300-row GLDriver comparison, 74.0 s vs 71.5 s; AT 28328/DT 200 identical both ways (no verdict change).
- est_rows.txt: rows whose own body contains fres/frsqrte (only _glGetRenderbufferParameterivEXT_Exec; callees not scanned).
