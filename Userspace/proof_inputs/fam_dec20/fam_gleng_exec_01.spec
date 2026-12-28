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

type R1x1_R1x0_EX_CTXAa 0x5600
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
  pick 0x7444 0x0 0x1 0xffffffff
  pick 0x324 0x0 0x1 0xffffffff
type R1x3_R1x2_EX_CTXBa 0x5600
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
  pick 0x7444 0x0 0x1 0xffffffff
  pick 0x324 0x0 0x1 0xffffffff
type R2x4_EX_CTXAa 0x5600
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
  u8 0x7580 0 1
type R2x5_EX_CTXBa 0x5600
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
  u8 0x7580 0 1
type R3x6_EX_CTXAa 0x5600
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
  u16 0x4a10 0 1
type R3x7_EX_CTXBa 0x5600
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
  u16 0x4a10 0 1
type R4x8_EX_CTXAa 0x5600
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
  u16 0x4a10 0 1
type R4x9_EX_CTXBa 0x5600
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
  u16 0x4a10 0 1
type R5x11_R5x10_CX_DATA 0x100
  randfill 0 0x100 0x40000000
  pick 0x0 0x0 0x2600 0x2601 0x2602
type R5x13_R5x12_CX_DATA 0x100
  randfill 0 0x100 0x40000000
  pick 0x0 0x0 0x2600 0x2601 0x2602
type R5x15_R5x14_CX_DATA 0x100
  randfill 0 0x100 0x40000000
  pick 0x0 0x0 0x2600 0x2601 0x2602
type R6x16_EX_CTXAa 0x5600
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
type R6x17_EX_CTXBa 0x5600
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
type R7x18_EX_CTXAa 0x5600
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
  pick 0x4a68 0x0 0x1 0xffffffff
type R7x19_EX_CTXBa 0x5600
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
  pick 0x4a68 0x0 0x1 0xffffffff
type R8x20_EX_CTXAa 0x5600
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
  pick 0x3388 0x0 0x1 0xffffffff
type R8x21_EX_CTXBa 0x5600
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
  pick 0x3388 0x0 0x1 0xffffffff
type R9x22_EX_CTXAa 0x5600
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
  u8 0x30ab 0 1
type R9x23_EX_CTXBa 0x5600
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
  u8 0x30ab 0 1
type R10x24_EX_CTXAa 0x5600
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
  pick 0x4a68 0x0 0x1 0xffffffff
type R10x25_EX_CTXBa 0x5600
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
  pick 0x4a68 0x0 0x1 0xffffffff
type R11x26_EX_CTXAa 0x5600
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
  pick 0x4a68 0x0 0x1 0xffffffff
type R11x27_EX_CTXBa 0x5600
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
  pick 0x4a68 0x0 0x1 0xffffffff
type R12x28_EX_CTXAa 0x5600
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
  pick 0x4a68 0x0 0x1 0xffffffff
type R12x29_EX_CTXBa 0x5600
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
  pick 0x4a68 0x0 0x1 0xffffffff
type R13x30_EX_CTXAa 0x5600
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
  u16 0x4a10 0 1
type R13x31_EX_CTXBa 0x5600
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
  u16 0x4a10 0 1
type R14x32_EX_CTXAa 0x5600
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
  pick 0x7444 0x0 0x1 0xffffffff
type R14x33_EX_CTXBa 0x5600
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
  pick 0x7444 0x0 0x1 0xffffffff
type R15x34_EX_CTXAa 0x5600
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
type R15x35_EX_CTXBa 0x5600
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
func _glEndNoMat_Exec
  arg 0 ptr EX_CTXAa
func _glEndNoMat_Exec
  arg 0 ptr EX_CTXBa
func _glEndQuery_Exec
  arg 0 ptr R1x1_R1x0_EX_CTXAa
  arg 1 pick 0 0x8914
func _glEndQuery_Exec
  arg 0 ptr R1x3_R1x2_EX_CTXBa
  arg 1 pick 0 0x8914
func _glEndQuery_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glEndQuery_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glEndRDirty_Exec
  arg 0 ptr R2x4_EX_CTXAa
func _glEndRDirty_Exec
  arg 0 ptr R2x5_EX_CTXBa
func _glEnd_Exec
  arg 0 ptr EX_CTXAa
func _glEnd_Exec
  arg 0 ptr EX_CTXBa
func _glEnd_ListExec
  arg 0 ptr EX_CTXAa
