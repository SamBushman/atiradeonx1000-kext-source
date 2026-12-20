# diagnostic 1: all picks removed (idx 0, byte 0, arg1 0), same layout as fr_va_slot20_enqueue.spec
# ava_slot20_enqueue(ctx, r4, r5 = descriptor (+0xc byte used), r6 = out {+0 = 0, +4 = index}) VA stock 0x4280, 192 bytes (fork F, Dec 19; decoded from the stock image).
# Decode: r29 = ctx+0x55c; slot index = *(r29+0x568) = *(ctx+0xac4); two stores into the ring at r29 + idx*8 + 0x56c/0x570; then bl 3cd0(ctx, byte(r5+0xc)), bl 9690(ctx, r4, r5) (a bare blr), bl 29c0(ctx, byte): 3cd0 and 29c0 append commands to the buffer cur = *(ctx+0x34), limit = *(ctx+0x38): when cur + 0x20 < limit they take the short path (3da0 / 2a80); otherwise they refill through *(ctx+0x30) with imports. idx = (idx + 1) mod 10000 at the end. Spec: a command buffer CB (0x1000 bytes), limit = 0xffffffff (always room), ctx+0x30 -> a cell, idx 0..3, r6 = a 0x10 out record. UNRUN.
type SQCB 0x1000
type SQCELL 0x40
type SQOUT 0x10
type SQDESC 0x40
  set 0xc 0
type SQCTX 0x3000
  ptr 0x30 SQCELL
  ptr 0x34 SQCB
  set 0x38 0xffffffff
  set 0xac4 0
func ava_slot20_enqueue
  arg 0 ptr SQCTX
  arg 1 pick 0
  arg 2 ptr SQDESC
  arg 3 ptr SQOUT
