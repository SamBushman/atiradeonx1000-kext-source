# FAMILY spec: GLEngine *_Exec / *_ListExec (594 open rows), fork F Dec 20 (gen_exec.py). ctx = GL context: +0x4a10 short (alt A: >= 0x8000 so `-1 < (short)` fails -> state OK path; alt B: 0..0x7fff), +0x7574 error latch, +0x53e8 list header, +0x4de0/+0x4df8 hook, objfill block at +0x5000. Args typed from decompiled parameter names (pointer-like -> CX_DATA). RUN WITHOUT FNFUZZ_LISTCTX. NOT emulator-verified.
type EX_O5430 0x40 share
  ptr 0x20 EX_OBJ360
type EX_OBJ4E0 0x4e0 share
  randfill 0 0x4e0 0x40
type EX_OBJ360 0x360 share
  randfill 0 0x360 0x40
type EX_OBJ660 0x660 share
  randfill 0 0x660 0x40
type EX_OBJ240 0x240 share
  randfill 0 0x240 0x40
type EX_OBJF0 0xf0 share
  randfill 0 0xf0 0x40
type EX_RINF 0x120 share
  u32 0x44 1 3
  u8 0x79 0 1
  randfill 0x80 0x40 0x40000000
type EX_SHP 0x8040
  u8 0x8024 0 1
type CX_DATA 0x100
  randfill 0 0x100 0x40000000
type CX_NAMES 0x40
  pick 0x0 0 1 2 5
  pick 0x4 0 1 2 5
  pick 0x8 0 1 2 5
  pick 0xc 0 1 2 5
  pick 0x10 0 1 2 5
  pick 0x14 0 1 2 5
  pick 0x18 0 1 2 5
  pick 0x1c 0 1 2 5
  pick 0x20 0 1 2 5
  pick 0x24 0 1 2 5
  pick 0x28 0 1 2 5
  pick 0x2c 0 1 2 5
  pick 0x30 0 1 2 5
  pick 0x34 0 1 2 5
  pick 0x38 0 1 2 5
  pick 0x3c 0 1 2 5

type VXLIST 0x1000
type VXLH 0x8000
  u32 0x10 0 0
  ptr 0x14 VXLIST
  set 0x18 0x400
type VXTAB 0x400
  randfill 0 0x400 0x40000000

type EX_CTXAa 0x5600
  fnq 0x4884 4 0 1
  fnq 0x28 5 0 1
  fnq 0x4de0 6 0 1
  fnq 0x4a08 7 0 1
  fnq 0x49e0 8 0 1
  fnq 0x49e4 9 0 1
  fnq 0x49e8 10 0 1
  fnq 0x49ec 11 0 1
  fnq 0x49f0 8 0 1
  fnq 0x49f4 9 0 1
  fnq 0x49f8 10 0 1
  fnq 0x49fc 11 0 1
  fnq 0x4a00 8 0 1
  fnq 0x4a04 9 0 1
  fnq 0x4788 10 0 1
  fnq 0x4710 11 0 1
  fnq 0x470c 8 0 1
  fnq 0x47ac 9 0 1
  fnq 0x46ac 10 0 1
  fnq 0x481c 11 0 1
  fnq 0x46a8 8 0 1
  fnq 0x46a4 9 0 1
  fnq 0x4810 10 0 1
  fnq 0x4894 11 0 1
  fnq 0x4700 8 0 1
  fnq 0x4718 9 0 1
  fnq 0x469c 10 0 1
  fnq 0x4704 11 0 1
  fnq 0x46f0 8 0 1
  fnq 0x47b4 9 0 1
  fnq 0x46f4 10 0 1
  fnq 0x47dc 11 0 1
  fnq 0x479c 8 0 1
  fnq 0x47bc 9 0 1
  fnq 0x46a0 10 0 1
  fnq 0x46fc 11 0 1
  fnq 0x46f8 8 0 1
  pick 0x4858 0x1000 0x2000
  pick 0x485c 0x1000 0x2000
  rand 0x20
  rand 0x24
  rand 0xd8
  u8 0x4df8 1 1
  u16 0x4a10 0x8000 0xffff
  ptr 0x4674 VXTAB
  pick 0x7574 0 0x501
  objfill 0x5000 0x400
  ptr 0x5148 EX_SHP
  ptr 0x468c EX_RINF
  ptr 0x5430 EX_O5430
  ptr 0x5420 EX_OBJ4E0
  ptr 0x4a60 EX_OBJ360
  ptr 0x4684 EX_OBJ660
  ptr 0x4dd0 EX_OBJ240
  ptr 0x2e58 EX_OBJ240
  ptr 0x4dd4 EX_OBJ240
  ptr 0x744c EX_OBJF0
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0
type EX_CTXAb 0x5600
  fnq 0x4884 4 0 1
  fnq 0x28 5 0 1
  fnq 0x4de0 6 0 1
  fnq 0x4a08 7 0 1
  fnq 0x49e0 8 0 1
  fnq 0x49e4 9 0 1
  fnq 0x49e8 10 0 1
  fnq 0x49ec 11 0 1
  fnq 0x49f0 8 0 1
  fnq 0x49f4 9 0 1
  fnq 0x49f8 10 0 1
  fnq 0x49fc 11 0 1
  fnq 0x4a00 8 0 1
  fnq 0x4a04 9 0 1
  fnq 0x4788 10 0 1
  fnq 0x4710 11 0 1
  fnq 0x470c 8 0 1
  fnq 0x47ac 9 0 1
  fnq 0x46ac 10 0 1
  fnq 0x481c 11 0 1
  fnq 0x46a8 8 0 1
  fnq 0x46a4 9 0 1
  fnq 0x4810 10 0 1
  fnq 0x4894 11 0 1
  fnq 0x4700 8 0 1
  fnq 0x4718 9 0 1
  fnq 0x469c 10 0 1
  fnq 0x4704 11 0 1
  fnq 0x46f0 8 0 1
  fnq 0x47b4 9 0 1
  fnq 0x46f4 10 0 1
  fnq 0x47dc 11 0 1
  fnq 0x479c 8 0 1
  fnq 0x47bc 9 0 1
  fnq 0x46a0 10 0 1
  fnq 0x46fc 11 0 1
  fnq 0x46f8 8 0 1
  pick 0x4858 0x1000 0x2000
  pick 0x485c 0x1000 0x2000
  rand 0x20
  rand 0x24
  rand 0xd8
  u8 0x4df8 0 0
  u16 0x4a10 0x8000 0xffff
  ptr 0x4674 VXTAB
  pick 0x7574 0 0x501
  objfill 0x5000 0x400
  ptr 0x5148 EX_SHP
  ptr 0x468c EX_RINF
  ptr 0x5430 EX_O5430
  ptr 0x5420 EX_OBJ4E0
  ptr 0x4a60 EX_OBJ360
  ptr 0x4684 EX_OBJ660
  ptr 0x4dd0 EX_OBJ240
  ptr 0x2e58 EX_OBJ240
  ptr 0x4dd4 EX_OBJ240
  ptr 0x744c EX_OBJF0
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0