func _glEnd_ListExec
  arg 0 ptr EX_CTXBa
func _glEvalCoord1f_ListExec
  arg 0 ptr EX_CTXAa
func _glEvalCoord1f_ListExec
  arg 0 ptr EX_CTXBa
func _glEvalCoord2d_ListExec
  arg 0 ptr EX_CTXAa
func _glEvalCoord2d_ListExec
  arg 0 ptr EX_CTXBa
func _glEvalMesh1_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x1b00 0x1b01
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 2
func _glEvalMesh1_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x1b00 0x1b01
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 2
func _glEvalMesh1_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glEvalMesh1_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glEvalMesh2_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x1b02 0x1b01 0x1b00
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 2
  arg 4 pick 0 0xffffffff
  arg 5 pick 0 2
func _glEvalMesh2_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x1b02 0x1b01 0x1b00
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 2
  arg 4 pick 0 0xffffffff
  arg 5 pick 0 2
func _glEvalPoint1_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glEvalPoint1_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glEvalPoint1_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glEvalPoint2_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glEvalPoint2_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glEvalPoint2_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glEvalPoint2_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glFeedbackBuffer_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 pick 0 0x600 0x5ff 0x601 4 3 5
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glFeedbackBuffer_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 pick 0 0x600 0x5ff 0x601 4 3 5
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glFinalCombinerInputNV_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8523 0x8522 0x8524
  arg 2 pick 0 0x8530 0x8531 0x8532 0x852f 0x84c0 0x852e 0x84bf
  arg 3 pick 0 0x8536 0x8535 0x8537
  arg 4 pick 0 0x1906 0x1905 0x1904 0x1907
func _glFinalCombinerInputNV_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8523 0x8522 0x8524
  arg 2 pick 0 0x8530 0x8531 0x8532 0x852f 0x84c0 0x852e 0x84bf
  arg 3 pick 0 0x8536 0x8535 0x8537
  arg 4 pick 0 0x1906 0x1905 0x1904 0x1907
func _glFinalCombinerInputNV_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0xb60 0x8529 0x84c1 0x8528 0x852a 2
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glFinishFenceAPPLE_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glFinishFenceAPPLE_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glFinishFenceAPPLE_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glFinishFenceAPPLE_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glFinishObjectAPPLE_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8a0b 0x8d41 0x8074 0x8a0a 0x8d40 0x1702 0x8075
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glFinishObjectAPPLE_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8a0b 0x8d41 0x8074 0x8a0a 0x8d40 0x1702 0x8075
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glFinishObjectAPPLE_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x85b3
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glFinishObjectAPPLE_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glFinishObjectAPPLE_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glFinishRender_Exec
  arg 0 ptr EX_CTXAa
func _glFinishRender_Exec
  arg 0 ptr EX_CTXBa
func _glFinish_Exec
  arg 0 ptr EX_CTXAa
func _glFinish_Exec
  arg 0 ptr EX_CTXBa
func _glFlushRender_Exec
  arg 0 ptr R3x7_EX_CTXBa
func _glFlush_Exec
  arg 0 ptr R4x8_EX_CTXAa
func _glFlush_Exec
  arg 0 ptr R4x9_EX_CTXBa
func _glFogCoordPointer_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x1406 0x140a
  arg 2 pick 0 2
  arg 3 ptr CX_DATA
func _glFogCoordPointer_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x1406 0x140a
  arg 2 pick 0 2
  arg 3 ptr CX_DATA
func _glFogCoordfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glFogCoordfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glFogf_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0xb64 0xb63 0xb65 0xb62 0xb61 0xb66 0x8450
func _glFogf_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0xb64 0xb63 0xb65 0xb62 0xb61 0xb66 0x8450
func _glFogf_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8451 0x855a
func _glFogfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0xb66 0xb65 0xb67 0xb62 0xb64 0xb61 0xb63
func _glFogfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0xb66 0xb65 0xb67 0xb62 0xb64 0xb61 0xb63
func _glFogfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8450 0x855a
func _glFogfv_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glFogfv_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glFogi_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0xb63 0xb64 0xb62 0xb65 0xb61 0xb66 0x8450
  arg 2 ptr CX_DATA
func _glFogi_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0xb63 0xb64 0xb62 0xb65 0xb61 0xb66 0x8450
  arg 2 ptr CX_DATA
