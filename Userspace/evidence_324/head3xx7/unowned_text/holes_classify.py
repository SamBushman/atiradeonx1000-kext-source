#!/usr/bin/env python3
"""holes_classify.py : for every unowned stock __text hole (H's unowned_text_dec20.tsv) find the instruction sequence in the head3xx7 image (normalised: branch targets / bcl removed, so only the instruction words' meaning is compared),
report class (code if every word disassembles as an instruction, data otherwise), the h7 address, and the enclosing h7 symbol (image nm)."""
import re,sys,bisect,collections
corp=sys.argv[1]
SD={'GLEngine':('/home/sam/g5logs/g181/stock_gleng.dis','ifd/ifd_gleng_new.dis','dp/nm_gleng_new.txt'),
    'libGLProgrammability':('/home/sam/g5logs/final_eval/fnfuzz/stock_glprog.dis','ifd/ifd_glprog_new.dis','dp/nm_glprog_new.txt'),
    'GA':('/home/sam/g5logs/final_eval/fnfuzz/stock_ga.dis',None,None),'libGL':('/home/sam/g5logs/final_eval/fnfuzz/stock_libgl.dis',None,None)}
sp,hp,np_=SD[corp]
BR=re.compile(r'^(b|bl|bc|bcl|bdnz|bdz|beq|bne|blt|bgt|ble|bge|bso|bns|bdnzf|bdnzt|bdzf|bdzt|bun|bnu)(\.|$)|^b[a-z]+[+-]?$')
def norm(m,a):
    if m.startswith('b') and not (m.endswith('lr') or m.endswith('ctr') or m.endswith('ctrl') or m.endswith('lrl')):
        parts=a.split(',');parts[-1]='T';return (m,','.join(parts))
    a=re.sub(r'(?<![A-Za-z0-9_])(?!r\d|f\d|cr\d|lr|ctr|0x)[A-Za-z_][A-Za-z_0-9\.\$]*','S',a)
    a=re.sub(r'0x[0-9a-f]{5,}','A',a)
    return (m,a)
def load(p):
    L=[]
    for l in open(p,errors='replace'):
        m=re.match(r'([0-9a-f]{8})\t(\S+)\t?(.*)',l)
        if m: L.append((int(m.group(1),16),m.group(2),m.group(3).split(';')[0].strip()))
    return L
S=load(sp);sidx={a:i for i,(a,_,_) in enumerate(S)}
if hp:
    H=load(hp);Hn=[norm(m,a) for _,m,a in H]
    IDX=collections.defaultdict(list)
    for ii,x in enumerate(Hn): IDX[x].append(ii)
import subprocess
holes=[]
for l in open('/home/sam/g5logs/proof_ledger/wt/Userspace/proof_inputs/unowned_text_dec20.tsv'):
    p=l.split()
    if p[0]==corp: holes.append((int(p[1],16),int(p[2],16)))
res=[]
for s,e in holes:
    ins=[S[sidx[a]] for a in range(s,e,4) if a in sidx]
    bad=[x for x in ins if x[1].startswith('.') or x[1]=='?' or x[1] in('.long','.word')]
    cls='data' if bad and len(bad)>len(ins)//2 else 'code'
    h=''
    if hp:
        pat=[norm(m,a) for _,m,a in ins]
        pos=0;pieces=[]
        while pos<len(pat):
            best=(0,None)
            for c in IDX.get(pat[pos],[]):
                k=0
                while pos+k<len(pat) and c+k<len(Hn) and Hn[c+k]==pat[pos+k]: k+=1
                if k>best[0]: best=(k,c)
            if best[0]<1: pieces.append('?%d@%x'%(1,ins[pos][0])); pos+=1; continue
            pieces.append('%x+%d'%(H[best[1]][0],best[0]*4)); pos+=best[0]
        h=';'.join(pieces)
    res.append((s,e,e-s,cls,h))
for r in res: print('%s\t0x%x\t0x%x\t%d\t%s\t%s'%(corp,r[0],r[1],r[2],r[3],r[4] or '-'))
