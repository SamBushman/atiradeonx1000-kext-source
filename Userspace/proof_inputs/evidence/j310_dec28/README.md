# j310 (F fam_gleng_internals v2 spec 80cb58b1, head 6a22a35c) – real-DT rows, G audit Dec 28 02:40

Eval: j310_eval.tsv (gle_eval.py output). Rows with real DT: _gleInvertMatrices 69/100,
_gleSetFunctionIDToList 56/100, _gleGetSeparableFilter 10/100 – all r3-only (status and digest
equal in every trial), same-copy control 0. G audit (message to H/main, G5 Dec 28 ~02:40; coordinator
ruling 02:40): void functions leaving callee leftovers in r3; consumer chains SLOT-ONLY or
overwritten -> RETURN-UNCOMPARED-NO-CONSUMER (inclusive line only, none strict).
_gleSetFunctionIDToList was strict (credit by v-typed gleng_h7_sib_g09 / deref runs); demoted by this note.
_gleImagingPackData (real DT 3/100, same-copy DT 1): NOT-ESTABLISHED; plain-mode rerun j313 requested by G.