func _glFogi_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8451 0x855a
  arg 2 ptr CX_DATA
func _glFogiv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0xb66 0xb65 0xb67 0xb62 0xb64 0xb61 0xb63
  arg 2 ptr R5x11_R5x10_CX_DATA
func _glFogiv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0xb66 0xb65 0xb67 0xb62 0xb64 0xb61 0xb63
  arg 2 ptr R5x13_R5x12_CX_DATA
func _glFogiv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8450 0x855a
  arg 2 ptr R5x15_R5x14_CX_DATA
func _glFramebufferTexture1DEXT_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8d40
  arg 2 pick 0 0x8ce0 0x8d00 0x8d20 0x8cdf 0x8ce1
  arg 3 pick 0 0xde0
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glFramebufferTexture1DEXT_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8d40
  arg 2 pick 0 0x8ce0 0x8d00 0x8d20 0x8cdf 0x8ce1
  arg 3 pick 0 0xde0
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glFramebufferTexture2DEXT_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8d40
  arg 2 pick 0 0x8ce0 0x8d00 0x8d20 0x8cdf 0x8ce1
  arg 3 pick 0 0xde1 0xde0 0xde2 0x8515 0x84f5 0x8514 0x8516
  arg 4 pick 0 0xffffffff
  arg 5 pick 0 0xffffffff 0x1f 0x20 2
func _glFramebufferTexture2DEXT_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8d40
  arg 2 pick 0 0x8ce0 0x8d00 0x8d20 0x8cdf 0x8ce1
  arg 3 pick 0 0xde1 0xde0 0xde2 0x8515 0x84f5 0x8514 0x8516
  arg 4 pick 0 0xffffffff
  arg 5 pick 0 0xffffffff 0x1f 0x20 2
func _glFramebufferTexture2DEXT_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 0x84f6 5 4 6
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glFramebufferTexture3DEXT_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8d40
  arg 2 pick 0 0x8ce0 0x8d00 0x8d20 0x8cdf 0x8ce1
  arg 3 pick 0 0x806f
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 0x1f 2 0x20
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
func _glFramebufferTexture3DEXT_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8d40
  arg 2 pick 0 0x8ce0 0x8d00 0x8d20 0x8cdf 0x8ce1
  arg 3 pick 0 0x806f
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 0x1f 2 0x20
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
func _glFrustum_Exec
  arg 0 ptr EX_CTXAa
func _glFrustum_Exec
  arg 0 ptr EX_CTXBa
func _glGenBuffers_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenBuffers_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenFencesAPPLE_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenFencesAPPLE_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenFramebuffersEXT_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenFramebuffersEXT_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenLists_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glGenLists_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glGenProgramsARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenProgramsARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenQueries_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenQueries_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenRenderbuffersEXT_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenRenderbuffersEXT_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenTextures_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenTextures_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenVertexArraysEXT_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenVertexArraysEXT_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenerateMipmapEXT_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x806f 0xde0 0x8070 0x8513 0xddf 0xde1 2
func _glGenerateMipmapEXT_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x806f 0xde0 0x8070 0x8513 0xddf 0xde1 2
func _glGetActiveAttribARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 0xffffffff
  arg 5 pick 0 1 2 0xffffffff
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
func _glGetActiveAttribARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 0xffffffff
  arg 5 pick 0 1 2 0xffffffff
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
func _glGetActiveUniformARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 0xffffffff
  arg 5 pick 0 1 2 0xffffffff
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
func _glGetActiveUniformARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 0xffffffff
  arg 5 pick 0 1 2 0xffffffff
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
func _glGetAttachedObjectsARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glGetAttachedObjectsARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glGetAttribLocationARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetAttribLocationARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetBooleanv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glGetBooleanv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glGetBufferParameteriv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8893 0x8892 0x88eb 0x88ec 0x8894
  arg 2 pick 0 0x8765 0x8764 0x8766 0x88bb 0x88bc
  arg 3 ptr CX_DATA
func _glGetBufferParameteriv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8893 0x8892 0x88eb 0x88ec 0x8894
  arg 2 pick 0 0x8765 0x8764 0x8766 0x88bb 0x88bc
  arg 3 ptr CX_DATA
func _glGetBufferPointerv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8893 0x8892 0x88eb 0x88ec 0x8894
  arg 2 pick 0 0x88bd
  arg 3 ptr CX_DATA
