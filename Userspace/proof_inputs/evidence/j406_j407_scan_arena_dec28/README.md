# j406 (GLDriver j123 STACKFILL scan, seed offset 24000) and j407 (Gen* arena D43 sweep, ARENA_KB 200/304/480)
Pulled after DONE + stable md5 (scan406 tree md5 identical on two reads; arena407 identical on two reads), local copy extracted from the G5.
j406: scan_eval.py: 6 shards (s00-s05), F0/F5 trial counts equal in every shard (600/4300/400/700/800/900), keymismatch 0, 77 rows scanned, 0 flagged, 0 stock-nondeterministic rows.
j407 (shard s03, rows _glGenLists_Exec and _glGenVertexArraysEXT_Exec, 100 trial ids, plain P* vs COVBLOCKS C* stock legs, same trial ids): stock status 100/100 equal and r3 100/100 equal at every size; stock digest equal in only 90-95/100:
  ARENA_KB 200: GenLists 91, GenVertexArraysEXT 93
  ARENA_KB 304: GenLists 90, GenVertexArraysEXT 94
  ARENA_KB 480: GenLists 92, GenVertexArraysEXT 95
This confirms the D43 signature (stock digest differs between plain and COVBLOCKS builds) at three more arena sizes (earlier: 160-512 in j380/j383/j384). No ledger change.

CORRECTION (Dec 28, seedoff_audit_dec28): "seed offset 24000" in the title was ignored by fnfuzz_cov (no SEEDOFF support); j406 ran the base trial sequence (trials 1..100). Result "0/77 flagged" means no exposure at fills 0/5a5a5a5a on the base trials. j407 (ARENA_KB 200/304/480) is unaffected. No ledger credit depends on these runs.
