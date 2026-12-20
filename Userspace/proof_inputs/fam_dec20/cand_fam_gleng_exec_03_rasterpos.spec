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

type R2x0_EX_CTXAa 0x5600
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
  u8 0x4691 0 1
type R2x1_EX_CTXBa 0x5600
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
  u8 0x4691 0 1
type R2x2_EX_CTXAa 0x5600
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
  u8 0x4691 0 1
type R3x4_R3x3_EX_CTXAa 0x5600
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
  pick 0x4e28 0x0 0x1 0xffffffff
  pick 0x4fd4 0x0 0x1 0xffffffff
type R3x6_R3x5_EX_CTXBa 0x5600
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
  pick 0x4e28 0x0 0x1 0xffffffff
  pick 0x4fd4 0x0 0x1 0xffffffff
type R4x7_EX_CTXAa 0x5600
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
  pick 0x7448 0x0 0x1 0xffffffff
type R4x8_EX_CTXBa 0x5600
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
  pick 0x7448 0x0 0x1 0xffffffff
type R4x9_EX_CTXAa 0x5600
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
  pick 0x7448 0x0 0x1 0xffffffff
type R5x10_EX_CTXAa 0x5600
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
  pick 0x4a6c 0x0 0x1 0xffffffff
type R5x11_EX_CTXBa 0x5600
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
  pick 0x4a6c 0x0 0x1 0xffffffff
type R6x12_EX_CTXAa 0x5600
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
  pick 0x4a6c 0x0 0x1 0xffffffff
type R6x13_EX_CTXBa 0x5600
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
  pick 0x4a6c 0x0 0x1 0xffffffff
type R7x14_EX_CTXAa 0x5600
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
  pick 0x4a6c 0x0 0x1 0xffffffff
type R7x15_EX_CTXBa 0x5600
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
  pick 0x4a6c 0x0 0x1 0xffffffff
type R8x16_EX_CTXAa 0x5600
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
  pick 0x4a6c 0x0 0x1 0xffffffff
type R8x17_EX_CTXBa 0x5600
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
  pick 0x4a6c 0x0 0x1 0xffffffff
func _glPushName_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glPushName_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glRasterPos2d_Exec
  arg 0 ptr EX_CTXBa
func _glRasterPos2dv_Exec
  arg 0 ptr EX_CTXAa
func _glRasterPos2dv_Exec
  arg 0 ptr EX_CTXBa
func _glRasterPos2f_Exec
  arg 0 ptr EX_CTXBa
func _glRasterPos2fv_Exec
  arg 0 ptr EX_CTXAa
func _glRasterPos2fv_Exec
  arg 0 ptr EX_CTXBa
func _glRasterPos2i_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glRasterPos2i_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glRasterPos2iv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glRasterPos2iv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glRasterPos2s_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glRasterPos2s_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glRasterPos2sv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glRasterPos2sv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glRasterPos3d_Exec
  arg 0 ptr EX_CTXBa
func _glRasterPos3dv_Exec
  arg 0 ptr EX_CTXAa
func _glRasterPos3dv_Exec
  arg 0 ptr EX_CTXBa
func _glRasterPos3f_Exec
  arg 0 ptr EX_CTXBa
func _glRasterPos3fv_Exec
  arg 0 ptr EX_CTXAa
func _glRasterPos3fv_Exec
  arg 0 ptr EX_CTXBa
func _glRasterPos3i_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glRasterPos3i_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glRasterPos3iv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glRasterPos3iv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glRasterPos3s_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glRasterPos3s_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glRasterPos3sv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glRasterPos3sv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glRasterPos4d_Exec
  arg 0 ptr EX_CTXAa
func _glRasterPos4d_Exec
  arg 0 ptr EX_CTXBa
func _glRasterPos4dv_Exec
  arg 0 ptr EX_CTXAa
func _glRasterPos4dv_Exec
  arg 0 ptr EX_CTXBa
