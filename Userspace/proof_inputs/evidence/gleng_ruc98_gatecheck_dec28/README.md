# GLEngine Exec rows eligible for RETURN-UNCOMPARED-NO-CONSUMER (G dispatch-slot enumeration 5ded2f409), gate check, Dec 28
G table: all 98 rows ELIGIBLE (libGL stubs tail-call; GLEngine has zero calls through the table). Static enumeration only; application or plugin reads of the table pointer are not covered.
5 rows have a bctrl inside an exported void GL API function returning r3 to the application: accepted under void-API semantics (caveat): _glFrustum_Exec, _glMapGrid2d_Exec, _glMapVertexAttrib1dARB_Exec, _glMapVertexAttrib2fARB_Exec, _glOrtho_Exec.
_glMultiDrawArrays_Exec and _glMultiDrawElementArrayAPPLE_Exec are excluded (not in G's 98).
gate_table.tsv: each row's own run (j277_00 / j278_01 / j279_02, image 6a22a35c) against the credit gates (sameDT 0, stock-normal>=20, rot DT>=20, rot both-normal>=20, all true-extent blocks hit, real DT 0 for typed-v runs).
RUC is an inclusive-only credit for rows whose numeric differential credit passed; a row that fails these gates has no credit to carry, so it is not moved. Result: see PR/commit message.
