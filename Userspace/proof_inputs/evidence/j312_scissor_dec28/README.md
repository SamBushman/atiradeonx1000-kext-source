G audits Dec 28:
- GLEngine _gleSetEnable_SCISSOR_TEST (rr3_gle09 typed-i, real DT 70/100, r3-only: stock r3=0x50001000, rebuilt 0x80000000, status/digest equal, same-copy 0):
  void (part_003.c:1058); only call is the indirect one in _glEnable_Exec/_glDisable_Exec, result discarded; callers SLOT-ONLY (rchain.py INCLUSIVE)
  -> RETURN-UNCOMPARED-NO-CONSUMER (inclusive only).
- glprog TParseContext__initializeExtensionBehavior (j312, v6 spec cdde7545, 100 trials, real DT 50/100 r3-only): void, caller discards -> RETURN-UNCOMPARED-NO-CONSUMER.
j312 other rows (23 on v6): real DT 0 and status equal in every trial; only unaryOpError (blocks 2/2, rot both-normal 100) passes all gates but the row is class-changed on the head (NO-HEAD mangled-name pairing, state_moves 'restored by a head3xx7 run or G resolving the row'), so it is not credited here (asked G).
