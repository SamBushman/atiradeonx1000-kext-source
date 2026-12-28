#!/usr/bin/env python3
"""G Dec 28: add signed-float / flag picks to auto-spec types of pointer args, derived from the stock function's own loads.
usage: gen_signed.py IN.spec ROWS_LEDGER OUT.spec  -> for every ledger row, for arg k ptr TYPE with register r(3+k): lfs/lfd loads at off(rK) get float picks (signed), lwz at off get small-int picks, lbz/lhz get flag picks. Existing pick/randfill lines stay; new pick lines are appended to the type (later fields override)."""
import sys,re,subprocess,collections
spec,led,out=sys.argv[1:4]
G='/home/sam/g5logs/proof_ledger/wt/Userspace/proof_inputs/static/GLEngine.tsv'
rows={l.split('\t')[1]:l.split('\t') for l in open(G)}
names=[l.split('\t')[1] for l in open(led) if l.strip() and not l.startswith('#')]
F=['0','0x3f800000','0xbf800000','0x3f000000','0xbf000000','0x40000000','0xc0000000','0x40400000']
I=['0','1','2','3','4','8','0x10','0x1701']
src=open(spec).read().split('\n')
blocks=[];cur=[]
for l in src:
    if (l.startswith('type ') or l.startswith('func ')) and cur: blocks.append(cur);cur=[]
    cur.append(l)
blocks.append(cur)
types={b[0].split()[1]:b for b in blocks if b[0].startswith('type ')}
funcs={b[0].split()[1]:b for b in blocks if b[0].startswith('func ')}
LD=re.compile(r'(lfs|lfd|lwz|lbz|lhz|lha) \w+, (-?0x[0-9a-f]+|-?\d+)\((r\d+)\)')
added=0
for nm in names:
    if nm not in funcs or nm not in rows: continue
    r=rows[nm]
    dis=subprocess.run(['python3','/tmp/gdd.py','j137/GLEngine_stockcopy',r[2],str(int(r[3])//4)],capture_output=True,text=True,cwd='/home/sam/g5logs/g181/emu').stdout
    use=collections.defaultdict(dict)
    for l in dis.split('\n'):
        m=LD.search(l)
        if m:
            off=int(m.group(2),16) if 'x' in m.group(2) else int(m.group(2))
            if off>=0: use[m.group(3)][off]=m.group(1)
    for l in funcs[nm]:
        t=l.split()
        if len(t)>=4 and t[0]=='arg' and t[2]=='ptr':
            reg='r%d'%(3+int(t[1])); tb=types[t[3]]
            for off,k in sorted(use.get(reg,{}).items()):
                if off>=int(tb[0].split()[2],16): continue
                if k in('lfs','lfd'): tb.append('  pick 0x%x %s'%(off,' '.join(F)));added+=1
                elif k=='lwz': tb.append('  pick 0x%x %s'%(off,' '.join(I)));added+=1
                else: tb.append('  pick 0x%x 0 1 2 3'%off) if k!='lbz' else tb.append('  u8 0x%x 0 3'%off); added+=1
res=[];hdr=src[:next(i for i,x in enumerate(src) if x.startswith(('type ','func ')))]
res+=hdr
for b in blocks:
    if b[0].startswith('type '): res+=types[b[0].split()[1]]
    elif b[0].startswith('func '): res+=funcs[b[0].split()[1]]
open(out,'w').write('\n'.join(res)+'\n'); print(out,'added',added,'lines')