func _glRasterPos4f_Exec
  arg 0 ptr EX_CTXAa
func _glRasterPos4f_Exec
  arg 0 ptr EX_CTXBa
func _glRasterPos4fv_Exec
  arg 0 ptr EX_CTXAa
func _glRasterPos4fv_Exec
  arg 0 ptr EX_CTXBa
func _glRasterPos4i_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glRasterPos4i_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glRasterPos4iv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glRasterPos4iv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glRasterPos4s_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glRasterPos4s_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glRasterPos4sv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glRasterPos4sv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glReadBuffer_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x402 0x405 0x404 0x407 0x403 0x406 0x401
func _glReadBuffer_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x402 0x405 0x404 0x407 0x403 0x406 0x401
func _glReadBuffer_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x408 0x400 0x409 0x8cdf 0x40a 0x8cde 0x8ce0
func _glReadPixels_Exec
  arg 0 ptr R2x0_EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 0x1901 0x1900 0x1902 0x8000 0x80e1 0x18ff 0x1907
  arg 6 pick 0 0x140b 0x8032 0x1400 0x140c 0x1a00 0x8033 0x8037
  arg 7 ptr CX_DATA
func _glReadPixels_Exec
  arg 0 ptr R2x1_EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 0x1901 0x1900 0x1902 0x8000 0x80e1 0x18ff 0x1907
  arg 6 pick 0 0x140b 0x8032 0x1400 0x140c 0x1a00 0x8033 0x8037
  arg 7 ptr CX_DATA
func _glReadPixels_Exec
  arg 0 ptr R2x2_EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 0x1908 0x8001 0x80e0 0x85b9 0x80df 0xa 2
  arg 6 pick 0 0x8362 0x8364 0x8369 0x85ba 0x13ff 0x1401 0x8036
  arg 7 ptr CX_DATA
func _glRectd_Exec
  arg 0 ptr EX_CTXAa
func _glRectd_Exec
  arg 0 ptr EX_CTXBa
func _glRectdv_Exec
  arg 0 ptr EX_CTXAa
func _glRectdv_Exec
  arg 0 ptr EX_CTXBa
func _glRectf_Exec
  arg 0 ptr EX_CTXAa
func _glRectf_Exec
  arg 0 ptr EX_CTXBa
func _glRectfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
  arg 2 ptr CX_DATA
func _glRectfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
  arg 2 ptr CX_DATA
func _glRecti_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glRecti_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glRectiv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
  arg 2 ptr CX_DATA
func _glRectiv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
  arg 2 ptr CX_DATA
func _glRects_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glRects_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glRectsv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
  arg 2 ptr CX_DATA
func _glRectsv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
  arg 2 ptr CX_DATA
func _glRenderMode_Exec
  arg 0 ptr R3x4_R3x3_EX_CTXAa
  arg 1 pick 0 0x1c01 0x1c00 0x1c02 0x1bff 0x1c03
func _glRenderMode_Exec
  arg 0 ptr R3x6_R3x5_EX_CTXBa
  arg 1 pick 0 0x1c01 0x1c00 0x1c02 0x1bff 0x1c03
func _glRenderbufferStorageEXT_Exec
  arg 0 ptr R4x7_EX_CTXAa
  arg 1 pick 0 0x8d41
  arg 2 pick 0 2 0x1900 0x1903 0x1906 0x1909 0x2a10 0x804e
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glRenderbufferStorageEXT_Exec
  arg 0 ptr R4x8_EX_CTXBa
  arg 1 pick 0 0x8d41
  arg 2 pick 0 2 0x1900 0x1903 0x1906 0x1909 0x2a10 0x804e
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glRenderbufferStorageEXT_Exec
  arg 0 ptr R4x9_EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x805c 0x81a5 0x8813 0x8816 0x881a 0x881c 0x8d46
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glResetHistogram_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8024
func _glResetHistogram_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8024
func _glResetHistogram_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glResetHistogram_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glResetMinmax_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x802e
func _glResetMinmax_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x802e
func _glResetMinmax_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glResetMinmax_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glRotateXYZ_Exec
  arg 0 ptr EX_CTXAa
