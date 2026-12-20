type AVSLOT 0x100
type AVWORDS 0x100
type AVTBL 0x2000
type AVALLOC 0x800
  ptr 0x458 AVTBL
type AVHWVT 0x200
  fnqp 0x16c 1 AVTBL
  fnq 0x138 4 0
type AVHW 0x20
  ptr 0x0 AVHWVT
type AVCOMP 0x800
  ptr 0x30c AVHW
  ptr 0x6c4 AVALLOC
type AVVRVT 0x100
  fnq 0x50 2 0
  fnq 0x60 3 0
type AVVREG 0x200
  ptr 0x0 AVVRVT
type AVINFO_v0 0x40
  set 0x8 0
type AVVT_v0 0x100
  fnq 0x14 0 0
  fnq 0x50 5 0
  fnq 0x24 6 0
  fnq 0x60 7 0
type AVINST_v0 0x300
  ptr 0x0 AVVT_v0
  ptr 0x88 AVINFO_v0
  set 0x98 0
  set 0x11c 0
  ptr 0x90 AVVREG
  ptr 0xa8 AVVREG
  ptr 0xc0 AVVREG
  ptr 0xd8 AVVREG
type AVTHIS_v0 0x200
  ptr 0x8 AVSLOT
  ptr 0xc AVCOMP
  ptr 0x44 AVWORDS
  set 0x58 1
  set 0x7c 0
  ptr 0x88 AVINFO_v0
type AVINFO_v1 0x40
  set 0x8 0
type AVVT_v1 0x100
  fnq 0x14 0 1
  fnq 0x50 5 0
  fnq 0x24 6 0
  fnq 0x60 7 0
type AVINST_v1 0x300
  ptr 0x0 AVVT_v1
  ptr 0x88 AVINFO_v1
  set 0x98 0
  set 0x11c 0
  ptr 0x90 AVVREG
  ptr 0xa8 AVVREG
  ptr 0xc0 AVVREG
  ptr 0xd8 AVVREG
type AVTHIS_v1 0x200
  ptr 0x8 AVSLOT
  ptr 0xc AVCOMP
  ptr 0x44 AVWORDS
  set 0x58 1
  set 0x7c 0
  ptr 0x88 AVINFO_v1
type AVINFO_v2 0x40
  set 0x8 0
type AVVT_v2 0x100
  fnq 0x14 0 2
  fnq 0x50 5 0
  fnq 0x24 6 0
  fnq 0x60 7 0
type AVINST_v2 0x300
  ptr 0x0 AVVT_v2
  ptr 0x88 AVINFO_v2
  set 0x98 0
  set 0x11c 0
  ptr 0x90 AVVREG
  ptr 0xa8 AVVREG
  ptr 0xc0 AVVREG
  ptr 0xd8 AVVREG
type AVTHIS_v2 0x200
  ptr 0x8 AVSLOT
  ptr 0xc AVCOMP
  ptr 0x44 AVWORDS
  set 0x58 1
  set 0x7c 0
  ptr 0x88 AVINFO_v2
type AVINFO_v3 0x40
  set 0x8 0
type AVVT_v3 0x100
  fnq 0x14 0 3
  fnq 0x50 5 0
  fnq 0x24 6 0
  fnq 0x60 7 0
type AVINST_v3 0x300
  ptr 0x0 AVVT_v3
  ptr 0x88 AVINFO_v3
  set 0x98 0
  set 0x11c 0
  ptr 0x90 AVVREG
  ptr 0xa8 AVVREG
  ptr 0xc0 AVVREG
  ptr 0xd8 AVVREG
type AVTHIS_v3 0x200
  ptr 0x8 AVSLOT
  ptr 0xc AVCOMP
  ptr 0x44 AVWORDS
  set 0x58 1
  set 0x7c 0
  ptr 0x88 AVINFO_v3
type AVINFO_v4 0x40
  set 0x8 0
type AVVT_v4 0x100
  fnq 0x14 0 0
  fnq 0x50 5 0
  fnq 0x24 6 0
  fnq 0x60 7 0
type AVINST_v4 0x300
  ptr 0x0 AVVT_v4
  ptr 0x88 AVINFO_v4
  set 0x98 0
  set 0x11c 2
  ptr 0x90 AVVREG
  ptr 0xa8 AVVREG
  ptr 0xc0 AVVREG
  ptr 0xd8 AVVREG
type AVTHIS_v4 0x200
  ptr 0x8 AVSLOT
  ptr 0xc AVCOMP
  ptr 0x44 AVWORDS
  set 0x58 1
  set 0x7c 0
  ptr 0x88 AVINFO_v4