type EX_CTXBa 0x5600
  fnq 0x4884 4 0 1
  fnq 0x28 5 0 1
  fnq 0x4de0 6 0 1
  fnq 0x4a08 7 0 1
  fnq 0x49e0 8 0 1
  fnq 0x49e4 9 0 1
  fnq 0x49e8 10 0 1
  fnq 0x49ec 11 0 1
  fnq 0x49f0 8 0 1
  fnq 0x49f4 9 0 1
  fnq 0x49f8 10 0 1
  fnq 0x49fc 11 0 1
  fnq 0x4a00 8 0 1
  fnq 0x4a04 9 0 1
  fnq 0x4788 10 0 1
  fnq 0x4710 11 0 1
  fnq 0x470c 8 0 1
  fnq 0x47ac 9 0 1
  fnq 0x46ac 10 0 1
  fnq 0x481c 11 0 1
  fnq 0x46a8 8 0 1
  fnq 0x46a4 9 0 1
  fnq 0x4810 10 0 1
  fnq 0x4894 11 0 1
  fnq 0x4700 8 0 1
  fnq 0x4718 9 0 1
  fnq 0x469c 10 0 1
  fnq 0x4704 11 0 1
  fnq 0x46f0 8 0 1
  fnq 0x47b4 9 0 1
  fnq 0x46f4 10 0 1
  fnq 0x47dc 11 0 1
  fnq 0x479c 8 0 1
  fnq 0x47bc 9 0 1
  fnq 0x46a0 10 0 1
  fnq 0x46fc 11 0 1
  fnq 0x46f8 8 0 1
  pick 0x4858 0x1000 0x2000
  pick 0x485c 0x1000 0x2000
  rand 0x20
  rand 0x24
  rand 0xd8
  u8 0x4df8 1 1
  u16 0x4a10 0 0x7fff
  ptr 0x4674 VXTAB
  pick 0x7574 0 0x501
  objfill 0x5000 0x400
  ptr 0x5148 EX_SHP
  ptr 0x468c EX_RINF
  ptr 0x5430 EX_O5430
  ptr 0x5420 EX_OBJ4E0
  ptr 0x4a60 EX_OBJ360
  ptr 0x4684 EX_OBJ660
  ptr 0x4dd0 EX_OBJ240
  ptr 0x2e58 EX_OBJ240
  ptr 0x4dd4 EX_OBJ240
  ptr 0x744c EX_OBJF0
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0
type EX_CTXBb 0x5600
  fnq 0x4884 4 0 1
  fnq 0x28 5 0 1
  fnq 0x4de0 6 0 1
  fnq 0x4a08 7 0 1
  fnq 0x49e0 8 0 1
  fnq 0x49e4 9 0 1
  fnq 0x49e8 10 0 1
  fnq 0x49ec 11 0 1
  fnq 0x49f0 8 0 1
  fnq 0x49f4 9 0 1
  fnq 0x49f8 10 0 1
  fnq 0x49fc 11 0 1
  fnq 0x4a00 8 0 1
  fnq 0x4a04 9 0 1
  fnq 0x4788 10 0 1
  fnq 0x4710 11 0 1
  fnq 0x470c 8 0 1
  fnq 0x47ac 9 0 1
  fnq 0x46ac 10 0 1
  fnq 0x481c 11 0 1
  fnq 0x46a8 8 0 1
  fnq 0x46a4 9 0 1
  fnq 0x4810 10 0 1
  fnq 0x4894 11 0 1
  fnq 0x4700 8 0 1
  fnq 0x4718 9 0 1
  fnq 0x469c 10 0 1
  fnq 0x4704 11 0 1
  fnq 0x46f0 8 0 1
  fnq 0x47b4 9 0 1
  fnq 0x46f4 10 0 1
  fnq 0x47dc 11 0 1
  fnq 0x479c 8 0 1
  fnq 0x47bc 9 0 1
  fnq 0x46a0 10 0 1
  fnq 0x46fc 11 0 1
  fnq 0x46f8 8 0 1
  pick 0x4858 0x1000 0x2000
  pick 0x485c 0x1000 0x2000
  rand 0x20
  rand 0x24
  rand 0xd8
  u8 0x4df8 0 0
  u16 0x4a10 0 0x7fff
  ptr 0x4674 VXTAB
  pick 0x7574 0 0x501
  objfill 0x5000 0x400
  ptr 0x5148 EX_SHP
  ptr 0x468c EX_RINF
  ptr 0x5430 EX_O5430
  ptr 0x5420 EX_OBJ4E0
  ptr 0x4a60 EX_OBJ360
  ptr 0x4684 EX_OBJ660
  ptr 0x4dd0 EX_OBJ240
  ptr 0x2e58 EX_OBJ240
  ptr 0x4dd4 EX_OBJ240
  ptr 0x744c EX_OBJF0
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0

type R1x0_EX_CTXAa 0x5600
  fnq 0x4884 4 0 1
  fnq 0x28 5 0 1
  fnq 0x4de0 6 0 1
  fnq 0x4a08 7 0 1
  fnq 0x49e0 8 0 1
  fnq 0x49e4 9 0 1
  fnq 0x49e8 10 0 1
  fnq 0x49ec 11 0 1
  fnq 0x49f0 8 0 1
  fnq 0x49f4 9 0 1
  fnq 0x49f8 10 0 1
  fnq 0x49fc 11 0 1
  fnq 0x4a00 8 0 1
  fnq 0x4a04 9 0 1
  fnq 0x4788 10 0 1
  fnq 0x4710 11 0 1
  fnq 0x470c 8 0 1
  fnq 0x47ac 9 0 1
  fnq 0x46ac 10 0 1
  fnq 0x481c 11 0 1
  fnq 0x46a8 8 0 1
  fnq 0x46a4 9 0 1
  fnq 0x4810 10 0 1
  fnq 0x4894 11 0 1
  fnq 0x4700 8 0 1
  fnq 0x4718 9 0 1
  fnq 0x469c 10 0 1
  fnq 0x4704 11 0 1
  fnq 0x46f0 8 0 1
  fnq 0x47b4 9 0 1
  fnq 0x46f4 10 0 1
  fnq 0x47dc 11 0 1
  fnq 0x479c 8 0 1
  fnq 0x47bc 9 0 1
  fnq 0x46a0 10 0 1
  fnq 0x46fc 11 0 1
  fnq 0x46f8 8 0 1
  pick 0x4858 0x1000 0x2000
  pick 0x485c 0x1000 0x2000
  rand 0x20
  rand 0x24
  rand 0xd8
  u8 0x4df8 1 1
  u16 0x4a10 0x8000 0xffff
  ptr 0x4674 VXTAB
  pick 0x7574 0 0x501
  objfill 0x5000 0x400
  ptr 0x5148 EX_SHP
  ptr 0x468c EX_RINF
  ptr 0x5430 EX_O5430
  ptr 0x5420 EX_OBJ4E0
  ptr 0x4a60 EX_OBJ360
  ptr 0x4684 EX_OBJ660
  ptr 0x4dd0 EX_OBJ240
  ptr 0x2e58 EX_OBJ240
  ptr 0x4dd4 EX_OBJ240
  ptr 0x744c EX_OBJF0
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0
  pick 0x324 0x0 0x1 0xffffffff