func _glRotateXYZ_Exec
  arg 0 ptr EX_CTXBa
func _glRotateXYZ_ListExec
  arg 0 ptr EX_CTXAa
func _glRotateXYZ_ListExec
  arg 0 ptr EX_CTXBa
func _glRotateX_Exec
  arg 0 ptr EX_CTXAa
func _glRotateX_Exec
  arg 0 ptr EX_CTXBa
func _glRotateX_ListExec
  arg 0 ptr EX_CTXAa
func _glRotateX_ListExec
  arg 0 ptr EX_CTXBa
func _glRotateY_Exec
  arg 0 ptr EX_CTXAa
func _glRotateY_Exec
  arg 0 ptr EX_CTXBa
func _glRotateY_ListExec
  arg 0 ptr EX_CTXAa
func _glRotateY_ListExec
  arg 0 ptr EX_CTXBa
func _glRotateZ_Exec
  arg 0 ptr EX_CTXAa
func _glRotateZ_Exec
  arg 0 ptr EX_CTXBa
func _glRotateZ_ListExec
  arg 0 ptr EX_CTXAa
func _glRotateZ_ListExec
  arg 0 ptr EX_CTXBa
func _glRotated_Exec
  arg 0 ptr EX_CTXAa
func _glRotated_Exec
  arg 0 ptr EX_CTXBa
func _glRotatef_Exec
  arg 0 ptr EX_CTXAa
func _glRotatef_Exec
  arg 0 ptr EX_CTXBa
func _glScale_Exec
  arg 0 ptr EX_CTXAa
func _glScale_Exec
  arg 0 ptr EX_CTXBa
func _glScale_ListExec
  arg 0 ptr EX_CTXAa
func _glScale_ListExec
  arg 0 ptr EX_CTXBa
func _glScissor_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 0xffffffff 2
  arg 4 pick 0 0xffffffff 2
func _glScissor_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 0xffffffff 2
  arg 4 pick 0 0xffffffff 2
func _glSecondaryColorPointer_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff 3
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 2
  arg 4 ptr CX_DATA
func _glSecondaryColorPointer_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff 3
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 2
  arg 4 ptr CX_DATA
func _glSelectBuffer_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glSelectBuffer_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glSeparableFilter2D_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8012
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 0xb 0xa 0xc
  arg 4 pick 0 0xb 0xa 0xc
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
func _glSeparableFilter2D_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8012
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 0xb 0xa 0xc
  arg 4 pick 0 0xb 0xa 0xc
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
func _glSeparableFilter2D_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glSeparableFilter2D_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glSetFenceAPPLE_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glSetFenceAPPLE_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glSetFenceAPPLE_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glSetFenceAPPLE_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glSetRasterPos_ListExec
  arg 0 ptr EX_CTXAa
func _glSetRasterPos_ListExec
  arg 0 ptr EX_CTXBa
