import re,collections,glob,sys,os
R=os.path.expanduser('~/atiradeonx1000-kext-source/Userspace')
def load(d):
    return {os.path.basename(f):open(f,errors='replace').read().split('\n') for f in glob.glob(f'{R}/{d}/ppc/part_*.c')}
def defs(src):
    D={}
    for f,L in src.items():
        for i,l in enumerate(L):
            m=re.match(r'^(?:[A-Za-z_][\w \*]*?)\s*\**\s*(_?[A-Za-z_]\w*)\(([^)]*)\)\s*$',l)
            if m and not l.startswith((' ','\t','/')) and m.group(2).strip() and i+1<len(L) and L[i+1].startswith('  '):
                ps=[p.strip() for p in m.group(2).split(',')]
                types={}
                j=i+1
                while j<len(L) and L[j].startswith('  ') and L[j].rstrip().endswith(';'):
                    t=L[j].strip().rstrip(';'); mm=re.match(r'(.*?)(\**)\s*(\w+)(\[.*\])?$',t)
                    if mm: types[mm.group(3)]=(mm.group(1).strip()+mm.group(2))
                    j+=1
                D.setdefault(m.group(1),(ps,types,f))
            else:
                m=re.match(r'^(?:[A-Za-z_][\w \*]*?)\s*\**\s*(_?[A-Za-z_]\w*)\(((?:[^()]*))\)\s*$',l)
                if m and not l.startswith((' ','\t','/')) and ' ' in m.group(2):
                    ps=[];types={}
                    for p in m.group(2).split(','):
                        p=p.strip(); mm=re.match(r'(.*?)(\**)\s*(\w+)(\[.*\])?$',p)
                        if mm: ps.append(mm.group(3)); types[mm.group(3)]=mm.group(1).strip()+mm.group(2)
                    D.setdefault(m.group(1),(ps,types,f))
    return D
def argindex(line,col,callee):
    # count top-level commas between "callee(" and col
    p=line.rfind(callee+')(',0,col)
    if p>=0: p=p+1
    else: p=line.rfind(callee+'(',0,col)
    if p<0: return None
    depth=0;n=0
    for ch in line[p+len(callee):col-1]:
        if ch=='(' : depth+=1
        elif ch==')': depth-=1
        elif ch==',' and depth==1: n+=1
    return n
for d in ['libGLProgrammability','ATIRadeonX1000GLDriver','GLEngine']:
    src=load(d); D=defs(src); res=collections.Counter(); bad=[]
    for l in open(os.path.expanduser(f'~/g5logs/proof_ledger/sweep360/{d}.txt')):
        m=re.match(r'(.*?)/(part_\d+\.c):(\d+):(\d+)',l)
        if not m: continue
        f,ln,col=m.group(2),int(m.group(3)),int(m.group(4)); line=src[f][ln-1]
        pre=line[:col-1]; cs=re.findall(r'(_?[A-Za-z_]\w*)\(',pre)+re.findall(r'\(\*\)\([^)]*\)\)\s*(_?[A-Za-z_]\w*)\)\(',pre)[-1:]
        callee=None
        for c in reversed(cs):
            if c in D: callee=c;break
        if not callee: res['unresolved/indirect']+=1; bad.append((f,ln,'INDIRECT-or-extern',line.strip()[:110])); continue
        k=argindex(line,col,callee); ps,types,df=D[callee]
        if k is None or k>=len(ps): res['no-index']+=1; bad.append((f,ln,callee,'no index')); continue
        t=types.get(ps[k],'int')
        if t in ('float','double'): res['callee param float/double (consistent)']+=1
        else: res['callee param NON-FLOAT '+t]+=1; bad.append((f,ln,callee,f'param {k} {ps[k]} is {t}'))
    print('==',d,dict(res))
    open(os.path.expanduser(f'~/g5logs/proof_ledger/sweep360/{d}_flagged.tsv'),'w').write('\n'.join('\t'.join(map(str,b)) for b in bad))
    for b in bad[:12]:
        if b[2]!='INDIRECT-or-extern': print('  ',b)
