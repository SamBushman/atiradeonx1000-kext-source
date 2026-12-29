import sys,struct,re,bisect
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
D={'_glViewport_Exec':1340,'_glBlendFunc_Exec':28,'_glBlendEquationSeparateEXT_Exec':1832,'_glMapGrid1f_Exec':668,'_glMapGrid1d_Exec':664,'_glMapGrid2f_Exec':676,'_glActiveStencilFace_Exec':2340,'_glDisableVertexAttribARB_Exec':2136,'_glGetVertexAttribPointervARB_Exec':2068,'_glColor3f_CompExec':84,'_glMapGrid1d_CompExec':664,'_glPNTrianglesfATIX_CompExec':1848}
DISP={}
for n,d in D.items():
    for s in (0,4): DISP[d+s]=DISP.get(d+s,[])+[n]
nm=sorted((int(l.split()[0],16),l.split()[2]) for l in open('/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/void_scan_dec29/nm/GLEngine.nm') if len(l.split())>=3 and l.split()[1] in 'tT')
A=[a for a,n in nm]
for lab,path in (('stock','/home/sam/g5logs/g181/emu/j137/GLEngine_stockcopy'),('head','/home/sam/g5logs/g181/emu/j137/GLEngine_rebuilt')):
    I=e.Img(path,0); T=[s for s in I.sects if s[0]=='__text'][0]; lo,sz=T[1],T[2]
    ins=[]
    for p in range(lo,lo+sz,4):
        i=list(md.disasm(bytes(I.mem[p:p+4]),p)); ins.append(i[0] if i else None)
    # per-pointer-load: track registers loaded from 0x4680/0x4684 for next 60 insns until redefined (rough)
    hits={}
    for k,i in enumerate(ins):
        if not i or i.mnemonic!='lwz': continue
        m=re.match(r'(r\d+), (0x4680|0x4684)\((r\d+)\)',i.op_str)
        if not m: continue
        reg=m.group(1)
        for q in range(k+1,min(k+80,len(ins))):
            j=ins[q]
            if not j: break
            if j.mnemonic.startswith('b') and not j.mnemonic.startswith('bl') and False: break
            mm=re.match(r'(r\d+), (0x[0-9a-f]+|\d+)\((r\d+)\)',j.op_str) if j.mnemonic in('lwz','lwzu') else None
            if mm and mm.group(3)==reg:
                d=int(mm.group(2),0)
                if d in DISP: hits.setdefault(tuple(DISP[d]),[]).append(hex(lo+4*k)+'->'+hex(lo+4*q)+' d='+str(d)+' in '+nm[bisect.bisect_right(A,lo+4*q)-1][1])
            if j.op_str.startswith(reg+',') and j.mnemonic not in('cmpwi','cmplwi','stw','sth','stb') and q>k+1 and not (mm and mm.group(3)==reg and False):
                if j.mnemonic in('lwz','addi','mr','li','lis','lwzx') and not (mm and mm.group(3)==reg and j.op_str.startswith(reg+',') and False): break
    print(lab,{k:len(v) for k,v in hits.items()})
    for k,v in hits.items(): print(' ',k,v[:4])
