#!/usr/bin/env python3
"""mk_ctxspec.py PERROW_SPEC OUT [extra ctx lines file]: replace the first-arg ctx type of each func alternative by ctxA-based type (gle_leaf7 base_types + ctxA body), keep record/arg types."""
import sys,re
L='/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/gle_leaf7_dec28/'
base=open(L+'base_types.spec').read(); body=open(L+'ctxA_body.txt').read().rstrip('\n')+'\n'
src=open(sys.argv[1]).read(); extra=open(sys.argv[3]).read() if len(sys.argv)>3 else ''
def blocks(t):
    bl=[];cur=None
    for l in t.split('\n'):
        if l and l[0] not in ' \t#':
            cur=[l.split()[0],l.split()[1],[l]];bl.append(cur)
        elif cur is not None and l: cur[2].append(l)
    return bl
bb=blocks(base); pb=blocks(src)
tb={b[1]:b for b in bb if b[0]=='type'}
# ctx type names: arg0 ptr targets
ctxs=set()
for b in pb:
    if b[0]=='func':
        for l in b[2]:
            t=l.split()
            if t[:3]==['arg','0','ptr']: ctxs.add(t[3])
out=[];need=set()
def refs(lines):
    for l in lines:
        t=l.split()
        if len(t)>=3 and t[0]=='ptr': yield t[2]
for b in pb:
    if b[0]=='type' and b[1] in ctxs:
        # keep this alternative's own field picks, but swap the body for ctxA + keep ptr/pick lines
        keep=[l for l in b[2][1:] if l.split()[0] in('pick','u8','u16','u32','fnq') ]
        lines=['type %s 0x18700'%b[1]]+body.split('\n')[:-1]+[l for l in keep]
        lines+= extra.rstrip('\n').split('\n') if extra else []
        out.append(lines)
    elif b[0]=='type': out.append(b[2])
    else: out.append(b[2])
alltext=[l for blk in out for l in blk]
todo=list(refs(alltext))
while todo:
    t=todo.pop()
    if t in need or any(l.startswith('type %s '%t) for l in alltext): continue
    if t not in tb: sys.exit('undef '+t)
    need.add(t); todo+=list(refs(tb[t][2]))
pre=[b for b in bb if b[0]=='type' and b[1] in need]
open(sys.argv[2],'w').write(''.join(l+'\n' for b in pre for l in b[2])+''.join(l+'\n' for blk in out for l in blk))
print('types',len(pre)+sum(1 for blk in out if blk[0].startswith('type')))
