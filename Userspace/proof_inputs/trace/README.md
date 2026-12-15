# TRACE-EQUIVALENT inputs (fork H, Dec 15)
Not a closed state. Reproduce on the dev laptop (no venv module here: `pip install --target .pylib unicorn==2.1.4`, `.pylib` is git-excluded):

    PYTHONPATH=Tools/userspace/emu:.pylib python3 Tools/userspace/emu/libgl_stub_check.py STOCK_libGL HEAD_libGL ledger_libgl_imp.tsv symbol_map.tsv libGL.nm Userspace/libGL/ppc/ledger.tsv arity_libgl.tsv
    (CONTROL=1 pairs each stock stub with the NEXT head stub: must give 0 identical)

* libgl_stubcheck_head.txt: head image (IMAGES.md md5 d387cb69...), 890 stubs, 888 identical tail-call records, 682 distinct slots; the 2 others are _CGLGetCurrentContext / _CGLSetCurrentContext (no tail call; covered by the census).
* libgl_stubcheck_head_mismatch_control.txt: control, 0 of 890 identical.
* trace_rows.tsv (Tools/userspace/proof_trace.py): rows from F's censuses (image 'pre-head' = corpus 3c4e11b1, NOT the head image) plus the head-image stub-check rows.
Gaps stated in Userspace/libGL/ppc/EVIDENCE_trace_diff.md: marker-mismatch refetch path, slot targets (filled at run time), stack-passed stub arguments.