type R1x1_EX_CTXBa 0x5600
  fnq 0x4884 4 0 1
  fnq 0x28 5 0 1
  fnq 0x4de0 6 0 1
  fnq 0x4a08 7 0 1
  fnq 0x49e0 8 0 1
  fnq 0x49e4 9 0 1
  fnq 0x49e8 10 0 1
  fnq 0x49ec 11 0 1
  fnq 0x49f0 8 0 1
  fnq 0x49f4 9 0 1
  fnq 0x49f8 10 0 1
  fnq 0x49fc 11 0 1
  fnq 0x4a00 8 0 1
  fnq 0x4a04 9 0 1
  fnq 0x4788 10 0 1
  fnq 0x4710 11 0 1
  fnq 0x470c 8 0 1
  fnq 0x47ac 9 0 1
  fnq 0x46ac 10 0 1
  fnq 0x481c 11 0 1
  fnq 0x46a8 8 0 1
  fnq 0x46a4 9 0 1
  fnq 0x4810 10 0 1
  fnq 0x4894 11 0 1
  fnq 0x4700 8 0 1
  fnq 0x4718 9 0 1
  fnq 0x469c 10 0 1
  fnq 0x4704 11 0 1
  fnq 0x46f0 8 0 1
  fnq 0x47b4 9 0 1
  fnq 0x46f4 10 0 1
  fnq 0x47dc 11 0 1
  fnq 0x479c 8 0 1
  fnq 0x47bc 9 0 1
  fnq 0x46a0 10 0 1
  fnq 0x46fc 11 0 1
  fnq 0x46f8 8 0 1
  pick 0x4858 0x1000 0x2000
  pick 0x485c 0x1000 0x2000
  rand 0x20
  rand 0x24
  rand 0xd8
  u8 0x4df8 1 1
  u16 0x4a10 0 0x7fff
  ptr 0x4674 VXTAB
  pick 0x7574 0 0x501
  objfill 0x5000 0x400
  ptr 0x5148 EX_SHP
  ptr 0x468c EX_RINF
  ptr 0x5430 EX_O5430
  ptr 0x5420 EX_OBJ4E0
  ptr 0x4a60 EX_OBJ360
  ptr 0x4684 EX_OBJ660
  ptr 0x4dd0 EX_OBJ240
  ptr 0x2e58 EX_OBJ240
  ptr 0x4dd4 EX_OBJ240
  ptr 0x744c EX_OBJF0
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0
  pick 0x324 0x0 0x1 0xffffffff
type R1x2_EX_CTXAa 0x5600
  fnq 0x4884 4 0 1
  fnq 0x28 5 0 1
  fnq 0x4de0 6 0 1
  fnq 0x4a08 7 0 1
  fnq 0x49e0 8 0 1
  fnq 0x49e4 9 0 1
  fnq 0x49e8 10 0 1
  fnq 0x49ec 11 0 1
  fnq 0x49f0 8 0 1
  fnq 0x49f4 9 0 1
  fnq 0x49f8 10 0 1
  fnq 0x49fc 11 0 1
  fnq 0x4a00 8 0 1
  fnq 0x4a04 9 0 1
  fnq 0x4788 10 0 1
  fnq 0x4710 11 0 1
  fnq 0x470c 8 0 1
  fnq 0x47ac 9 0 1
  fnq 0x46ac 10 0 1
  fnq 0x481c 11 0 1
  fnq 0x46a8 8 0 1
  fnq 0x46a4 9 0 1
  fnq 0x4810 10 0 1
  fnq 0x4894 11 0 1
  fnq 0x4700 8 0 1
  fnq 0x4718 9 0 1
  fnq 0x469c 10 0 1
  fnq 0x4704 11 0 1
  fnq 0x46f0 8 0 1
  fnq 0x47b4 9 0 1
  fnq 0x46f4 10 0 1
  fnq 0x47dc 11 0 1
  fnq 0x479c 8 0 1
  fnq 0x47bc 9 0 1
  fnq 0x46a0 10 0 1
  fnq 0x46fc 11 0 1
  fnq 0x46f8 8 0 1
  pick 0x4858 0x1000 0x2000
  pick 0x485c 0x1000 0x2000
  rand 0x20
  rand 0x24
  rand 0xd8
  u8 0x4df8 1 1
  u16 0x4a10 0x8000 0xffff
  ptr 0x4674 VXTAB
  pick 0x7574 0 0x501
  objfill 0x5000 0x400
  ptr 0x5148 EX_SHP
  ptr 0x468c EX_RINF
  ptr 0x5430 EX_O5430
  ptr 0x5420 EX_OBJ4E0
  ptr 0x4a60 EX_OBJ360
  ptr 0x4684 EX_OBJ660
  ptr 0x4dd0 EX_OBJ240
  ptr 0x2e58 EX_OBJ240
  ptr 0x4dd4 EX_OBJ240
  ptr 0x744c EX_OBJF0
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0
  pick 0x324 0x0 0x1 0xffffffff
