# ava_push_reservation_word(resv, word, kind) VA stock 0x7760, 204 bytes (fork F, Dec 19). Decode: kind 3: resv+0x14 != 0 -> store word at *(resv+0x20) (cursor, used as an ADDRESS), cursor += 4, ret 1. kind 4: resv+0x28 != 0 -> same with cursor resv+0x34. kind 1: resv+0 != 0; cursor = resv+0xc, limit = resv+0x10; cursor <= limit (unsigned) -> 7798: resv+0xc += 4, resv+4 += 1, *cursor = word, ret 1 (the unhit block); cursor > limit -> 77bc (clears +0x28, +0, +0x14, ret 0). Other kinds / zero flags -> 7840 (ret 0). The random-pointer cursor was why only 1 trial in 100 completed. Alternatives below: kind 1 ok (weight 3), kind 1 cursor > limit, kind 3, kind 4, kind 2, kind 1 with resv+0 = 0. UNRUN on G5; emulator check done for 7798.
type PRBUF 0x400
type PRESV_OK 0x80
  set 0x0 1
  set 0x4 0
  ptr 0xc PRBUF
  set 0x10 0xffffffff
  set 0x14 1
  ptr 0x20 PRBUF
  set 0x28 1
  ptr 0x34 PRBUF
type PRESV_OVER 0x80
  set 0x0 1
  ptr 0xc PRBUF
  set 0x10 0
type PRESV_OFF 0x80
  set 0x0 0
func ava_push_reservation_word
  arg 0 ptr PRESV_OK
  arg 1 pick 0 1 0x12345678 0xffffffff
  arg 2 pick 1
func ava_push_reservation_word
  arg 0 ptr PRESV_OK
  arg 1 pick 0 1 0x12345678
  arg 2 pick 1
func ava_push_reservation_word
  arg 0 ptr PRESV_OK
  arg 1 pick 0 1 0x12345678
  arg 2 pick 1
func ava_push_reservation_word
  arg 0 ptr PRESV_OVER
  arg 1 pick 0 1
  arg 2 pick 1
func ava_push_reservation_word
  arg 0 ptr PRESV_OK
  arg 1 pick 0 1 0x12345678
  arg 2 pick 3
func ava_push_reservation_word
  arg 0 ptr PRESV_OK
  arg 1 pick 0 1 0x12345678
  arg 2 pick 4
func ava_push_reservation_word
  arg 0 ptr PRESV_OK
  arg 1 pick 0 1
  arg 2 pick 2
func ava_push_reservation_word
  arg 0 ptr PRESV_OFF
  arg 1 pick 0 1
  arg 2 pick 1