func _glGetBufferPointerv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8893 0x8892 0x88eb 0x88ec 0x8894
  arg 2 pick 0 0x88bd
  arg 3 ptr CX_DATA
func _glGetBufferSubData_Exec
  arg 0 ptr R6x16_EX_CTXAa
  arg 1 pick 0 0x8893 0x8892 0x8894 0x88eb 0x88ec
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 0xffffffff
  arg 4 ptr CX_DATA
func _glGetBufferSubData_Exec
  arg 0 ptr R6x17_EX_CTXBa
  arg 1 pick 0 0x8893 0x8892 0x8894 0x88eb 0x88ec
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 0xffffffff
  arg 4 ptr CX_DATA
func _glGetClipPlane_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x3000 0x2fff 0x3001
func _glGetClipPlane_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x3000 0x2fff 0x3001
func _glGetColorTableParameterfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetColorTableParameterfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetColorTableParameteriv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetColorTableParameteriv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetColorTable_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x8000 0x80e1 0x1903 0x1907 0x1908 0x8001 0x80e0
  arg 3 pick 0 0x8032 0x13ff 0x1407 0x8037 0x8361 0x8365 0x8369
  arg 4 ptr CX_DATA
func _glGetColorTable_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x8000 0x80e1 0x1903 0x1907 0x1908 0x8001 0x80e0
  arg 3 pick 0 0x8032 0x13ff 0x1407 0x8037 0x8361 0x8365 0x8369
  arg 4 ptr CX_DATA
func _glGetColorTable_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x1902 0x1904 0x80df 7 2 6 8
  arg 3 pick 0 0x13fe 0x1400 0x1406 0x8031 0x8033 0x8036 0x8360
  arg 4 ptr CX_DATA
func _glGetCombinerInputParameterfvNV_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x1906 0x1907
  arg 3 pick 0 0x8523 0x8522 0x8524
  arg 4 pick 0 0x8544 0x8543 0x8542
func _glGetCombinerInputParameterfvNV_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x1906 0x1907
  arg 3 pick 0 0x8523 0x8522 0x8524
  arg 4 pick 0 0x8544 0x8543 0x8542
func _glGetCombinerInputParameterivNV_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x1906 0x1907
  arg 3 pick 0 0x8523 0x8522 0x8524
  arg 4 pick 0 0x8544 0x8543 0x8542
  arg 5 ptr CX_DATA
func _glGetCombinerInputParameterivNV_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x1906 0x1907
  arg 3 pick 0 0x8523 0x8522 0x8524
  arg 4 pick 0 0x8544 0x8543 0x8542
  arg 5 ptr CX_DATA
func _glGetCombinerStageParameterfvNV_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x852a 0x8529 0x852b
  arg 3 ptr CX_DATA
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
func _glGetCombinerStageParameterfvNV_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x852a 0x8529 0x852b
  arg 3 ptr CX_DATA
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
func _glGetCompressedTexImage_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8515 0x8514 0x8516
  arg 2 pick 0 0xe 0xd 0xf
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glGetCompressedTexImage_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8515 0x8514 0x8516
  arg 2 pick 0 0xe 0xd 0xf
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glGetConvolutionFilter_Exec
  arg 0 ptr R7x18_EX_CTXAa
  arg 1 pick 0 0x8010 0x800f 0x8011 2
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 ptr CX_DATA
func _glGetConvolutionFilter_Exec
  arg 0 ptr R7x19_EX_CTXBa
  arg 1 pick 0 0x8010 0x800f 0x8011 2
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 ptr CX_DATA
func _glGetConvolutionParameterfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8012 0x8011 0x8010
  arg 2 pick 0 0x8015 0x8014 0x8016 0x8154
func _glGetConvolutionParameterfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8012 0x8011 0x8010
  arg 2 pick 0 0x8015 0x8014 0x8016 0x8154
func _glGetConvolutionParameteriv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8012 0x8011 0x8010
  arg 2 pick 0 0x8018 0x8017 0x8019 0x8015 0x801a 0x8014 0x8013
func _glGetConvolutionParameteriv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8012 0x8011 0x8010
  arg 2 pick 0 0x8018 0x8017 0x8019 0x8015 0x801a 0x8014 0x8013
func _glGetConvolutionParameteriv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x801b 0x8154
func _glGetDoublev_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glGetDoublev_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glGetError_Exec
  arg 0 ptr EX_CTXAa
