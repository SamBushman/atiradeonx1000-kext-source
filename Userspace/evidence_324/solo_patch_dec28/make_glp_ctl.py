#!/usr/bin/env python3
"""make_glp_ctl.py (G, Dec 28): build the glprog injected positive control B (patched copy; original untouched).
usage: make_glp_ctl.py IN.dylib OUT.dylib ADDRHEX [IN_MD5]
 ADDRHEX = the row's address IN THAT IMAGE as in the ledger (stock 97c13e70; head b74b0). Parses the thin ppc Mach-O, maps the address through the segment
 table (vmaddr..vmaddr+vmsize -> fileoff), requires the first word to be `mflr r0` (7c0802a6) (all glprog C++ functions here start so), prints the 2 original words,
 replaces them with `lwz r3,-32(r1)` (8061ffe0) ; `blr` (4e800020) and prints the file offset, input md5 and output md5.
 stock 7f9f4e4e29e7ec66dac4748872863b4b + 97c13e70 -> offset 0x98e70, output fc678607f18427f5b3410eda43eb8fac."""
import sys,hashlib,struct
src,dst,addr=sys.argv[1],sys.argv[2],int(sys.argv[3],16)
f=bytearray(open(src,'rb').read())
im=hashlib.md5(f).hexdigest()
if len(sys.argv)>4: assert im==sys.argv[4],'input md5 %s != %s'%(im,sys.argv[4])
magic,=struct.unpack('>I',f[:4]); assert magic==0xfeedface,'not a thin 32-bit big-endian Mach-O (fat file: slice it first and give the slice offset)'
nc,=struct.unpack('>I',f[16:20]); p=28; off=None
for i in range(nc):
    c,cs=struct.unpack('>II',f[p:p+8])
    if c==1:
        nm=f[p+8:p+24].rstrip(b'\0'); vm,vs,fo,fs=struct.unpack('>IIII',f[p+24:p+40])
        if nm==b'__TEXT' and vm<=addr<vm+vs: off=addr-vm+fo
    p+=cs
assert off is not None,'address not in __TEXT'
print('file offset 0x%x'%off,'orig words',f[off:off+8].hex())
assert f[off:off+4]==bytes.fromhex('7c0802a6'),'first word is not mflr r0'
f[off:off+4]=bytes.fromhex('8061ffe0'); f[off+4:off+8]=bytes.fromhex('4e800020')
open(dst,'wb').write(f)
print('in md5',im,'out md5',hashlib.md5(f).hexdigest())