type R2x3_EX_CTXAa 0x5600
  fnq 0x4884 4 0 1
  fnq 0x28 5 0 1
  fnq 0x4de0 6 0 1
  fnq 0x4a08 7 0 1
  fnq 0x49e0 8 0 1
  fnq 0x49e4 9 0 1
  fnq 0x49e8 10 0 1
  fnq 0x49ec 11 0 1
  fnq 0x49f0 8 0 1
  fnq 0x49f4 9 0 1
  fnq 0x49f8 10 0 1
  fnq 0x49fc 11 0 1
  fnq 0x4a00 8 0 1
  fnq 0x4a04 9 0 1
  fnq 0x4788 10 0 1
  fnq 0x4710 11 0 1
  fnq 0x470c 8 0 1
  fnq 0x47ac 9 0 1
  fnq 0x46ac 10 0 1
  fnq 0x481c 11 0 1
  fnq 0x46a8 8 0 1
  fnq 0x46a4 9 0 1
  fnq 0x4810 10 0 1
  fnq 0x4894 11 0 1
  fnq 0x4700 8 0 1
  fnq 0x4718 9 0 1
  fnq 0x469c 10 0 1
  fnq 0x4704 11 0 1
  fnq 0x46f0 8 0 1
  fnq 0x47b4 9 0 1
  fnq 0x46f4 10 0 1
  fnq 0x47dc 11 0 1
  fnq 0x479c 8 0 1
  fnq 0x47bc 9 0 1
  fnq 0x46a0 10 0 1
  fnq 0x46fc 11 0 1
  fnq 0x46f8 8 0 1
  pick 0x4858 0x1000 0x2000
  pick 0x485c 0x1000 0x2000
  rand 0x20
  rand 0x24
  rand 0xd8
  u8 0x4df8 1 1
  u16 0x4a10 0x8000 0xffff
  ptr 0x4674 VXTAB
  pick 0x7574 0 0x501
  objfill 0x5000 0x400
  ptr 0x5148 EX_SHP
  ptr 0x468c EX_RINF
  ptr 0x5430 EX_O5430
  ptr 0x5420 EX_OBJ4E0
  ptr 0x4a60 EX_OBJ360
  ptr 0x4684 EX_OBJ660
  ptr 0x4dd0 EX_OBJ240
  ptr 0x2e58 EX_OBJ240
  ptr 0x4dd4 EX_OBJ240
  ptr 0x744c EX_OBJF0
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0
  pick 0x324 0x0 0x1 0xffffffff
type R2x4_EX_CTXBa 0x5600
  fnq 0x4884 4 0 1
  fnq 0x28 5 0 1
  fnq 0x4de0 6 0 1
  fnq 0x4a08 7 0 1
  fnq 0x49e0 8 0 1
  fnq 0x49e4 9 0 1
  fnq 0x49e8 10 0 1
  fnq 0x49ec 11 0 1
  fnq 0x49f0 8 0 1
  fnq 0x49f4 9 0 1
  fnq 0x49f8 10 0 1
  fnq 0x49fc 11 0 1
  fnq 0x4a00 8 0 1
  fnq 0x4a04 9 0 1
  fnq 0x4788 10 0 1
  fnq 0x4710 11 0 1
  fnq 0x470c 8 0 1
  fnq 0x47ac 9 0 1
  fnq 0x46ac 10 0 1
  fnq 0x481c 11 0 1
  fnq 0x46a8 8 0 1
  fnq 0x46a4 9 0 1
  fnq 0x4810 10 0 1
  fnq 0x4894 11 0 1
  fnq 0x4700 8 0 1
  fnq 0x4718 9 0 1
  fnq 0x469c 10 0 1
  fnq 0x4704 11 0 1
  fnq 0x46f0 8 0 1
  fnq 0x47b4 9 0 1
  fnq 0x46f4 10 0 1
  fnq 0x47dc 11 0 1
  fnq 0x479c 8 0 1
  fnq 0x47bc 9 0 1
  fnq 0x46a0 10 0 1
  fnq 0x46fc 11 0 1
  fnq 0x46f8 8 0 1
  pick 0x4858 0x1000 0x2000
  pick 0x485c 0x1000 0x2000
  rand 0x20
  rand 0x24
  rand 0xd8
  u8 0x4df8 1 1
  u16 0x4a10 0 0x7fff
  ptr 0x4674 VXTAB
  pick 0x7574 0 0x501
  objfill 0x5000 0x400
  ptr 0x5148 EX_SHP
  ptr 0x468c EX_RINF
  ptr 0x5430 EX_O5430
  ptr 0x5420 EX_OBJ4E0
  ptr 0x4a60 EX_OBJ360
  ptr 0x4684 EX_OBJ660
  ptr 0x4dd0 EX_OBJ240
  ptr 0x2e58 EX_OBJ240
  ptr 0x4dd4 EX_OBJ240
  ptr 0x744c EX_OBJF0
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0
  pick 0x324 0x0 0x1 0xffffffff
type R2x5_EX_CTXAa 0x5600
  fnq 0x4884 4 0 1
  fnq 0x28 5 0 1
  fnq 0x4de0 6 0 1
  fnq 0x4a08 7 0 1
  fnq 0x49e0 8 0 1
  fnq 0x49e4 9 0 1
  fnq 0x49e8 10 0 1
  fnq 0x49ec 11 0 1
  fnq 0x49f0 8 0 1
  fnq 0x49f4 9 0 1
  fnq 0x49f8 10 0 1
  fnq 0x49fc 11 0 1
  fnq 0x4a00 8 0 1
  fnq 0x4a04 9 0 1
  fnq 0x4788 10 0 1
  fnq 0x4710 11 0 1
  fnq 0x470c 8 0 1
  fnq 0x47ac 9 0 1
  fnq 0x46ac 10 0 1
  fnq 0x481c 11 0 1
  fnq 0x46a8 8 0 1
  fnq 0x46a4 9 0 1
  fnq 0x4810 10 0 1
  fnq 0x4894 11 0 1
  fnq 0x4700 8 0 1
  fnq 0x4718 9 0 1
  fnq 0x469c 10 0 1
  fnq 0x4704 11 0 1
  fnq 0x46f0 8 0 1
  fnq 0x47b4 9 0 1
  fnq 0x46f4 10 0 1
  fnq 0x47dc 11 0 1
  fnq 0x479c 8 0 1
  fnq 0x47bc 9 0 1
  fnq 0x46a0 10 0 1
  fnq 0x46fc 11 0 1
  fnq 0x46f8 8 0 1
  pick 0x4858 0x1000 0x2000
  pick 0x485c 0x1000 0x2000
  rand 0x20
  rand 0x24
  rand 0xd8
  u8 0x4df8 1 1
  u16 0x4a10 0x8000 0xffff
  ptr 0x4674 VXTAB
  pick 0x7574 0 0x501
  objfill 0x5000 0x400
  ptr 0x5148 EX_SHP
  ptr 0x468c EX_RINF
  ptr 0x5430 EX_O5430
  ptr 0x5420 EX_OBJ4E0
  ptr 0x4a60 EX_OBJ360
  ptr 0x4684 EX_OBJ660
  ptr 0x4dd0 EX_OBJ240
  ptr 0x2e58 EX_OBJ240
  ptr 0x4dd4 EX_OBJ240
  ptr 0x744c EX_OBJF0
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0
  pick 0x324 0x0 0x1 0xffffffff