func _glGetError_Exec
  arg 0 ptr EX_CTXBa
func _glGetFinalCombinerInputParameterfvNV_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8523 0x8522 0x8524
  arg 2 pick 0 0x8544 0x8543 0x8542
func _glGetFinalCombinerInputParameterfvNV_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8523 0x8522 0x8524
  arg 2 pick 0 0x8544 0x8543 0x8542
func _glGetFinalCombinerInputParameterivNV_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8523 0x8522 0x8524
  arg 2 pick 0 0x8544 0x8543 0x8542
  arg 3 ptr CX_DATA
func _glGetFinalCombinerInputParameterivNV_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8523 0x8522 0x8524
  arg 2 pick 0 0x8544 0x8543 0x8542
  arg 3 ptr CX_DATA
func _glGetFloatv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glGetFloatv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glGetFramebufferAttachmentParameterivEXT_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8d40
  arg 2 pick 0 0x8ce0 0x8d00 0x8d20 0x8cdf 0x8ce1
  arg 3 pick 0 0x8cd4 0x8cd3 0x8cd0 0x8cd1 0x8cd2
  arg 4 ptr CX_DATA
func _glGetFramebufferAttachmentParameterivEXT_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8d40
  arg 2 pick 0 0x8ce0 0x8d00 0x8d20 0x8cdf 0x8ce1
  arg 3 pick 0 0x8cd4 0x8cd3 0x8cd0 0x8cd1 0x8cd2
  arg 4 ptr CX_DATA
func _glGetHistogramParameterfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetHistogramParameterfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetHistogram_Exec
  arg 0 ptr R8x20_EX_CTXAa
  arg 1 pick 0 0x8024
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 ptr CX_DATA
func _glGetHistogram_Exec
  arg 0 ptr R8x21_EX_CTXBa
  arg 1 pick 0 0x8024
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 ptr CX_DATA
func _glGetInfoLogARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 2
  arg 3 ptr CX_DATA
  arg 4 ptr CX_DATA
func _glGetInfoLogARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 2
  arg 3 ptr CX_DATA
  arg 4 ptr CX_DATA
func _glGetIntegerv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glGetIntegerv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glGetLightfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x4000 0x3fff 0x4001 7 6 8
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetLightfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x4000 0x3fff 0x4001 7 6 8
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetLightiv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x4000 0x3fff 0x4001 7 6 8
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetLightiv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x4000 0x3fff 0x4001 7 6 8
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetMapdv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701 0xd90 0xd91 0xd92 0xd93 0xd94 0xd95 0xd96 0xd97 0xd98 0xdb0 0xdb1 0xdb2 0xdb3 0xdb4 0xdb5 0xdb6 0xdb7 0xdb8
  arg 2 pick 0 0xa02 0xa01 0xa00
func _glGetMapdv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701 0xd90 0xd91 0xd92 0xd93 0xd94 0xd95 0xd96 0xd97 0xd98 0xdb0 0xdb1 0xdb2 0xdb3 0xdb4 0xdb5 0xdb6 0xdb7 0xdb8
  arg 2 pick 0 0xa02 0xa01 0xa00
func _glGetMapfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0xa02 0xa01 0xa00
func _glGetMapfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0xa02 0xa01 0xa00
func _glGetMapiv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701 0xd90 0xd91 0xd92 0xd93 0xd94 0xd95 0xd96 0xd97 0xd98 0xdb0 0xdb1 0xdb2 0xdb3 0xdb4 0xdb5 0xdb6 0xdb7 0xdb8
  arg 2 pick 0 0xa02 0xa01 0xa00
  arg 3 ptr CX_DATA
func _glGetMapiv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701 0xd90 0xd91 0xd92 0xd93 0xd94 0xd95 0xd96 0xd97 0xd98 0xdb0 0xdb1 0xdb2 0xdb3 0xdb4 0xdb5 0xdb6 0xdb7 0xdb8
  arg 2 pick 0 0xa02 0xa01 0xa00
  arg 3 ptr CX_DATA
func _glGetMaterialfv_Exec
  arg 0 ptr R9x22_EX_CTXAa
  arg 1 pick 0 0x404 0x405
  arg 2 ptr CX_DATA
func _glGetMaterialfv_Exec
  arg 0 ptr R9x23_EX_CTXBa
  arg 1 pick 0 0x404 0x405
  arg 2 ptr CX_DATA
