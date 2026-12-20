#!/usr/bin/env python3
"""rowfix.py IN.spec OUT.spec ROW 'ctxlines1@@ctxlines2..' 'extra-type-text': the row's first func block (state-OK ctx A) is replaced by one block per '@@' variant, each with its own ctx type RF<k>_<row> = copy of EX_CTXAa + that variant's lines (\\n separated); the row's other blocks (the B / error-path ctx) are kept. Row-specific fragments for D38-wider rows."""
import re,sys
src,dst,row,ctxadd,types=sys.argv[1:6]
s=open(src).read()
base=re.search(r'type EX_CTXAa 0x5600\n(?:  .*\n)+',s).group(0)
blocks=re.findall(r'(?m)^func %s\n(?:  .*\n)+'%re.escape(row),s)
assert blocks,row
first=blocks[0]
s=s.replace(first,'',1)
out=''
for k,v in enumerate(ctxadd.split('@@')):
    tn='RF%d_%s'%(k,re.sub(r'\W','',row)[:18])
    out+=base.replace('type EX_CTXAa 0x5600','type %s 0x5600'%tn,1)+v.replace('\\n','\n').rstrip('\n')+'\n'
    out+=first.replace('ptr EX_CTXAa','ptr '+tn,1) if 'ptr EX_CTXAa' in first else re.sub(r'ptr \S*EX_CTX\S+','ptr '+tn,first,1)
s=s.rstrip('\n')+'\n'+types.replace('\\n','\n')+'\n'+out
open(dst,'w').write(s)
