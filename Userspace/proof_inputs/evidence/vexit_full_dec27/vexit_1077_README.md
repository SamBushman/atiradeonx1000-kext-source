# Consumer scan of the 1077 strict rows credited only by v/-/NONE-typed runs (Dec 27)

Columns of vexit_cons_1077_table.tsv: corpus, name, addr, class, caller-kinds, data-word-refs.
Classes: READ-NEEDS-RERUN (some direct bl caller reads r3 after the call, before writing it),
CHAINED-UNRESOLVED (r3 reaches blr / tail-jump / another call, or caller is a `b` tail-in),
NO-REFS-UNKNOWN (no caller, no data ref), SLOT-ONLY (only dispatch/data-table refs, no direct callers),
NO-READ (all direct callers overwrite r3 before use).

## IMPORTANT CORRECTION
The earlier "fixed" scanner (vexit_cons_all2.py) detected r3 reads via capstone `regs_access()`, which raises
CS_ERR_ARCH for PPC in this capstone build; the exception was swallowed, so READ could never be reported
("READ 0" for class A was an artefact). Replaced by r3flow.py (operand-based read/write of r3, path-following
through conditional branches). Re-scan of class A (577): 12 rows are READ (GA __SetDestination, GLDriver
IRInst__getDefiningField128, VA ava_emit_us_vector_data, 9 glprog) -> NOT inclusive; the 72-row first audit
re-scanned: unchanged (no READ). H's 505 RETURN-UNCOMPARED-NO-CONSUMER must be re-derived from
vexit_cons_classA_rescan.tsv (SLOT-ONLY+NO-READ only; 12 READ + CHAINED + NO-REFS need typed-i).
1077
  1 ('GA', 'NO-READ')
  1 ('GA', 'NO-REFS-UNKNOWN')
  5 ('GA', 'SLOT-ONLY')
  23 ('GLDriver', 'CHAINED-UNRESOLVED')
  21 ('GLDriver', 'NO-READ')
  7 ('GLDriver', 'NO-REFS-UNKNOWN')
  14 ('GLDriver', 'READ-NEEDS-RERUN')
  38 ('GLDriver', 'SLOT-ONLY')
  155 ('GLEngine', 'CHAINED-UNRESOLVED')
  26 ('GLEngine', 'NO-READ')
  4 ('GLEngine', 'NO-REFS-UNKNOWN')
  14 ('GLEngine', 'READ-NEEDS-RERUN')
  362 ('GLEngine', 'SLOT-ONLY')
  1 ('VA', 'CHAINED-UNRESOLVED')
  2 ('VA', 'NO-READ')
  5 ('VA', 'NO-REFS-UNKNOWN')
  3 ('VA', 'SLOT-ONLY')
  72 ('libGLProgrammability', 'CHAINED-UNRESOLVED')
  46 ('libGLProgrammability', 'NO-READ')
  28 ('libGLProgrammability', 'NO-REFS-UNKNOWN')
  99 ('libGLProgrammability', 'READ-NEEDS-RERUN')
  150 ('libGLProgrammability', 'SLOT-ONLY')
classA-577
  1 ('GA', 'READ-NEEDS-RERUN')
  1 ('GA', 'SLOT-ONLY')
  7 ('GLDriver', 'CHAINED-UNRESOLVED')
  4 ('GLDriver', 'NO-READ')
  1 ('GLDriver', 'NO-REFS-UNKNOWN')
  1 ('GLDriver', 'READ-NEEDS-RERUN')
  11 ('GLDriver', 'SLOT-ONLY')
  17 ('GLEngine', 'CHAINED-UNRESOLVED')
  46 ('GLEngine', 'NO-READ')
  389 ('GLEngine', 'SLOT-ONLY')
  1 ('VA', 'READ-NEEDS-RERUN')
  17 ('libGLProgrammability', 'CHAINED-UNRESOLVED')
  17 ('libGLProgrammability', 'NO-READ')
  17 ('libGLProgrammability', 'NO-REFS-UNKNOWN')
  9 ('libGLProgrammability', 'READ-NEEDS-RERUN')
  38 ('libGLProgrammability', 'SLOT-ONLY')