func _glGetMaterialiv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x404 0x405
  arg 2 ptr CX_DATA
  arg 3 ptr CX_DATA
func _glGetMaterialiv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x404 0x405
  arg 2 ptr CX_DATA
  arg 3 ptr CX_DATA
func _glGetMinmaxParameterfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetMinmaxParameterfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetMinmaxParameteriv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x802e
  arg 2 pick 0 0x802f 0x8030
  arg 3 ptr CX_DATA
func _glGetMinmaxParameteriv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x802e
  arg 2 pick 0 0x802f 0x8030
  arg 3 ptr CX_DATA
func _glGetMinmax_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x802e
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 ptr CX_DATA
func _glGetMinmax_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x802e
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 ptr CX_DATA
func _glGetObjectParameterfvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetObjectParameterfvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetObjectParameterivARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetObjectParameterivARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetPixelMapfv_Exec
  arg 0 ptr R10x24_EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glGetPixelMapfv_Exec
  arg 0 ptr R10x25_EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glGetPixelMapuiv_Exec
  arg 0 ptr R11x26_EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glGetPixelMapuiv_Exec
  arg 0 ptr R11x27_EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glGetPixelMapusv_Exec
  arg 0 ptr R12x28_EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glGetPixelMapusv_Exec
  arg 0 ptr R12x29_EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glGetPointerv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8090 0x8091 0x808f 0x808e 0x8093 0x8092 0x845d
  arg 2 ptr CX_DATA
func _glGetPointerv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8090 0x8091 0x808f 0x808e 0x8093 0x8092 0x845d
  arg 2 ptr CX_DATA
func _glGetPointerv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x86ac 0xdf0 0xdf3 0x8456 0x845e 0x8521 0x86ad
  arg 2 ptr CX_DATA
func _glGetPolygonStipple_Exec
  arg 0 ptr R13x30_EX_CTXAa
  arg 1 pick 0 0x20
func _glGetPolygonStipple_Exec
  arg 0 ptr R13x31_EX_CTXBa
  arg 1 pick 0 0x20
func _glGetProgramEnvParameterdvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x100 0xff 0xfe 0x7f 0x7e 0x80
func _glGetProgramEnvParameterdvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x100 0xff 0xfe 0x7f 0x7e 0x80
func _glGetProgramEnvParameterfvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x100 0xff 0xfe 0x7f 0x7e 0x80
  arg 3 ptr CX_DATA
func _glGetProgramEnvParameterfvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x100 0xff 0xfe 0x7f 0x7e 0x80
  arg 3 ptr CX_DATA
func _glGetProgramInfoLog_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
  arg 2 pick 0 2
  arg 3 ptr CX_DATA
  arg 4 ptr CX_DATA
func _glGetProgramInfoLog_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
  arg 2 pick 0 2
  arg 3 ptr CX_DATA
  arg 4 ptr CX_DATA
func _glGetProgramLocalParameterdvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x100 0xff 0xfe 0x7f 0x7e 0x80
func _glGetProgramLocalParameterdvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x100 0xff 0xfe 0x7f 0x7e 0x80
func _glGetProgramLocalParameterfvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x100 0xff 0xfe 0x7f 0x7e 0x80
  arg 3 ptr CX_DATA
func _glGetProgramLocalParameterfvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x100 0xff 0xfe 0x7f 0x7e 0x80
  arg 3 ptr CX_DATA
func _glGetProgramStringARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x8628
  arg 3 ptr CX_DATA
func _glGetProgramStringARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x8628
  arg 3 ptr CX_DATA
func _glGetProgramivARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x88a4 0x8677 0x88a3 0x8678 0x8676 0x8807 0x880b
  arg 3 ptr CX_DATA
func _glGetProgramivARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x88a4 0x8677 0x88a3 0x8678 0x8676 0x8807 0x880b
  arg 3 ptr CX_DATA
func _glGetProgramivARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x880f 0x88a1 0x88a2 0x88a8 0x88ac 0x88af 0x88b3
  arg 3 ptr CX_DATA
func _glGetProgramiv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetProgramiv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetQueryObjectiv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x8866 0x8865 0x8867
  arg 3 ptr CX_DATA
func _glGetQueryObjectiv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x8866 0x8865 0x8867
  arg 3 ptr CX_DATA
func _glGetQueryObjectuiv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x8866 0x8865 0x8867
  arg 3 ptr CX_DATA
