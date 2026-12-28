#!/usr/bin/env python3
"""onemiss.py IN.spec OUT.spec : arg-level fixes for the coverage-gap rows missing exactly 1 block (gleng_gap_all.tsv guards): append extra pick values to the named args of every func block of the row (invalid enum for the error-path block, valid enum for the range-check block)."""
import re,sys
ADD={
 '_glCallLists_Exec':{2:['0x1400','0x1401','0x1402','0x1403','0x1404','0x1405','0x1406','0x1407','0x1408','0x1409']},
 '_glGetMapdv_Exec':{1:['0xd90','0xd91','0xd92','0xd93','0xd94','0xd95','0xd96','0xd97','0xd98','0xdb0','0xdb1','0xdb2','0xdb3','0xdb4','0xdb5','0xdb6','0xdb7','0xdb8']},
 '_glMap1d_Exec':{1:['0xd90','0xd91','0xd92','0xd93','0xd94','0xd95','0xd96','0xd97','0xd98']},
 '_glMap1f_Exec':{1:['0xd90','0xd91','0xd92','0xd93','0xd94','0xd95','0xd96','0xd97','0xd98']},
 '_glMinmax_Exec':{2:['0x1906','0x1907','0x1908','0x1909','0x190a','0x8040','0x8058']},
}
ADD['_glGetMapiv_Exec']=ADD['_glGetMapdv_Exec']
s=open(sys.argv[1]).read()
def fix(m):
    row=m.group(1); b=m.group(0)
    if row not in ADD: return b
    for n,v in ADD[row].items():
        b=re.sub(r'(?m)^(  arg %d pick .*)$'%n,lambda mm:mm.group(1)+' '+' '.join(v),b)
    return b
s=re.sub(r'(?m)^func (\w+)\n(?:  .*\n)+',fix,s)
open(sys.argv[2],'w').write(s)
