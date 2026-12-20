#!/usr/bin/env python3
# mutpatch.py IMAGE ADDR SIZE OUT [SKIP]  (fork H Dec 19): mutation control. Copies IMAGE to OUT and changes ONE store instruction (stw/stb/sth/stfs/stfd, base register not r1) inside [ADDR, ADDR+SIZE) of the image (hex addr) by +4 bytes of displacement (the LoopInfo__init precedent: stw r31,0x2c(r29) -> 0x30). SKIP = how many candidate stores to skip. Prints: addr old_word new_word, md5 of OUT.
import sys,struct,subprocess,hashlib,re,shutil
img,addr,size,out=sys.argv[1],int(sys.argv[2],16),int(sys.argv[3],0),sys.argv[4]; skip=int(sys.argv[5]) if len(sys.argv)>5 else 0
seg=subprocess.run(['otool','-l',img],capture_output=True,text=True).stdout
m=re.search(r'segname __TEXT\s+vmaddr (0x[0-9a-f]+)\s+vmsize (0x[0-9a-f]+)\s+fileoff (\d+)',seg)
vm,fo=int(m.group(1),16),int(m.group(3))
data=bytearray(open(img,'rb').read())
OPS={36:'stw',38:'stb',44:'sth',52:'stfs',54:'stfd'}
n=0
for a in range(addr,addr+size,4):
    off=a-vm+fo; w=struct.unpack('>I',data[off:off+4])[0]; op=w>>26; ra=(w>>16)&31
    if op in OPS and ra!=1:
        if n<skip: n+=1; continue
        d=w&0xffff; nw=(w&0xffff0000)|((d+4)&0xffff)
        data[off:off+4]=struct.pack('>I',nw); open(out,'wb').write(data)
        print('%x %08x %08x %s +4 md5 %s'%(a,w,nw,OPS[op],hashlib.md5(data).hexdigest())); sys.exit(0)
print('NO-STORE'); sys.exit(1)