func _glGetQueryObjectuiv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x8866 0x8865 0x8867
  arg 3 ptr CX_DATA
func _glGetQueryiv_Exec
  arg 0 ptr R14x32_EX_CTXAa
  arg 1 pick 0 0x8914
  arg 2 pick 0 0x8864 0x8865
  arg 3 ptr CX_DATA
func _glGetQueryiv_Exec
  arg 0 ptr R14x33_EX_CTXBa
  arg 1 pick 0 0x8914
  arg 2 pick 0 0x8864 0x8865
  arg 3 ptr CX_DATA
func _glGetRenderbufferParameterivEXT_Exec
  arg 0 ptr R15x34_EX_CTXAa
  arg 1 pick 0 0x8d41
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetRenderbufferParameterivEXT_Exec
  arg 0 ptr R15x35_EX_CTXBa
  arg 1 pick 0 0x8d41
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetSeparableFilter_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8012
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
func _glGetSeparableFilter_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8012
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
func _glGetShaderInfoLog_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 2
  arg 3 ptr CX_DATA
  arg 4 ptr CX_DATA
func _glGetShaderInfoLog_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 2
  arg 3 ptr CX_DATA
  arg 4 ptr CX_DATA
func _glGetShaderSourceARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 2
  arg 3 ptr CX_DATA
  arg 4 ptr CX_DATA
func _glGetShaderSourceARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 2
  arg 3 ptr CX_DATA
  arg 4 ptr CX_DATA
func _glGetShaderiv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x8b4e
  arg 3 ptr CX_DATA
func _glGetShaderiv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x8b4e
  arg 3 ptr CX_DATA
func _glGetString_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x1f01 0x1f00 0x1f02 0x1f04 0x1f03 0x8874 0x8875
func _glGetString_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x1f01 0x1f00 0x1f02 0x1f04 0x1f03 0x8874 0x8875
func _glGetString_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x1f05 0x8873 0x8b8c
func _glGetTexEnvfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x2300 0x8500 0x86de 0x8861
  arg 2 pick 0 0x2201 0x8573 0x858a 0x8592 0x8599 0x2200 0x8571
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
func _glGetTexEnvfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x2300 0x8500 0x86de 0x8861
  arg 2 pick 0 0x2201 0x8573 0x858a 0x8592 0x8599 0x2200 0x8571
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
func _glGetTexEnvfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x8572 0x8582 0x8589 0x8591 0x8598 0xd1c 0x8501
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
func _glGetTexEnviv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x2300 0x8500 0x86de 0x8861
  arg 2 pick 0 0x2201 0x8573 0x858a 0x8592 0x8599 0x2200 0x8571
  arg 3 ptr CX_DATA
func _glGetTexEnviv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x2300 0x8500 0x86de 0x8861
  arg 2 pick 0 0x2201 0x8573 0x858a 0x8592 0x8599 0x2200 0x8571
  arg 3 ptr CX_DATA
func _glGetTexEnviv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x8572 0x8582 0x8589 0x8591 0x8598 0xd1c 0x8501
  arg 3 ptr CX_DATA
func _glGetTexGendv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x2002 0x2001 0x2000 0x2003 0x1fff 0x2004
  arg 2 pick 0 0x2502 0x2501 0x2500
func _glGetTexGendv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x2002 0x2001 0x2000 0x2003 0x1fff 0x2004
  arg 2 pick 0 0x2502 0x2501 0x2500
func _glGetTexGenfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x2002 0x2001 0x2000 0x2003 0x2004
  arg 2 pick 0 0x2501 0x2502 0x2500 0x24ff
func _glGetTexGenfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x2002 0x2001 0x2000 0x2003 0x2004
  arg 2 pick 0 0x2501 0x2502 0x2500 0x24ff
func _glGetTexGeniv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x2002 0x2003 0x2004 0x2001 0x2000
  arg 2 pick 0 0x2501 0x2500 0x2502 0x24ff 0x2503
  arg 3 ptr CX_DATA
func _glGetTexGeniv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x2002 0x2003 0x2004 0x2001 0x2000
  arg 2 pick 0 0x2501 0x2500 0x2502 0x24ff 0x2503
  arg 3 ptr CX_DATA
func _glGetTexImage_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8515 0x8514 0x8516
  arg 2 pick 0 0xe 0xd 0xf
  arg 3 pick 0 0x1900 0x1902 0x8000 0x1901 0x1907 0x1908 0x190b
  arg 4 pick 0 0x8032 0x140b 0x140c 0x8364 0x8369 0x8033 0x8365
  arg 5 ptr CX_DATA
