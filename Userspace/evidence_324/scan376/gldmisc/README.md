# gldmisc evidence (fork G, Dec 19)

* `gldmisc.c` - same source as Tests/userspace/gldmisc/gldmisc.c (branch gld-bitmap-origin-380).
* `runs/` - stock vs head3xx4 vs head3xx5 outputs (swapwin88/89/90): bitmap stock==head3xx5 at fills 0/5a5a5a5a/a5a5a5a5; head3xx4 differs (#380).
* `image_stream_diff_gld_1d4ef550_to_8137f06c.tsv` - image_stream_diff.py head3xx4 -> head3xx5 GLDriver: 4454 SAME; `glBitmap_impl` FRAME (the fix); 15 STREAM rows whose first difference is the constant-pool label `@_C.153.12523` -> `@_C.153.12525` (displacement only, the pool after glBitmap_impl moved) and `dyld_stub_binding_helper` (stub displacement).
