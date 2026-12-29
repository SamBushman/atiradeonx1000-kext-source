#!/usr/bin/env python3
"""G Dec 29: for every GLEngine/VA ledger row with head_status 'identical' (credited on an older image), compare the function body in each credited non-head image
with the body at the ledger head_addr in the current head: (1) strict word-for-word (proof_static.py IDENT / IDENT-DATAREF / DIFF, branch displacements normalised),
(2) for DIFF: masked instruction compare (mnemonic + registers + small immediates; numbers >=3 hex digits / >=4 decimal digits and symbolic names masked, like
image_function_diff.py) listing the first differing pair. Images: ea5fcb98, 3b8fd502 (GLEngine), 76ef8913 (VA); 3e00644a = G5 ~/rung3/gleng_b12a5097/gleng_link/GLEngine_rebuilt (commit b12a50979), wr_imgs/gleng_3e00644a."""
import sys,re,csv
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
IMG={'ea5fcb98':('GLEngine','/home/sam/g5logs/g181/wr_imgs/gleng_ea5fcb98','static_ea5fcb98_vs_head.tsv'),
     '3b8fd502':('GLEngine','/home/sam/g5logs/g181/wr_imgs/gleng_3b8fd502','static_3b8fd502_vs_head.tsv'),
     '3e00644a':('GLEngine','/home/sam/g5logs/g181/wr_imgs/gleng_3e00644a','static_3e00644a_vs_head.tsv'),
     '76ef8913':('VA','/home/sam/g5logs/g181/wr_imgs/va_76ef8913','static_VA76ef8913_vs_head.tsv')}
HEAD={'GLEngine':'/home/sam/g5logs/g181/emu/j137/GLEngine_rebuilt','VA':'/home/sam/g5logs/g181/wr_imgs/head_va'}
NUM=re.compile(r'0x[0-9a-f]{3,}|[0-9]{4,}'); SYM=re.compile(r'\b(?!r\d+\b|cr\d\b|lr\b|ctr\b|xer\b)[A-Za-z_][A-Za-z_0-9.$]*')
def mask(i): return i.mnemonic+' '+SYM.sub('N',NUM.sub('N',i.op_str))
loaded={}
def img(p):
    if p not in loaded: loaded[p]=e.Img(p,0)
    return loaded[p]
def seq(I,a,n):
    ins=list(md.disasm(bytes(I.mem[a:a+n]),a))
    while ins and ins[-1].mnemonic=='nop': ins.pop()
    return ins
out=open('old_vs_head_audit.tsv','w'); out.write('corpus\tfunction\tstate\thead_addr\tcredit_image\tstrict_class\told_addr\told_size\thead_size\tmasked_result\tfirst_masked_diff\n')
stat={}
for k,(c,p,f) in IMG.items():
    d={}
    for l in open(f):
        q=l.rstrip('\n').split('\t')
        if q[0].startswith('#'): continue
        d[q[1]]=q
    stat[k]=d
import collections
cnt=collections.Counter()
for l in open('rows_identical.tsv'):
    corp,name,state,haddr,evid,hs=l.rstrip('\n').split('\t')
    for m in evid.split(','):
        if m in ('6a22a35c','9765732e'): continue
        if m not in IMG or IMG[m][0]!=corp:
            out.write('\t'.join([corp,name,state,haddr,m,'UNAVAILABLE-IMAGE','','','','',''])+'\n'); cnt[(m,'UNAVAILABLE-IMAGE')]+=1; continue
        q=stat[m].get(name)
        if q is None:
            out.write('\t'.join([corp,name,state,haddr,m,'NO-FUNCTION-IN-OLD','','','','',''])+'\n'); cnt[(m,'NO-FUNCTION')]+=1; continue
        cls=q[7]; oa=int(q[2],16) if q[2].startswith('0x') else int(q[2],16); osz=int(q[3]); ha=int(haddr,16); 
        mres='-';fd=''
        hsz=int(q[5]) if q[4] not in('0','') else 0
        # head body at the LEDGER head address (not the same-name lookup): extent = same instruction count as the old body, trailing nops dropped
        oi=seq(img(IMG[m][1]),oa,osz); hi=seq(img(HEAD[corp]),ha,max(osz,hsz)+64)[:len(oi)] if oi else []
        if cls in ('IDENT','IDENT-DATAREF') and q[4].lower().replace('0x','')==haddr.lower().replace('0x',''):
            mres='STRICT-'+cls
        else:
            mo=[mask(i) for i in oi]; mh=[mask(i) for i in hi]
            if mo==mh and len(oi)==len(hi): mres='MASKED-IDENT'
            else:
                mres='MASKED-DIFF'
                for x,(a,b) in enumerate(zip(mo,mh)):
                    if a!=b: fd='idx %d: %s | %s'%(x,a,b); break
                else: fd='length %d vs %d'%(len(mo),len(mh))
        out.write('\t'.join([corp,name,state,haddr,m,cls,hex(oa),str(osz),str(hsz),mres,fd])+'\n'); cnt[(m,mres)]+=1
for k,v in sorted(cnt.items()): print(k,v)