type AVINFO_v5 0x40
  set 0x8 0
type AVVT_v5 0x100
  fnq 0x14 0 0
  fnq 0x50 5 0
  fnq 0x24 6 0
  fnq 0x60 7 0
type AVINST_v5 0x300
  ptr 0x0 AVVT_v5
  ptr 0x88 AVINFO_v5
  set 0x98 0
  set 0x11c 3
  ptr 0x90 AVVREG
  ptr 0xa8 AVVREG
  ptr 0xc0 AVVREG
  ptr 0xd8 AVVREG
type AVTHIS_v5 0x200
  ptr 0x8 AVSLOT
  ptr 0xc AVCOMP
  ptr 0x44 AVWORDS
  set 0x58 1
  set 0x7c 0
  ptr 0x88 AVINFO_v5
type AVINFO_v6 0x40
  set 0x8 52
type AVVT_v6 0x100
  fnq 0x14 0 0
  fnq 0x50 5 0
  fnq 0x24 6 0
  fnq 0x60 7 0
type AVINST_v6 0x300
  ptr 0x0 AVVT_v6
  ptr 0x88 AVINFO_v6
  set 0x98 0
  set 0x11c 0
  ptr 0x90 AVVREG
  ptr 0xa8 AVVREG
  ptr 0xc0 AVVREG
  ptr 0xd8 AVVREG
type AVTHIS_v6 0x200
  ptr 0x8 AVSLOT
  ptr 0xc AVCOMP
  ptr 0x44 AVWORDS
  set 0x58 1
  set 0x7c 1
  ptr 0x88 AVINFO_v6
type AVINFO_v7 0x40
  set 0x8 52
type AVVT_v7 0x100
  fnq 0x14 0 0
  fnq 0x50 5 0
  fnq 0x24 6 0
  fnq 0x60 7 0
type AVINST_v7 0x300
  ptr 0x0 AVVT_v7
  ptr 0x88 AVINFO_v7
  set 0x98 0
  set 0x11c 0
  ptr 0x90 AVVREG
  ptr 0xa8 AVVREG
  ptr 0xc0 AVVREG
  ptr 0xd8 AVVREG
type AVTHIS_v7 0x200
  ptr 0x8 AVSLOT
  ptr 0xc AVCOMP
  ptr 0x44 AVWORDS
  set 0x58 1
  set 0x7c 0
  ptr 0x88 AVINFO_v7
type AVINFO_v8 0x40
  set 0x8 52
type AVVT_v8 0x100
  fnq 0x14 0 2
  fnq 0x50 5 0
  fnq 0x24 6 0
  fnq 0x60 7 0
type AVINST_v8 0x300
  ptr 0x0 AVVT_v8
  ptr 0x88 AVINFO_v8
  set 0x98 0
  set 0x11c 0
  ptr 0x90 AVVREG
  ptr 0xa8 AVVREG
  ptr 0xc0 AVVREG
  ptr 0xd8 AVVREG
type AVTHIS_v8 0x200
  ptr 0x8 AVSLOT
  ptr 0xc AVCOMP
  ptr 0x44 AVWORDS
  set 0x58 1
  set 0x7c 1
  ptr 0x88 AVINFO_v8
func R300VMachineAssembler__vslot14_assembleInstruction
  arg 0 ptr AVTHIS_v0
  arg 1 ptr AVINST_v0
func R300VMachineAssembler__vslot14_assembleInstruction
  arg 0 ptr AVTHIS_v1
  arg 1 ptr AVINST_v1
func R300VMachineAssembler__vslot14_assembleInstruction
  arg 0 ptr AVTHIS_v2
  arg 1 ptr AVINST_v2
func R300VMachineAssembler__vslot14_assembleInstruction
  arg 0 ptr AVTHIS_v3
  arg 1 ptr AVINST_v3
func R300VMachineAssembler__vslot14_assembleInstruction
  arg 0 ptr AVTHIS_v4
  arg 1 ptr AVINST_v4
func R300VMachineAssembler__vslot14_assembleInstruction
  arg 0 ptr AVTHIS_v5
  arg 1 ptr AVINST_v5
func R300VMachineAssembler__vslot14_assembleInstruction
  arg 0 ptr AVTHIS_v6
  arg 1 ptr AVINST_v6
func R300VMachineAssembler__vslot14_assembleInstruction
  arg 0 ptr AVTHIS_v7
  arg 1 ptr AVINST_v7
func R300VMachineAssembler__vslot14_assembleInstruction
  arg 0 ptr AVTHIS_v8
  arg 1 ptr AVINST_v8
