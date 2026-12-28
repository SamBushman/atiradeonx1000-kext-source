# j347b (nine rows, ov7r) and j349 (six rows, ov12r) native runs, Dec 28, GLEngine head 6a22a35c
j347 (ov7, md5 51935c2c) was invalid: native fnfuzz rejected the spec (type names > 31 chars); no trials ran. j347b/j349 use ov7r/ov12r (4 DRE type names shortened, G confirmed emulator-identical).
Gates: real DT 0, same-copy 0, stock-normal>=20, rot DT>=20, rot both-normal>=20, all true-extent blocks hit (gle_eval.py), typed i.
Credited: _glCreateShaderObjectARB_Exec only (typed i, 28/28 blocks, rot both-normal 76).
_glConvolutionParameterfv/iv_Exec pass every numeric gate (rot both-normal 21) but the ledger type is v: not creditable (typed-v rows are never added to strict). Row stays NOT-ESTABLISHED.
Failures are in the eval tables (coverage, rot both-normal<20, stock-normal<20); no row is demoted.
