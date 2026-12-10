"""vacallers.py BIN CORPUSDIR NAME... : for each direct `bl NAME` in the stock Mach-O BIN, the outgoing stack words stored (r1+0x38..) in the straight-line code before the call = max words past r10."""
import sys,re,glob,struct,os,capstone
S,D=sys.argv[1],sys.argv[2]; names=sys.argv[3:]
raw=open(S,'rb').read(); off=0
if struct.unpack('>I',raw[:4])[0]==0xcafebabe:
    for i in range(struct.unpack('>I',raw[4:8])[0]):
        cpu,sub,o,sz,al=struct.unpack('>5I',raw[8+20*i:28+20*i])
        if cpu==18: off=o
t=raw[off:]
MD=capstone.Cs(capstone.CS_ARCH_PPC,capstone.CS_MODE_32|capstone.CS_MODE_BIG_ENDIAN); MD.detail=False
addr={}
for p in glob.glob(D+'/part_*.c'):
    for m in re.finditer(r'^/\* (\S+) @ 0x([0-9a-f]+) ',open(p,errors='replace').read(),re.M): addr[m.group(1)]=int(m.group(2),16)
base=int(os.environ.get('BASE','0'),16)
TEXT_END=int(os.environ.get('TEXT_END','0x1d9000'),16)
words=struct.unpack('>%dI'%(TEXT_END//4),t[:TEXT_END])
for n in names:
    if n not in addr: print(n,'UNKNOWN'); continue
    tgt=addr[n]; res=[]
    for k,w in enumerate(words):
        if (w&0xfc000003)==0x48000001:
            d=w&0x03fffffc; d=d-0x4000000 if d&0x2000000 else d
            if ((k*4+d)&0xffffffff)==tgt-base+0 or ((k*4+d+base)&0xffffffff)==tgt:
                # walk back
                mx=-1; j=k-1; steps=0
                while j>=0 and steps<80:
                    ww=words[j]; op=ww>>26
                    if (ww&0xfc000000)==0x48000000 or (ww&0xfc000000)==0x40000000 or ww==0x4e800020: break  # branch/blr
                    if op in (36,37,38,39,44,45): # stw stwu stb stbu sth sthu  (stw=36)
                        ra=(ww>>16)&31; d16=ww&0xffff
                        if ra==1 and op==36 and 0x38<=d16<=0x7c: mx=max(mx,(d16-0x38)//4+1)
                    j-=1; steps+=1
                res.append((k*4,mx))
    print(n,hex(tgt),'sites',len(res),'max stack words',max([m for _,m in res],default=None),'| sites with >=1:',[hex(a) for a,m in res if m>=1][:80])