func _glShadeModel_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x1d00 0x1cff 0x1d01
func _glShadeModel_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x1d00 0x1cff 0x1d01
func _glStencilFuncSeparateATI_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x200 0x1ff 0x201
  arg 2 pick 0 0x200 0x1ff 0x201
  arg 3 pick 0 0xffffffff
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glStencilFuncSeparateATI_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x200 0x1ff 0x201
  arg 2 pick 0 0x200 0x1ff 0x201
  arg 3 pick 0 0xffffffff
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glStencilFuncSeparate_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x408 0x407 0x409 0x405 0x404 0x406
  arg 2 pick 0 0x200 0x1ff 0x201 7 6 8
  arg 3 pick 0 0xffffffff
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glStencilFuncSeparate_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x408 0x407 0x409 0x405 0x404 0x406
  arg 2 pick 0 0x200 0x1ff 0x201 7 6 8
  arg 3 pick 0 0xffffffff
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glStencilFunc_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x200 0x1ff 0x201
  arg 2 pick 0 0xffffffff
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glStencilFunc_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x200 0x1ff 0x201
  arg 2 pick 0 0xffffffff
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glStencilFunc_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glStencilFunc_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glStencilMaskSeparate_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x405 0x404 0x406 0x408
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glStencilMaskSeparate_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x405 0x404 0x406 0x408
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glStencilOpSeparateATI_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x405 0x404 0x406 0x408 0x407 0x409
  arg 2 pick 0 0x150a 0x1dff 0x1e04 0x8507 0x1dfe 0x1e00 0x1e03
  arg 3 pick 0 0x150a 0x1dff 0x1e04 0x8507 0x1dfe 0x1e00 0x1e03
  arg 4 pick 0 0x150a 0x1dff 0x1e04 0x8507 0x1dfe 0x1e00 0x1e03
func _glStencilOpSeparateATI_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x405 0x404 0x406 0x408 0x407 0x409
  arg 2 pick 0 0x150a 0x1dff 0x1e04 0x8507 0x1dfe 0x1e00 0x1e03
  arg 3 pick 0 0x150a 0x1dff 0x1e04 0x8507 0x1dfe 0x1e00 0x1e03
  arg 4 pick 0 0x150a 0x1dff 0x1e04 0x8507 0x1dfe 0x1e00 0x1e03
func _glStencilOpSeparateATI_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x8506 0x8508
  arg 3 pick 0 0x8506 0x8508
  arg 4 pick 0 0x8506 0x8508
func _glStencilOp_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x150a 0x1dff 0x1e04 0x8507 0x1dfe 0x1e00 0x1e03
  arg 2 pick 0 0x150a 0x1dff 0x1e04 0x8507 0x1dfe 0x1e00 0x1e03
  arg 3 pick 0 0x150a 0x1dff 0x1e04 0x8507 0x1dfe 0x1e00 0x1e03
func _glStencilOp_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x150a 0x1dff 0x1e04 0x8507 0x1dfe 0x1e00 0x1e03
  arg 2 pick 0 0x150a 0x1dff 0x1e04 0x8507 0x1dfe 0x1e00 0x1e03
  arg 3 pick 0 0x150a 0x1dff 0x1e04 0x8507 0x1dfe 0x1e00 0x1e03
func _glStencilOp_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8506 0x8508
  arg 2 pick 0 0x8506 0x8508
  arg 3 pick 0 0x8506 0x8508
func _glStencilOp_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glStencilOp_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glSwap_Exec
  arg 0 ptr EX_CTXAa
func _glSwap_Exec
  arg 0 ptr EX_CTXBa
func _glTestFenceAPPLE_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glTestFenceAPPLE_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glTestObjectAPPLE_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8a0b 0x8d41 0x8074 0x8a0a 0x8d40 0x1702 0x8075
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glTestObjectAPPLE_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8a0b 0x8d41 0x8074 0x8a0a 0x8d40 0x1702 0x8075
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glTestObjectAPPLE_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x85b3
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glTexCoord1d_Exec
  arg 0 ptr EX_CTXAa
func _glTexCoord1d_Exec
  arg 0 ptr EX_CTXBa
func _glTexCoord2d_Exec
  arg 0 ptr EX_CTXAa
func _glTexCoord2d_Exec
  arg 0 ptr EX_CTXBa
func _glTexCoord3d_Exec
  arg 0 ptr EX_CTXAa
func _glTexCoord3d_Exec
  arg 0 ptr EX_CTXBa
func _glTexCoord4d_Exec
  arg 0 ptr EX_CTXAa
func _glTexCoord4d_Exec
  arg 0 ptr EX_CTXBa