func _glUniform4fvARB_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glUniform4fvARB_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glUniform4iARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glUniform4iARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glUniform4iARB_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glUniform4iARB_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glUniform4ivARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 0xffffffff
  arg 3 ptr CX_DATA
func _glUniform4ivARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 0xffffffff
  arg 3 ptr CX_DATA
func _glUniform4ivARB_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glUniform4ivARB_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glUniformMatrix2fvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 2
  arg 2 pick 0 1 2 0xffffffff
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 ptr CX_DATA
func _glUniformMatrix2fvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 2
  arg 2 pick 0 1 2 0xffffffff
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 ptr CX_DATA
func _glUniformMatrix2fvARB_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glUniformMatrix2fvARB_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glUniformMatrix3fvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 3
  arg 2 pick 0 1 2 0xffffffff
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 ptr CX_DATA
func _glUniformMatrix3fvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 3
  arg 2 pick 0 1 2 0xffffffff
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 ptr CX_DATA
func _glUniformMatrix3fvARB_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glUniformMatrix3fvARB_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glUniformMatrix4fvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 4
  arg 2 pick 0 1 2 0xffffffff
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 ptr CX_DATA
func _glUniformMatrix4fvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 4
  arg 2 pick 0 1 2 0xffffffff
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 ptr CX_DATA
func _glUnmapBuffer_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8893 0x8892 0x8894 0x88eb 0x88ec 0x8891
func _glUnmapBuffer_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8893 0x8892 0x8894 0x88eb 0x88ec 0x8891
func _glUseProgramObjectARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glUseProgramObjectARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glUseProgramObjectARB_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glUseProgramObjectARB_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glValidateProgramARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glValidateProgramARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex2_ListExec
  arg 0 ptr EX_CTXAa
func _glVertex2_ListExec
  arg 0 ptr EX_CTXBa
func _glVertex2d_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex2d_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex2dv_Exec
  arg 0 ptr EX_CTXAa
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex2dv_Exec
  arg 0 ptr EX_CTXBa
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex2f_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex2f_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex2fv_Exec
  arg 0 ptr EX_CTXAa
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex2fv_Exec
  arg 0 ptr EX_CTXBa
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex2i_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex2i_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex2iv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glVertex2iv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glVertex2s_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex2s_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex2sv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glVertex2sv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glVertex3_ListExec
  arg 0 ptr EX_CTXAa
func _glVertex3_ListExec
  arg 0 ptr EX_CTXBa
func _glVertex3d_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex3d_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex3dv_Exec
  arg 0 ptr EX_CTXAa
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex3dv_Exec
  arg 0 ptr EX_CTXBa
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex3f_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex3f_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex3fv_Exec
  arg 0 ptr EX_CTXAa
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex3fv_Exec
  arg 0 ptr EX_CTXBa
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex3i_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex3i_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex3iv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glVertex3iv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glVertex3s_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex3s_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex3sv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glVertex3sv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glVertex4_ListExec
  arg 0 ptr EX_CTXAa
func _glVertex4_ListExec
  arg 0 ptr EX_CTXBa
func _glVertex4d_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex4d_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex4dv_Exec
  arg 0 ptr EX_CTXAa
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex4dv_Exec
  arg 0 ptr EX_CTXBa
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex4f_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex4f_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex4fv_Exec
  arg 0 ptr EX_CTXAa
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex4fv_Exec
  arg 0 ptr EX_CTXBa
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex4i_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex4i_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex4iv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glVertex4iv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glVertex4s_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex4s_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glVertex4sv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glVertex4sv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glVertexArrayParameteriEXT_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x851f 0x897c
  arg 2 ptr CX_DATA
func _glVertexArrayParameteriEXT_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x851f 0x897c
  arg 2 ptr CX_DATA
func _glVertexArrayRangeEXT_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_DATA
func _glVertexArrayRangeEXT_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_DATA
func _glVertexAttrib1dARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x10 0xf
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib1dvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib1dvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib1fARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib1fARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib1fvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib1fvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib2dARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x10 0xf
func _glVertexAttrib2dvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib2dvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib2fvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib2fvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib3dARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x10 0xf
func _glVertexAttrib3dvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib3dvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib3fvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib3fvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib4NubvARB_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glVertexAttrib4NubvARB_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glVertexAttrib4NusvARB_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glVertexAttrib4NusvARB_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glVertexAttrib4dARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x10 0xf
func _glVertexAttrib4dvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib4dvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib4dvARB_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glVertexAttrib4dvARB_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glVertexAttrib4fvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib4fvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib4ubvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x10 0xf
  arg 2 ptr CX_DATA
func _glVertexAttrib4ubvARB_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glVertexAttrib4ubvARB_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glVertexAttrib4usvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x10 0xf
  arg 2 ptr CX_DATA
func _glVertexAttrib4usvARB_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glVertexAttrib4usvARB_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glVertexAttribPointerARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x10 0xf 0xe
  arg 2 pick 0 1 2 0xffffffff 3 4
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 ptr CX_DATA
func _glVertexAttribPointerARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x10 0xf 0xe
  arg 2 pick 0 1 2 0xffffffff 3 4
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 ptr CX_DATA
func _glVertexBlendARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff
func _glVertexBlendARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff
func _glVertexPointer_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff 3
  arg 2 pick 0 0x1404 0x1402 0x1405 0x1406 0x140a
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 ptr CX_DATA
func _glVertexPointer_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff 3
  arg 2 pick 0 0x1404 0x1402 0x1405 0x1406 0x140a
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 ptr CX_DATA
func _glViewport_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 0xffffffff 2
  arg 4 pick 0 0xffffffff 2
func _glViewport_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 0xffffffff 2
  arg 4 pick 0 0xffffffff 2
func _glViewport_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glViewport_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glWeightPointerARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 2
  arg 4 ptr CX_DATA
func _glWeightPointerARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 2
  arg 4 ptr CX_DATA
func _glWeightbvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff 4 3 5
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glWeightbvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff 4 3 5
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glWeightivARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff 4 3 5
  arg 2 ptr CX_DATA
