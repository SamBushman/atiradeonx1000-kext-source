#!/usr/bin/env python3
# Static decode of the 5 UNCOVERED libGL toolchain rows, stock libGL (ac62ab01...) vs head3xx7 libGL (6b3df3d6...). Needs emurun.Img (evidence_324/emu_differential).
import sys,struct
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
S=e.Img(sys.argv[1],0); H=e.Img(sys.argv[2],0)
def sx(v): return v-0x10000 if v&0x8000 else v
def W(I,a,n): return struct.unpack('>%dI'%(n//4),bytes(I.mem[a:a+n]))
def find(I,pat):
    lo,hi=I.text[0]; return [a for a in range(lo,hi-4*len(pat),4) if struct.unpack('>%dI'%len(pat),bytes(I.mem[a:a+4*len(pat)]))==pat]
def callers(I,t):
    lo,hi=I.text[0]; c=[]
    for a in range(lo,hi,4):
        w=struct.unpack('>I',I.mem[a:a+4])[0]
        if (w>>26)==18 and not w&2:
            d=w&0x3fffffc; d=d-0x4000000 if d&0x2000000 else d
            if ((a+d)&0xffffffff)==t: c.append(a)
    return c
for n,sa,sz in (('_restf26',0x92f27b4c,36),('_savef26',0x92f27fc0,8),('_savef28',0x92f27fc8,24)):
    pat=W(S,sa,sz); hits=find(H,pat)
    print('%s stock %x: head identical-word hits %s; callers stock %d head %s'%(n,sa,[hex(h) for h in hits],len(callers(S,sa)),{hex(h):len(callers(H,h)) for h in hits}))
def eas(I,a):
    w=W(I,a,48); base=a+8
    return [(base+((w[i]&0xffff)<<16)+sx(w[i+1]&0xffff))&0xffffffff for i in (5,9)]
for tag,I,a in (('stock',S,0x92f27a44),('head',H,0xe20)):
    e1,e2=eas(I,a); print('dyld_stub_binding_helper',tag,hex(e1),hex(e2),'words',hex(struct.unpack('>I',I.mem[e1:e1+4])[0]),hex(struct.unpack('>I',I.mem[e2:e2+4])[0]),'sects',[(s[0],hex(s[1])) for s in I.sects if s[0] in('__dyld','__data')])
def isl(I):
    lo,hi=I.text[0]; out=[]
    for a in range(lo,hi-32,4):
        w=struct.unpack('>8I',bytes(I.mem[a:a+32]))
        if w[0]==0x7c0802a6 and w[1]==0x429f0005 and w[2]==0x7d8802a6 and w[3]>>16==0x3d8c and w[4]==0x7c0803a6 and w[5]>>16==0x398c and w[6]==0x7d8903a6 and w[7]==0x4e800420: out.append((hex(a),hex((a+8+((w[3]&0xffff)<<16)+sx(w[5]&0xffff))&0xffffffff)))
    return out
print('jump islands stock',isl(S),'head',isl(H))