func _glTexCoordPointer_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff 3
  arg 2 pick 0 0x1404 0x1402 0x1405 0x1406 0x140a
  arg 3 pick 0 2
  arg 4 ptr CX_DATA
func _glTexCoordPointer_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff 3
  arg 2 pick 0 0x1404 0x1402 0x1405 0x1406 0x140a
  arg 3 pick 0 2
  arg 4 ptr CX_DATA
func _glTexEnvf_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x2300 0x8500 0x86de 0x8861
  arg 2 pick 0 0x8573 0x8582 0x858a 0x8592 0x8599 0x8571 0x8572
func _glTexEnvf_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x2300 0x8500 0x86de 0x8861
  arg 2 pick 0 0x8573 0x8582 0x858a 0x8592 0x8599 0x8571 0x8572
func _glTexEnvf_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x8581 0x8588 0x8589 0x8591 0x8598 0xd1c 0x2200
func _glTexEnvfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x2300 0x8500 0x86de 0x8861
  arg 2 pick 0 0x8573 0x8582 0x858a 0x8592 0x8599 0x8571 0x8572
func _glTexEnvfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x2300 0x8500 0x86de 0x8861
  arg 2 pick 0 0x8573 0x8582 0x858a 0x8592 0x8599 0x8571 0x8572
func _glTexEnvfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x8581 0x8588 0x8589 0x8591 0x8598 0xd1c 0x2200
func _glTexEnvi_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x2300 0x8500 0x86de 0x8861
  arg 2 pick 0 0x8573 0x8582 0x858a 0x8592 0x8599 0x8571 0x8572
  arg 3 ptr CX_DATA
func _glTexEnvi_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x2300 0x8500 0x86de 0x8861
  arg 2 pick 0 0x8573 0x8582 0x858a 0x8592 0x8599 0x8571 0x8572
  arg 3 ptr CX_DATA
func _glTexEnvi_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x8581 0x8588 0x8589 0x8591 0x8598 0xd1c 0x2200
  arg 3 ptr CX_DATA
func _glTexEnviv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x2300 0x8500 0x86de 0x8861
  arg 2 pick 0 0x8573 0x8582 0x858a 0x8592 0x8599 0x8571 0x8572
  arg 3 ptr CX_DATA
func _glTexEnviv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x2300 0x8500 0x86de 0x8861
  arg 2 pick 0 0x8573 0x8582 0x858a 0x8592 0x8599 0x8571 0x8572
  arg 3 ptr CX_DATA
func _glTexEnviv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x8581 0x8588 0x8589 0x8591 0x8598 0xd1c 0x2200
  arg 3 ptr CX_DATA
func _glTexGen_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x2002 0x2001 0x2000 0x2003
  arg 2 pick 0 0x2502 0x2501 0x2500
func _glTexGen_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x2002 0x2001 0x2000 0x2003
  arg 2 pick 0 0x2502 0x2501 0x2500
func _glTexImage1D_Exec
  arg 0 ptr R5x10_EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 ptr CX_DATA
func _glTexImage1D_Exec
  arg 0 ptr R5x11_EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 ptr CX_DATA
func _glTexImage1D_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glTexImage1D_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glTexImage2D_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8515 0x8514 0x8516
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 ptr CX_DATA
func _glTexImage2D_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8515 0x8514 0x8516
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 ptr CX_DATA
func _glTexImage2D_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glTexImage2D_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glTexImage3D_Exec
  arg 0 ptr R6x12_EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 ptr CX_DATA
func _glTexImage3D_Exec
  arg 0 ptr R6x13_EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 ptr CX_DATA
func _glTexImage3D_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glTexImage3D_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glTexParameterF_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glTexParameterF_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glTexParameterI_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
  arg 3 ptr CX_DATA
func _glTexParameterI_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
  arg 3 ptr CX_DATA
func _glTexParameterI_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
  arg 3 ptr CX_DATA