func _glWeightivARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff 4 3 5
  arg 2 ptr CX_DATA
func _glWindowPos2_ListExec
  arg 0 ptr EX_CTXAa
func _glWindowPos2_ListExec
  arg 0 ptr EX_CTXBa
func _glWindowPos3_ListExec
  arg 0 ptr EX_CTXAa
func _glWindowPos3_ListExec
  arg 0 ptr EX_CTXBa
func _gleDrawArraysOrElementsOutOfLine_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _gleDrawArraysOrElementsOutOfLine_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _gleDrawArraysOrElements_CVA_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 9 8 0xa
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 0xffffffff
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 ptr CX_DATA
func _gleDrawArraysOrElements_CVA_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 9 8 0xa
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 0xffffffff
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 ptr CX_DATA
func _gleDrawArraysOrElements_Exec
  arg 0 ptr R1x0_EX_CTXAa
  arg 1 ptr CX_DATA
  arg 2 ptr CX_DATA
  arg 3 ptr CX_DATA
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 ptr CX_DATA
func _gleDrawArraysOrElements_Exec
  arg 0 ptr R1x1_EX_CTXBa
  arg 1 ptr CX_DATA
  arg 2 ptr CX_DATA
  arg 3 ptr CX_DATA
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 ptr CX_DATA
func _gleDrawArraysOrElements_Exec
  arg 0 ptr R1x2_EX_CTXAa
  arg 1 ptr CX_DATA
  arg 2 ptr CX_DATA
  arg 3 ptr CX_DATA
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 ptr CX_DATA
func _gleDrawArraysOrElements_IMM_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 9 8 0xa
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 0xffffffff
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 ptr CX_DATA
func _gleDrawArraysOrElements_IMM_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 9 8 0xa
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 0xffffffff
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 ptr CX_DATA
func _gleDrawArraysOrElements_VAR_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 9 8 0xa
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 0xffffffff
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 ptr CX_DATA
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
func _gleDrawArraysOrElements_VAR_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 9 8 0xa
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 0xffffffff
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 ptr CX_DATA
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
func _gleDrawArraysOrElements_VBO_Exec
  arg 0 ptr R2x3_EX_CTXAa
  arg 1 ptr CX_DATA
  arg 2 ptr CX_DATA
  arg 3 ptr CX_DATA
  arg 4 ptr CX_DATA
  arg 5 ptr CX_DATA
func _gleDrawArraysOrElements_VBO_Exec
  arg 0 ptr R2x4_EX_CTXBa
  arg 1 ptr CX_DATA
  arg 2 ptr CX_DATA
  arg 3 ptr CX_DATA
  arg 4 ptr CX_DATA
  arg 5 ptr CX_DATA
func _gleDrawArraysOrElements_VBO_Exec
  arg 0 ptr R2x5_EX_CTXAa
  arg 1 ptr CX_DATA
  arg 2 ptr CX_DATA
  arg 3 ptr CX_DATA
  arg 4 ptr CX_DATA
  arg 5 ptr CX_DATA
func _gleEndDrawArraysOrElementsOutOfLine_ListExec
  arg 0 ptr EX_CTXAa
func _gleEndDrawArraysOrElementsOutOfLine_ListExec
  arg 0 ptr EX_CTXBa
func _gleEvalDrawArraysOrElements_Entires_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 0xffffffff
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 ptr CX_DATA
func _gleEvalDrawArraysOrElements_Entires_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 0xffffffff
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 ptr CX_DATA
func _gleSetupAndDrawArraysOrElementsOutOfLine_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _gleSetupAndDrawArraysOrElementsOutOfLine_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA

type RF0__glVertexAttrib1dA 0x5600
  fnq 0x4884 4 0 1
  fnq 0x28 5 0 1
  fnq 0x4de0 6 0 1
  fnq 0x4a08 7 0 1
  fnq 0x49e0 8 0 1
  fnq 0x49e4 9 0 1
  fnq 0x49e8 10 0 1
  fnq 0x49ec 11 0 1
  fnq 0x49f0 8 0 1
  fnq 0x49f4 9 0 1
  fnq 0x49f8 10 0 1
  fnq 0x49fc 11 0 1
  fnq 0x4a00 8 0 1
  fnq 0x4a04 9 0 1
  fnq 0x4788 10 0 1
  fnq 0x4710 11 0 1
  fnq 0x470c 8 0 1
  fnq 0x47ac 9 0 1
  fnq 0x46ac 10 0 1
  fnq 0x481c 11 0 1
  fnq 0x46a8 8 0 1
  fnq 0x46a4 9 0 1
  fnq 0x4810 10 0 1
  fnq 0x4894 11 0 1
  fnq 0x4700 8 0 1
  fnq 0x4718 9 0 1
  fnq 0x469c 10 0 1
  fnq 0x4704 11 0 1
  fnq 0x46f0 8 0 1
  fnq 0x47b4 9 0 1
  fnq 0x46f4 10 0 1
  fnq 0x47dc 11 0 1
  fnq 0x479c 8 0 1
  fnq 0x47bc 9 0 1
  fnq 0x46a0 10 0 1
  fnq 0x46fc 11 0 1
  fnq 0x46f8 8 0 1
  pick 0x4858 0x1000 0x2000
  pick 0x485c 0x1000 0x2000
  rand 0x20
  rand 0x24
  rand 0xd8
  u8 0x4df8 1 1
  u16 0x4a10 0x8000 0xffff
  ptr 0x4674 VXTAB
  pick 0x7574 0 0x501
  objfill 0x5000 0x400
  ptr 0x5148 EX_SHP
  ptr 0x468c EX_RINF
  ptr 0x5430 EX_O5430
  ptr 0x5420 EX_OBJ4E0
  ptr 0x4a60 EX_OBJ360
  ptr 0x4684 EX_OBJ660
  ptr 0x4dd0 EX_OBJ240
  ptr 0x2e58 EX_OBJ240
  ptr 0x4dd4 EX_OBJ240
  ptr 0x744c EX_OBJF0
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0
set 0x4858 0x1000
  set 0x485c 0x1000
  fnq 0x4a0c 6 0 1
func _glVertexAttrib1dARB_Exec
  arg 0 ptr RF0__glVertexAttrib1dA
  arg 1 pick 0 0x10 0xf
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701

