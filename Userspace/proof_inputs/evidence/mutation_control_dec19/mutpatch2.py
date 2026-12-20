#!/usr/bin/env python3
# mutpatch2.py IMAGE ADDR SIZE OUT IDX  (fork H Dec 19, coordinator-approved candidate order, fixed BEFORE looking at results).
# Copies IMAGE to OUT and changes ONE instruction inside [ADDR, ADDR+SIZE) (the row's own extent): the IDX-th candidate of the ordered list
#   cat 1: store/load displacement +4 (stw stb sth stfs stfd stwu? NO; lwz lbz lhz lha lfs lfd; base reg != r1)  -- ascending address
#   cat 2: arithmetic/logical immediate +1 (addi addic subfic mulli ori andi. xori; neither RA nor RT/RS is r1)  -- ascending address
#   cat 3: compare constant +1 (cmpi cmpli)
#   cat 4: register operand of a data-path X-form (add subf and or xor, opcode 31): RB ^= 1 (not r0/r1 involved)
# Never branches/CTR/LR, never nops of calls. Prints "addr old new cat desc md5" or NO-CANDIDATE.
import sys,struct,subprocess,hashlib,re
img,addr,size,out=sys.argv[1],int(sys.argv[2],16),int(sys.argv[3],0),sys.argv[4]; idx=int(sys.argv[5]) if len(sys.argv)>5 else 0
seg=subprocess.run(['otool','-l',img],capture_output=True,text=True).stdout
m=re.search(r'segname __TEXT\s+vmaddr (0x[0-9a-f]+)\s+vmsize (0x[0-9a-f]+)\s+fileoff (\d+)',seg)
vm,fo=int(m.group(1),16),int(m.group(3))
data=bytearray(open(img,'rb').read())
DISP={36:'stw',38:'stb',44:'sth',52:'stfs',54:'stfd',32:'lwz',34:'lbz',40:'lhz',42:'lha',48:'lfs',50:'lfd'}
IMM={14:'addi',12:'addic',8:'subfic',7:'mulli',24:'ori',28:'andi.',26:'xori'}
CMP={11:'cmpi',10:'cmpli'}
XF={266:'add',40:'subf',28:'and',444:'or',316:'xor'}
cands=[[],[],[],[]]
for a in range(addr,addr+size,4):
    off=a-vm+fo; w=struct.unpack('>I',data[off:off+4])[0]; op=w>>26; rs=(w>>21)&31; ra=(w>>16)&31; rb=(w>>11)&31
    if w==0x60000000: continue
    if op in DISP and ra!=1: cands[0].append((a,w,(w&0xffff0000)|(((w&0xffff)+4)&0xffff),DISP[op]+' disp+4'))
    elif op in IMM and ra!=1 and rs!=1: cands[1].append((a,w,(w&0xffff0000)|(((w&0xffff)+1)&0xffff),IMM[op]+' imm+1'))
    elif op in CMP: cands[2].append((a,w,(w&0xffff0000)|(((w&0xffff)+1)&0xffff),CMP[op]+' const+1'))
    elif op==31 and ((w>>1)&0x3ff) in XF and 1 not in (rs,ra,rb) and (w&1)==0:
        nrb=rb^1
        if nrb not in (0,1): cands[3].append((a,w,(w&~(31<<11))|(nrb<<11),XF[(w>>1)&0x3ff]+' rb^1'))
flat=[(c+1,)+x for c in range(4) for x in cands[c]]
if idx>=len(flat): print('NO-CANDIDATE %d/%d'%(idx,len(flat))); sys.exit(1)
c,a,w,nw,desc=flat[idx]; off=a-vm+fo
data[off:off+4]=struct.pack('>I',nw); open(out,'wb').write(data)
print('%x %08x %08x cat%d %s idx%d/%d md5 %s'%(a,w,nw,c,desc,idx,len(flat),hashlib.md5(data).hexdigest()))
