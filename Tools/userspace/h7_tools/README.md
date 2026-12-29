# fork H ingest / evaluation helpers (copied from ~/g5logs/proof_ledger/h7, Dec 29)
ingest_chunk.sh TAG DIR LEDGER ADDRCHK NOTE SPECDESC : GLEngine native chunk ingest (calls ingest_gle3.sh, unlist.py, releases stale/pending lists, copies the run's gate files into runs/<tag>/). evalpair.sh pulls a/b legs from the G5 and evaluates with gle_eval.py. These scripts hard-code $HOME/g5logs/proof_ledger/{h7,wt}; they are provenance for the ingests, not a portable tool.
Typed-d counting (f2ffe1ca8): PROOF_DUMP_STRICT_RET=out.tsv python3 Tools/userspace/proof_ledger.py ; count_typed_d.py out.tsv.