type RF0__glVertexAttrib2dA 0x5600
  fnq 0x4884 4 0 1
  fnq 0x28 5 0 1
  fnq 0x4de0 6 0 1
  fnq 0x4a08 7 0 1
  fnq 0x49e0 8 0 1
  fnq 0x49e4 9 0 1
  fnq 0x49e8 10 0 1
  fnq 0x49ec 11 0 1
  fnq 0x49f0 8 0 1
  fnq 0x49f4 9 0 1
  fnq 0x49f8 10 0 1
  fnq 0x49fc 11 0 1
  fnq 0x4a00 8 0 1
  fnq 0x4a04 9 0 1
  fnq 0x4788 10 0 1
  fnq 0x4710 11 0 1
  fnq 0x470c 8 0 1
  fnq 0x47ac 9 0 1
  fnq 0x46ac 10 0 1
  fnq 0x481c 11 0 1
  fnq 0x46a8 8 0 1
  fnq 0x46a4 9 0 1
  fnq 0x4810 10 0 1
  fnq 0x4894 11 0 1
  fnq 0x4700 8 0 1
  fnq 0x4718 9 0 1
  fnq 0x469c 10 0 1
  fnq 0x4704 11 0 1
  fnq 0x46f0 8 0 1
  fnq 0x47b4 9 0 1
  fnq 0x46f4 10 0 1
  fnq 0x47dc 11 0 1
  fnq 0x479c 8 0 1
  fnq 0x47bc 9 0 1
  fnq 0x46a0 10 0 1
  fnq 0x46fc 11 0 1
  fnq 0x46f8 8 0 1
  pick 0x4858 0x1000 0x2000
  pick 0x485c 0x1000 0x2000
  rand 0x20
  rand 0x24
  rand 0xd8
  u8 0x4df8 1 1
  u16 0x4a10 0x8000 0xffff
  ptr 0x4674 VXTAB
  pick 0x7574 0 0x501
  objfill 0x5000 0x400
  ptr 0x5148 EX_SHP
  ptr 0x468c EX_RINF
  ptr 0x5430 EX_O5430
  ptr 0x5420 EX_OBJ4E0
  ptr 0x4a60 EX_OBJ360
  ptr 0x4684 EX_OBJ660
  ptr 0x4dd0 EX_OBJ240
  ptr 0x2e58 EX_OBJ240
  ptr 0x4dd4 EX_OBJ240
  ptr 0x744c EX_OBJF0
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0
set 0x4858 0x1000
  set 0x485c 0x1000
  fnq 0x4a0c 6 0 1
func _glVertexAttrib2dARB_Exec
  arg 0 ptr RF0__glVertexAttrib2dA
  arg 1 pick 0 0x10 0xf

type RF0__glVertexAttrib3dA 0x5600
  fnq 0x4884 4 0 1
  fnq 0x28 5 0 1
  fnq 0x4de0 6 0 1
  fnq 0x4a08 7 0 1
  fnq 0x49e0 8 0 1
  fnq 0x49e4 9 0 1
  fnq 0x49e8 10 0 1
  fnq 0x49ec 11 0 1
  fnq 0x49f0 8 0 1
  fnq 0x49f4 9 0 1
  fnq 0x49f8 10 0 1
  fnq 0x49fc 11 0 1
  fnq 0x4a00 8 0 1
  fnq 0x4a04 9 0 1
  fnq 0x4788 10 0 1
  fnq 0x4710 11 0 1
  fnq 0x470c 8 0 1
  fnq 0x47ac 9 0 1
  fnq 0x46ac 10 0 1
  fnq 0x481c 11 0 1
  fnq 0x46a8 8 0 1
  fnq 0x46a4 9 0 1
  fnq 0x4810 10 0 1
  fnq 0x4894 11 0 1
  fnq 0x4700 8 0 1
  fnq 0x4718 9 0 1
  fnq 0x469c 10 0 1
  fnq 0x4704 11 0 1
  fnq 0x46f0 8 0 1
  fnq 0x47b4 9 0 1
  fnq 0x46f4 10 0 1
  fnq 0x47dc 11 0 1
  fnq 0x479c 8 0 1
  fnq 0x47bc 9 0 1
  fnq 0x46a0 10 0 1
  fnq 0x46fc 11 0 1
  fnq 0x46f8 8 0 1
  pick 0x4858 0x1000 0x2000
  pick 0x485c 0x1000 0x2000
  rand 0x20
  rand 0x24
  rand 0xd8
  u8 0x4df8 1 1
  u16 0x4a10 0x8000 0xffff
  ptr 0x4674 VXTAB
  pick 0x7574 0 0x501
  objfill 0x5000 0x400
  ptr 0x5148 EX_SHP
  ptr 0x468c EX_RINF
  ptr 0x5430 EX_O5430
  ptr 0x5420 EX_OBJ4E0
  ptr 0x4a60 EX_OBJ360
  ptr 0x4684 EX_OBJ660
  ptr 0x4dd0 EX_OBJ240
  ptr 0x2e58 EX_OBJ240
  ptr 0x4dd4 EX_OBJ240
  ptr 0x744c EX_OBJF0
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0
set 0x4858 0x1000
  set 0x485c 0x1000
  fnq 0x4a0c 6 0 1
func _glVertexAttrib3dARB_Exec
  arg 0 ptr RF0__glVertexAttrib3dA
  arg 1 pick 0 0x10 0xf

type RF0__glVertexAttrib4dA 0x5600
  fnq 0x4884 4 0 1
  fnq 0x28 5 0 1
  fnq 0x4de0 6 0 1
  fnq 0x4a08 7 0 1
  fnq 0x49e0 8 0 1
  fnq 0x49e4 9 0 1
  fnq 0x49e8 10 0 1
  fnq 0x49ec 11 0 1
  fnq 0x49f0 8 0 1
  fnq 0x49f4 9 0 1
  fnq 0x49f8 10 0 1
  fnq 0x49fc 11 0 1
  fnq 0x4a00 8 0 1
  fnq 0x4a04 9 0 1
  fnq 0x4788 10 0 1
  fnq 0x4710 11 0 1
  fnq 0x470c 8 0 1
  fnq 0x47ac 9 0 1
  fnq 0x46ac 10 0 1
  fnq 0x481c 11 0 1
  fnq 0x46a8 8 0 1
  fnq 0x46a4 9 0 1
  fnq 0x4810 10 0 1
  fnq 0x4894 11 0 1
  fnq 0x4700 8 0 1
  fnq 0x4718 9 0 1
  fnq 0x469c 10 0 1
  fnq 0x4704 11 0 1
  fnq 0x46f0 8 0 1
  fnq 0x47b4 9 0 1
  fnq 0x46f4 10 0 1
  fnq 0x47dc 11 0 1
  fnq 0x479c 8 0 1
  fnq 0x47bc 9 0 1
  fnq 0x46a0 10 0 1
  fnq 0x46fc 11 0 1
  fnq 0x46f8 8 0 1
  pick 0x4858 0x1000 0x2000
  pick 0x485c 0x1000 0x2000
  rand 0x20
  rand 0x24
  rand 0xd8
  u8 0x4df8 1 1
  u16 0x4a10 0x8000 0xffff
  ptr 0x4674 VXTAB
  pick 0x7574 0 0x501
  objfill 0x5000 0x400
  ptr 0x5148 EX_SHP
  ptr 0x468c EX_RINF
  ptr 0x5430 EX_O5430
  ptr 0x5420 EX_OBJ4E0
  ptr 0x4a60 EX_OBJ360
  ptr 0x4684 EX_OBJ660
  ptr 0x4dd0 EX_OBJ240
  ptr 0x2e58 EX_OBJ240
  ptr 0x4dd4 EX_OBJ240
  ptr 0x744c EX_OBJF0
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0
set 0x4858 0x1000
  set 0x485c 0x1000
  fnq 0x4a0c 6 0 1
