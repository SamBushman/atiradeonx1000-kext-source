#!/usr/bin/env python3
"""gen_rb.py (fork F, Dec 19): generate the gld_readbackTextureLevel graph specs from rb.tpl semantics. Each variant = one `func` alternative with its own type set (suffix k).
A.spec: 14 alternatives, no stub needed.  B.spec: 3 alternatives that take the gld_submitRing call sites (run with FNFUZZ_STUBFN=1a0f0=1a7d0:0)."""
base=dict(BASEFMT='0x1908',SZ='0x1000',KINDW='0x300',H1C='0',H28='0x00010000',DEPTH='0x00080000',LFLAGS='0',CNT='1',LSTR='0x80',LWH='0x00100008',FB='0x01000000',F32='0',CFLAGS='0',DC='0',FACE='0',MIP='0')
A=[dict(),dict(BASEFMT='0x1909'),dict(BASEFMT='0x1907'),dict(BASEFMT='0x190a'),dict(BASEFMT='0x8049'),dict(BASEFMT='0x1902',F32='0x01000000'),
   dict(KINDW='0x700'),dict(KINDW='0x600',CFLAGS='0x82',H28='0x00030000'),dict(KINDW='0x600',H28='0'),dict(KINDW='0x500'),
   dict(LFLAGS='0x10000000',H1C='0x00010000'),dict(FACE='1',MIP='1',H28='0x00000001'),dict(LWH='0x00000000',LSTR='0x10',DEPTH='0',CNT='2'),dict(FB='0')]
B=[dict(BASEFMT='0x1902',F32='0x01000000',DC='0x7fffffff'),dict(SZ='0x20000',DC='0x7fffffff'),dict(SZ='0x20000',DC='0x7fffffff',KINDW='0x600')]
def gen(vs,tag):
    out=['# gld_readbackTextureLevel directed spec %s (fork F, Dec 19). Layout decoded from the stock GLDriver 31340 (1352 bytes): ctx+0x4 connect, +0x24 flags, +0x1d8 ring tail ptr, +0x1dc/+0x1e4 ring limit/cursor, +0x2998/+0x299c packet callbacks; texture: [0]->level info (+0x10 row stride,+0x14 w/h halfwords,+0x18 depth,+0x1c stamp,+0x20 flags, per-(face,mip) 0x20-byte entries from +0x40: +2 count,+0xc stride,+0x1c source ptr), [4] size, [0xc]->{+2 base GL format}, [0xd]->storage {+0 id,+0xc stamp,+0x10 size,+0x16 kind (3 normal,7,6),+0x17 bias,+0x1c/+0x28 per-face halfwords}, byte +0x38 format, byte +0xc8 (0x1902 packet path). Run: FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=<this> FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=<nargs_gld.tsv> FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1, FNFUZZ_LISTCTX unset. Emulator (stock image) union over the variants: 337/338 instructions, the one miss is the nop padding at 3178c.',
         'type RBSRC 0x400','type RBBUF 0x1000','type RBTAIL 0x40','type RBPKT 0x2000']
    fn=[]
    for k,v in enumerate(vs):
        d=dict(base); d.update(v); s='_%s%d'%(tag,k)
        out+=['type RBFMT%s 0x10'%s,'  set 0x0 %s'%d['BASEFMT'],
              'type RBSTO%s 0x100'%s,'  set 0x0 0x77','  set 0xc 0x11','  set 0x10 %s'%d['SZ'],'  set 0x14 %s'%d['KINDW'],'  set 0x1c %s'%d['H1C'],'  set 0x28 %s'%d['H28'],
              'type RBLEV%s 0xa00'%s,'  set 0x10 %s'%d['LSTR'],'  set 0x14 %s'%d['LWH'],'  set 0x18 %s'%d['DEPTH'],'  set 0x1c 0x22','  set 0x20 %s'%d['LFLAGS']]
        for e in (0x40,0x60,0x1e0,0x200): out+=['  set 0x%x %s'%(e,d['CNT']),'  set 0x%x 0x40'%(e+0xc),'  ptr 0x%x RBSRC'%(e+0x1c)]
        out+=['type RBTEX%s 0x400'%s,'  ptr 0x0 RBLEV%s'%s,'  set 0x10 0x1000','  ptr 0x30 RBFMT%s'%s,'  ptr 0x34 RBSTO%s'%s,'  set 0x38 %s'%d['FB'],'  set 0xc8 %s'%d['F32'],
              'type RBCTX%s 0x3000'%s,'  set 0x4 0x1000','  set 0x24 %s'%d['CFLAGS'],'  set 0x1dc %s'%d['DC'],'  ptr 0x1d8 RBTAIL','  fnqp 0x2998 0 RBPKT','  fnq 0x299c 1 0']
        fn+=['func gld_readbackTextureLevel','  arg 0 ptr RBCTX%s'%s,'  arg 1 ptr RBTEX%s'%s,'  arg 2 pick %s'%d['FACE'],'  arg 3 pick %s'%d['MIP'],'  arg 4 ptr RBFMT%s'%s,'  arg 5 pick 0x1401','  arg 6 ptr RBBUF','  arg 7 pick 0x40']
    return '\n'.join(out+fn)+'\n'
open('fr_gld_readback_A.spec','w').write(gen(A,'a')); open('fr_gld_readback_B.spec','w').write(gen(B,'b'))
