# j408 (h7_f408_s46): 13 credited rows are "ret heuristic-typed"

Coordinator ruling Dec 28 ~12:00: the 13 rows credited by j408 (push 5695e681c) carry the ledger return types
i (RotateX_Comp, RotateZ_Comp, Color3usv_Exec, Color4usv_Exec) and d (Indexf_Exec, TexCoord1d-4d_Exec, MultiTexCoord1d-4d_Exec).
Those types are heuristic: the entries are void GL entries, and the typed-i/d comparison is equality of scratch
register contents (r3/f1), not proof that a return value exists. Do NOT cite these 13 rows as evidence that a
return exists or was verified. Their strict state rests on the status/digest/block gates; the r3/f1 equality is a
by-product.
(The per-trial credit notes written by the ingest say "typed i" generically; for the 9 d-typed rows read "typed d".)

Pending: same-spec repeat j411 (13 rows, spec46 61dd5bb5, image 6a22a35c, ARENA_KB 256, 100 trials) with per-trial
comparison of stock st/r3/digest/args against j408; any row with differing stock reverts to NOT-ESTABLISHED (D43).

The 24 typed-v rows withheld in j408 (held_typed_v.txt) are diagnostic only (j410, typed-i rerun): not credited as strict
from that run; classification goes through G's consumer audit to RUC only.