func _glVertexAttrib4dARB_Exec
  arg 0 ptr RF0__glVertexAttrib4dA
  arg 1 pick 0 0x10 0xf

type RF0__glVertexAttrib4ub 0x5600
  fnq 0x4884 4 0 1
  fnq 0x28 5 0 1
  fnq 0x4de0 6 0 1
  fnq 0x4a08 7 0 1
  fnq 0x49e0 8 0 1
  fnq 0x49e4 9 0 1
  fnq 0x49e8 10 0 1
  fnq 0x49ec 11 0 1
  fnq 0x49f0 8 0 1
  fnq 0x49f4 9 0 1
  fnq 0x49f8 10 0 1
  fnq 0x49fc 11 0 1
  fnq 0x4a00 8 0 1
  fnq 0x4a04 9 0 1
  fnq 0x4788 10 0 1
  fnq 0x4710 11 0 1
  fnq 0x470c 8 0 1
  fnq 0x47ac 9 0 1
  fnq 0x46ac 10 0 1
  fnq 0x481c 11 0 1
  fnq 0x46a8 8 0 1
  fnq 0x46a4 9 0 1
  fnq 0x4810 10 0 1
  fnq 0x4894 11 0 1
  fnq 0x4700 8 0 1
  fnq 0x4718 9 0 1
  fnq 0x469c 10 0 1
  fnq 0x4704 11 0 1
  fnq 0x46f0 8 0 1
  fnq 0x47b4 9 0 1
  fnq 0x46f4 10 0 1
  fnq 0x47dc 11 0 1
  fnq 0x479c 8 0 1
  fnq 0x47bc 9 0 1
  fnq 0x46a0 10 0 1
  fnq 0x46fc 11 0 1
  fnq 0x46f8 8 0 1
  pick 0x4858 0x1000 0x2000
  pick 0x485c 0x1000 0x2000
  rand 0x20
  rand 0x24
  rand 0xd8
  u8 0x4df8 1 1
  u16 0x4a10 0x8000 0xffff
  ptr 0x4674 VXTAB
  pick 0x7574 0 0x501
  objfill 0x5000 0x400
  ptr 0x5148 EX_SHP
  ptr 0x468c EX_RINF
  ptr 0x5430 EX_O5430
  ptr 0x5420 EX_OBJ4E0
  ptr 0x4a60 EX_OBJ360
  ptr 0x4684 EX_OBJ660
  ptr 0x4dd0 EX_OBJ240
  ptr 0x2e58 EX_OBJ240
  ptr 0x4dd4 EX_OBJ240
  ptr 0x744c EX_OBJF0
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0
set 0x4858 0x1000
  set 0x485c 0x1000
  fnq 0x4a0c 6 0 1
func _glVertexAttrib4ubvARB_Exec
  arg 0 ptr RF0__glVertexAttrib4ub
  arg 1 pick 0 0x10 0xf
  arg 2 ptr CX_DATA

type RF0__glVertexAttrib4us 0x5600
  fnq 0x4884 4 0 1
  fnq 0x28 5 0 1
  fnq 0x4de0 6 0 1
  fnq 0x4a08 7 0 1
  fnq 0x49e0 8 0 1
  fnq 0x49e4 9 0 1
  fnq 0x49e8 10 0 1
  fnq 0x49ec 11 0 1
  fnq 0x49f0 8 0 1
  fnq 0x49f4 9 0 1
  fnq 0x49f8 10 0 1
  fnq 0x49fc 11 0 1
  fnq 0x4a00 8 0 1
  fnq 0x4a04 9 0 1
  fnq 0x4788 10 0 1
  fnq 0x4710 11 0 1
  fnq 0x470c 8 0 1
  fnq 0x47ac 9 0 1
  fnq 0x46ac 10 0 1
  fnq 0x481c 11 0 1
  fnq 0x46a8 8 0 1
  fnq 0x46a4 9 0 1
  fnq 0x4810 10 0 1
  fnq 0x4894 11 0 1
  fnq 0x4700 8 0 1
  fnq 0x4718 9 0 1
  fnq 0x469c 10 0 1
  fnq 0x4704 11 0 1
  fnq 0x46f0 8 0 1
  fnq 0x47b4 9 0 1
  fnq 0x46f4 10 0 1
  fnq 0x47dc 11 0 1
  fnq 0x479c 8 0 1
  fnq 0x47bc 9 0 1
  fnq 0x46a0 10 0 1
  fnq 0x46fc 11 0 1
  fnq 0x46f8 8 0 1
  pick 0x4858 0x1000 0x2000
  pick 0x485c 0x1000 0x2000
  rand 0x20
  rand 0x24
  rand 0xd8
  u8 0x4df8 1 1
  u16 0x4a10 0x8000 0xffff
  ptr 0x4674 VXTAB
  pick 0x7574 0 0x501
  objfill 0x5000 0x400
  ptr 0x5148 EX_SHP
  ptr 0x468c EX_RINF
  ptr 0x5430 EX_O5430
  ptr 0x5420 EX_OBJ4E0
  ptr 0x4a60 EX_OBJ360
  ptr 0x4684 EX_OBJ660
  ptr 0x4dd0 EX_OBJ240
  ptr 0x2e58 EX_OBJ240
  ptr 0x4dd4 EX_OBJ240
  ptr 0x744c EX_OBJF0
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0
set 0x4858 0x1000
  set 0x485c 0x1000
  fnq 0x4a0c 6 0 1
func _glVertexAttrib4usvARB_Exec
  arg 0 ptr RF0__glVertexAttrib4us
  arg 1 pick 0 0x10 0xf
  arg 2 ptr CX_DATA
