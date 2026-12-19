# #376 proof (fork G, Dec 19): GLDriver Scheduler__selectNextNode read uninitialised locals

Root cause: part_045.c Scheduler__selectNextNode wrote SelectWord__selectWhereMasked / maskUnused results to fr+48 / fr+52 and then stored the never-written locals stackArgB8 / stackArgBC to copyInst+0x9c and operandRecord+0x10. Stock: `stw 0x68(r1),0x9c(r30)` (value 01010001); rebuilt: `stw r31,0x9c(r29)` (a stale node pointer, 01922c70). Fix: branch gld-sched-selectnext-uninit-376, commit 66207bf2 (GLDriver md5 1d4ef5500ce3bfe254c6c176d1e2b552, swap set head3xx2).

Evidence (d_nio_inout_loop_acc.frag, u=0.1, 16x16, G5):
- Scheduler call log (dsch_*.txt, fragment program run): stock 326 calls; old rebuilt 309 (diverges at the first copy-node enqueue: compareNodes missing); head3xx2 326, name sequence identical to stock.
- R520 final records (dasm_*.txt): stock nrec=12; old rebuilt 11; head3xx2 nrec=12, all 216 record words identical to stock.
- Pass instruction counts (dpass_*.txt): head3xx2 = stock at every pass (92,90,91,91,91,91,54,33,29,29,30,29,31; stock also has a trimOutputChain breakpoint the head symbol list lacks).
- arith4 (arith4_*.txt, a4join.txt): head3xx -> head3xx2 changes exactly two rows, both to stock: d_nio_inout_loop_acc (04cfd7d3 -> 32ee95c5 = stock) and d_tl_two_textures (ca40ae7d -> 9c323dc5 = stock). Seven rows still differ from stock in head3xx2 and head3xx alike and in headf360 (d_sa_float, d_sa_vec3 is not among them; list: d_nio_expr_chain, d_sa_array_member, d_sa_float, d_sa_loop, d_sa_mat_member, d_sa_nested, d_sa_vec3): not touched by this fix, not attributed.
- swapwin51 (full suite) vs head3xx: exec, arith55, arith2v, arith3a/3b, ffmatrix and t108 identical; arith4 only the two rows above.
- Image stream diff vs d8246b31: 4454 SAME, 1 SIZE (Scheduler__selectNextNode 1648->1652), 15 STREAM (data-address displacement of 0x10 only). vs f360 also the known #371/#373/#375 functions.
