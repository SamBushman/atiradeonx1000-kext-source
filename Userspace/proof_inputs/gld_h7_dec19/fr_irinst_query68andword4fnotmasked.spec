# IRInst__query68AndWord4fNotMasked (stock 10e744) directed spec (fork F, Dec 19): vtable +0x68 returns the query (fnq 0/1), word inst[0x4f] (byte offset 0x13c) is the register class; classes 6,7,0x18 (mask 0x1c000c0 below 0x19) return 0, others 1. One alternative per (query, class) so the emulator check is exact; the harness also picks the class from a small set.
type IQNA 0x100
  fnq 0x68 0 0
type IQNB 0x100
  fnq 0x68 0 1
type IQ0 0x200
  ptr 0x0 IQNA
  set 0x13c 0x0
type IQ1 0x200
  ptr 0x0 IQNB
  set 0x13c 0x0
type IQ2 0x200
  ptr 0x0 IQNB
  set 0x13c 0x6
type IQ3 0x200
  ptr 0x0 IQNB
  set 0x13c 0x7
type IQ4 0x200
  ptr 0x0 IQNB
  set 0x13c 0x18
type IQ5 0x200
  ptr 0x0 IQNB
  set 0x13c 0x19
type IQ6 0x200
  ptr 0x0 IQNB
  set 0x13c 0x1a
type IQ7 0x200
  ptr 0x0 IQNB
  set 0x13c 0x30
func IRInst__query68AndWord4fNotMasked
  arg 0 ptr IQ0
func IRInst__query68AndWord4fNotMasked
  arg 0 ptr IQ1
func IRInst__query68AndWord4fNotMasked
  arg 0 ptr IQ2
func IRInst__query68AndWord4fNotMasked
  arg 0 ptr IQ3
func IRInst__query68AndWord4fNotMasked
  arg 0 ptr IQ4
func IRInst__query68AndWord4fNotMasked
  arg 0 ptr IQ5
func IRInst__query68AndWord4fNotMasked
  arg 0 ptr IQ6
func IRInst__query68AndWord4fNotMasked
  arg 0 ptr IQ7
