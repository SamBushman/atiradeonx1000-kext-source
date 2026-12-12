# #328: the fnfuzz indirect-branch guard was never installed on the stock image

## Why `mprotect` on the stock text fails (established, `mp2.c`, `mp2_out.txt`, `mp3_out.txt`)
Program `mp2` (built on the G5 with ld64, `dlopen` + `vm_region_64` + `mprotect` + `vm_protect`) on the stock `/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib` and on a user-owned copy of it:
* the image is at its prebound address `0x97b7b000`; `vm_region` reports for its text `90000000-a0000000 prot r-- max r-- reserved=1` = dyld's **shared region** (0x90000000-0xa0000000), a read-only shared mapping;
* `mprotect(text, RWX)` -> -1 `errno 13 EACCES`, page by page 163/163 pages fail; `vm_protect(RWX)` and `vm_protect(RWX|VM_PROT_COPY)` -> `kr 2` (KERN_PROTECTION_FAILURE);
* `vm_protect(RW|VM_PROT_COPY)` -> `kr 0`: the range becomes a private copy-on-write mapping, `prot rw- max rw-` (no x bit; Tiger/PPC does not enforce NX, `Tests/userspace/gld_sc/nxtest.c`, so the code still runs).
The rebuilt image (loaded outside the shared region, e.g. 0x605000) reports `prot r-x max rwx` and `mprotect` succeeds. So whichever stock library is prebound into the shared region (a user-owned copy loads at the same prebound address while it is the only one) is unguardable by `mprotect`.

## Fix (`Tests/userspace/fnfuzz.c`, `guard_install`)
If `mprotect` fails, `vm_protect(lo, len, 0, RW|VM_PROT_COPY)` is tried; the breadcrumb is only `T guard mprotect failed` when that fails too. Harness `fnfuzz_E4` (md5 42c68647fbe0e3e25b09e95019aa7727, gcc-7 -O1 -w -ldl, ld64): the row `___initialize_Cplusplus` on the k325 image still 0 differ, no `guard mprotect failed` breadcrumb.

## Can unguarded stock children reach wild execution? Yes (`census_summary.txt`, `wild.sh`)
`fnfuzz_E4` with the stock guarded, ctx ledger `led_ctx.k325.tsv` (k325 sbs), 12 trials per function, breadcrumb counting of `W wild branch ... (cur_img 0)`: stopped after 5902 children (ledger id ~346; stopped because the G5 load passed 7): 124 stock-side wild branches in 31 functions, 75 distinct targets: 65 into the null page, 46 into the harness arena (0x50000000 range, PRNG-filled data), 13 to other data addresses. Every stock target recurs in the rebuilt run. In the old harness those 59 non-null branches were executed for real in the stock child (the rebuilt side was guarded), i.e. random data executed as code, the `attn` hazard of #273. The plain and rz ledgers were not run (load). Not shown: that a stock child executed `attn`; that the Dec 11 panic is of this kind (that process was `fnfuzz_gs26`, built before the guard existed, so its rebuilt side was unguarded too).
