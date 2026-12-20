VA directed specs (fork F, Dec 19), image VA 76ef8913 stock addresses from the stock VA image. Emulator-checked (one func alternative at a time, `pick` field values replaced by one value because the emulator does not support `pick`/`u8` range): 
- fr_va_slot20_enqueue.spec: reaches 4280, 42d8, 42f4, 433c and the callee short paths 3da0 / 2a80 (the ring + command-buffer cursors made valid; limit 0xffffffff).
- fr_va_get_image_descs.spec: arg1 = array of 4 record pointers, count 0..3: reaches 3850 (the per-trial-unhit block) and 38b0.
- fr_va_push_reservation_word.spec: 8 alternatives: kind 1 (reaches 7798, the per-trial-unhit block, weight 3), kind 1 cursor > limit (77bc), kind 3 (77e0), kind 4 (7810), kind 2 and flag-0 (7840).
Why the plain runs failed: each takes a pointer argument (an out array of record pointers / the reservation cursor used as an address / the command buffer) that was a random int. UNRUN on G5.