func _glTexParameterf_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glTexParameterf_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glTexParameteri_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glTexParameteri_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glTexSubImage1D_Exec
  arg 0 ptr R7x14_EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 ptr CX_DATA
func _glTexSubImage1D_Exec
  arg 0 ptr R7x15_EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 ptr CX_DATA
func _glTexSubImage1D_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glTexSubImage1D_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glTexSubImage2D_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8515 0x8514 0x8516
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 ptr CX_DATA
func _glTexSubImage2D_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8515 0x8514 0x8516
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 ptr CX_DATA
func _glTexSubImage2D_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glTexSubImage2D_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glTexSubImage3D_Exec
  arg 0 ptr R8x16_EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 ptr CX_DATA
func _glTexSubImage3D_Exec
  arg 0 ptr R8x17_EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 ptr CX_DATA
func _glTexSubImage3D_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glTexSubImage3D_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glTextureRangeAPPLE_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 0xffffffff
  arg 3 ptr CX_DATA
func _glTextureRangeAPPLE_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 0xffffffff
  arg 3 ptr CX_DATA
func _glTranslate_Exec
  arg 0 ptr EX_CTXAa
func _glTranslate_Exec
  arg 0 ptr EX_CTXBa
func _glTranslate_ListExec
  arg 0 ptr EX_CTXAa
func _glTranslate_ListExec
  arg 0 ptr EX_CTXBa
func _glUniform1fARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glUniform1fARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glUniform1fARB_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glUniform1fARB_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glUniform1fvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 0xffffffff
func _glUniform1fvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 0xffffffff
func _glUniform1fvARB_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glUniform1fvARB_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glUniform1iARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glUniform1iARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glUniform1iARB_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glUniform1iARB_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glUniform1ivARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 0xffffffff
  arg 3 ptr CX_DATA
func _glUniform1ivARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 0xffffffff
  arg 3 ptr CX_DATA
func _glUniform2fARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glUniform2fARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glUniform2fARB_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glUniform2fARB_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glUniform2fvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 0xffffffff
func _glUniform2fvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 0xffffffff
func _glUniform2fvARB_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glUniform2fvARB_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glUniform2iARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glUniform2iARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glUniform2iARB_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glUniform2iARB_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glUniform2ivARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 0xffffffff
  arg 3 ptr CX_DATA
func _glUniform2ivARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 0xffffffff
  arg 3 ptr CX_DATA
func _glUniform2ivARB_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glUniform2ivARB_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glUniform3fARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glUniform3fARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glUniform3fARB_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glUniform3fARB_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glUniform3fvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 0xffffffff
func _glUniform3fvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 0xffffffff
func _glUniform3fvARB_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glUniform3fvARB_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glUniform3iARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glUniform3iARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glUniform3iARB_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glUniform3iARB_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glUniform3ivARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 0xffffffff
  arg 3 ptr CX_DATA
func _glUniform3ivARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 0xffffffff
  arg 3 ptr CX_DATA
func _glUniform3ivARB_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glUniform3ivARB_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glUniform4fARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glUniform4fARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glUniform4fARB_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glUniform4fARB_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glUniform4fvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 0xffffffff
func _glUniform4fvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 0xffffffff
type RF_RPOS 0x400
  randfill 0 0x400 0x40
type RF_FBO 0x100
type RF_BIG 0xb40
type RF0__glRasterPos2d_Exe 0x5600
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
  pick 0x310 0 0x80000000
  ptr 0x4854 RF_RPOS 100 +0x200
  u8 0x4691 1 1
  ptr 0x4684 RF_BIG
  ptr 0x4680 RF_BIG
  fnq 0x506c 9 0 1
  fnq 0x53dc 10 0 1
  fnq 0x4fe4 11 0 1
  ptr 0x744c RF_FBO
func _glRasterPos2d_Exec
  arg 0 ptr RF0__glRasterPos2d_Exe