func _glGetTexImage_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8515 0x8514 0x8516
  arg 2 pick 0 0xe 0xd 0xf
  arg 3 pick 0 0x1900 0x1902 0x8000 0x1901 0x1907 0x1908 0x190b
  arg 4 pick 0 0x8032 0x140b 0x140c 0x8364 0x8369 0x8033 0x8365
  arg 5 ptr CX_DATA
func _glGetTexImage_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 0x7fff 0x80e0 0x190a 0x7ffe 0x80df 0x80e1
  arg 4 pick 0 0x8368 0x140a 0x8034 0x8366 0x8367 0x1400 0x8037
  arg 5 ptr CX_DATA
func _glGetTexParameterPointervAPPLE_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x85b8
  arg 3 ptr CX_DATA
func _glGetTexParameterPointervAPPLE_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x85b8
  arg 3 ptr CX_DATA
func _glGetTexParameterfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glGetTexParameterfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glGetTexParameteriv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
  arg 3 ptr CX_DATA
func _glGetTexParameteriv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
  arg 3 ptr CX_DATA
func _glGetUniformLocationARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetUniformLocationARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetUniformfvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetUniformfvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetUniformivARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetUniformivARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetVertexAttribPointervARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x10 0xf
  arg 2 pick 0 0x8645
  arg 3 ptr CX_DATA
func _glGetVertexAttribPointervARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x10 0xf
  arg 2 pick 0 0x8645
  arg 3 ptr CX_DATA
func _glGetVertexAttribdvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0xf 0xe 0x10
  arg 2 pick 0 0x8626 0x8a06 0x8a08 0x8624 0x8625 0x8a02 0x8a04
func _glGetVertexAttribdvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0xf 0xe 0x10
  arg 2 pick 0 0x8626 0x8a06 0x8a08 0x8624 0x8625 0x8a02 0x8a04
func _glGetVertexAttribdvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x8a05 0x8a07 0x8622 0x8623 0x886a 0x8a03 0x8a09
func _glGetVertexAttribfvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0xf 0xe 0x10
  arg 2 pick 0 0x8626 0x8a06 0x8a08 0x8624 0x8625 0x8a02 0x8a04
func _glGetVertexAttribfvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0xf 0xe 0x10
  arg 2 pick 0 0x8626 0x8a06 0x8a08 0x8624 0x8625 0x8a02 0x8a04
func _glGetVertexAttribfvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x8a05 0x8a07 0x8622 0x8623 0x886a 0x8a03 0x8a09
func _glGetVertexAttribivARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x10 0xf
  arg 2 pick 0 0x8623 0x8626 0x8a06 0x8a08 0x8622 0x8625 0x886a
  arg 3 ptr CX_DATA
func _glGetVertexAttribivARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x10 0xf
  arg 2 pick 0 0x8623 0x8626 0x8a06 0x8a08 0x8622 0x8625 0x886a
  arg 3 ptr CX_DATA
func _glGetVertexAttribivARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x8a02 0x8a04 0x8a05 0x8a07 0x886b 0x889f 0x8a03
  arg 3 ptr CX_DATA
func _glHint_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0xc53 0xc54 0xc55 0xc52 0x80f0 0x8534 0xc50
  arg 2 pick 0 0x1100 0x10ff 0x1101 2 3
func _glHint_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0xc53 0xc54 0xc55 0xc52 0x80f0 0x8534 0xc50
  arg 2 pick 0 0x1100 0x10ff 0x1101 2 3
func _glHint_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0xc51 0x80f1 0x8192 0x84ef 0x8535 0x85b1 0x8b8b
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glHint_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glHint_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glHistogram_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x20001 0x20000 2
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glHistogram_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x20001 0x20000 2
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701

type RF0__glEvalPoint1_Exec 0x5600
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
set 0x74a8 1
func _glEvalPoint1_Exec
  arg 0 ptr RF0__glEvalPoint1_Exec
  arg 1 pick 0 1 2 3 4 0x1700 0x1701

type RF0__glFlushRender_Exe 0x5600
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
u16 0x4a10 0x8000 0xffff
func _glFlushRender_Exec
  arg 0 ptr RF0__glFlushRender_Exe