type RF1__glRasterPos2d_Exe 0x5600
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
  pick 0x310 0 0x80000000
  ptr 0x4854 RF_RPOS 100 +0x200
  u8 0x4691 1 1
  ptr 0x4684 RF_BIG
  ptr 0x4680 RF_BIG
  fnq 0x506c 9 0 1
  fnq 0x53dc 10 0 1
  fnq 0x4fe4 11 0 1
  set 0x744c 0
func _glRasterPos2d_Exec
  arg 0 ptr RF1__glRasterPos2d_Exe

type RF0__glRasterPos2f_Exe 0x5600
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
  pick 0x310 0 0x80000000
  ptr 0x4854 RF_RPOS 100 +0x200
  u8 0x4691 1 1
  ptr 0x4684 RF_BIG
  ptr 0x4680 RF_BIG
  fnq 0x506c 9 0 1
  fnq 0x53dc 10 0 1
  fnq 0x4fe4 11 0 1
  ptr 0x744c RF_FBO
func _glRasterPos2f_Exec
  arg 0 ptr RF0__glRasterPos2f_Exe
type RF1__glRasterPos2f_Exe 0x5600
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
  pick 0x310 0 0x80000000
  ptr 0x4854 RF_RPOS 100 +0x200
  u8 0x4691 1 1
  ptr 0x4684 RF_BIG
  ptr 0x4680 RF_BIG
  fnq 0x506c 9 0 1
  fnq 0x53dc 10 0 1
  fnq 0x4fe4 11 0 1
  set 0x744c 0
func _glRasterPos2f_Exec
  arg 0 ptr RF1__glRasterPos2f_Exe

type RF0__glRasterPos3d_Exe 0x5600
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
  pick 0x310 0 0x80000000
  ptr 0x4854 RF_RPOS 100 +0x200
  u8 0x4691 1 1
  ptr 0x4684 RF_BIG
  ptr 0x4680 RF_BIG
  fnq 0x506c 9 0 1
  fnq 0x53dc 10 0 1
  fnq 0x4fe4 11 0 1
  ptr 0x744c RF_FBO
func _glRasterPos3d_Exec
  arg 0 ptr RF0__glRasterPos3d_Exe
type RF1__glRasterPos3d_Exe 0x5600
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
  pick 0x310 0 0x80000000
  ptr 0x4854 RF_RPOS 100 +0x200
  u8 0x4691 1 1
  ptr 0x4684 RF_BIG
  ptr 0x4680 RF_BIG
  fnq 0x506c 9 0 1
  fnq 0x53dc 10 0 1
  fnq 0x4fe4 11 0 1
  set 0x744c 0
func _glRasterPos3d_Exec
  arg 0 ptr RF1__glRasterPos3d_Exe

type RF0__glRasterPos3f_Exe 0x5600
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
  pick 0x310 0 0x80000000
  ptr 0x4854 RF_RPOS 100 +0x200
  u8 0x4691 1 1
  ptr 0x4684 RF_BIG
  ptr 0x4680 RF_BIG
  fnq 0x506c 9 0 1
  fnq 0x53dc 10 0 1
  fnq 0x4fe4 11 0 1
  ptr 0x744c RF_FBO
func _glRasterPos3f_Exec
  arg 0 ptr RF0__glRasterPos3f_Exe
type RF1__glRasterPos3f_Exe 0x5600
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
  pick 0x310 0 0x80000000
  ptr 0x4854 RF_RPOS 100 +0x200
  u8 0x4691 1 1
  ptr 0x4684 RF_BIG
  ptr 0x4680 RF_BIG
  fnq 0x506c 9 0 1
  fnq 0x53dc 10 0 1
  fnq 0x4fe4 11 0 1
  set 0x744c 0
func _glRasterPos3f_Exec
  arg 0 ptr RF1__glRasterPos3f_Exe
