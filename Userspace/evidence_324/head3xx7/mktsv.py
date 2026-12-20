import pickle,re,glob,sys
md5={'gld':'20782dd9f79c8d4312cc3d0e5a267a35','gleng':'6a22a35c55f91e4cd1e4fb8a4831b442','glprog':'076704cfcf75f51640eee95f7fe2d8c8','va':'9765732e375f10ca29ea04a1dac46381'}
old={'gld':'1d30c6ac1285b5eb519e320d51bb53b2','gleng':'3e00644a9c24ee17bd2b94c38f72f0c8','glprog':'cc02624b4ffecd211007a251baea073b','va':'76ef8913c42097a402cbe7a4896743c3'}
def fnparts(tree,corp):
    m={}
    for f in sorted(glob.glob(f'{tree}/Userspace/{corp}/ppc/part_*.c')):
        for l in open(f,errors='replace'):
            mm=re.match(r'/\* (\S+) @ 0x',l)
            if mm: m[mm.group(1)]=f.split('/')[-1]
    return m
def num(t): return int(t,16) if '0x' in t else int(t)
def immonly(ops):
    ds=set()
    for a,b in ops:
        if len(a)!=len(b): return None
        for x,y in zip(a,b):
            if x==y: continue
            mx=re.sub(r'-?(0x)?[0-9a-f]+','#',x); my=re.sub(r'-?(0x)?[0-9a-f]+','#',y)
            if mx!=my: return None
            nx=[num(t) for t in re.findall(r'-?0x[0-9a-f]+|-?\d+',x)]; ny=[num(t) for t in re.findall(r'-?0x[0-9a-f]+|-?\d+',y)]
            ds.update(q-p for p,q in zip(nx,ny) if p!=q)
    return sorted(ds)
def nopsonly(ops): return all(all(x.startswith('nop') for x in a+b) for a,b in ops)
def symren(ops):
    for a,b in ops:
        if len(a)!=len(b): return False
        for x,y in zip(a,b):
            if x==y: continue
            if '@' not in x or '@' not in y: 
                if re.sub(r'-?(0x)?[0-9a-f]+','#',x)!=re.sub(r'-?(0x)?[0-9a-f]+','#',y): return False
                continue
            if re.sub(r'@\S+','@',x)!=re.sub(r'@\S+','@',y): return False
    return True
cfg=(('gld','gld','ATIRadeonX1000GLDriver'),('gleng','gleng','GLEngine'),('glprog','glprog','libGLProgrammability'),('va','va','ATIRadeonX1000VADriver'))
tot={}
for c,tree,corp in cfg:
    m=fnparts(tree,corp); inten=set(open(f'intended_{c}.txt').read().split()); ip={m.get(n) for n in inten if m.get(n)}
    D=pickle.load(open(f'sd/dd_{c}.tsv.det.pkl','rb'))
    rows=[];cnt={}
    for n,cls,ops in D:
        trap=sum(1 for a,b in ops for x in b if x.startswith('tw'))-sum(1 for a,b in ops for x in a if x.startswith('tw'))
        d=immonly(ops)
        if n in inten: cat='source-edit'; note='source changed in this function'
        elif n=='dyld_stub_binding_helper': cat='displacement-only'; note='linker stub: layout'
        elif d is not None: cat='displacement-only'; note='immediates only; deltas '+','.join(hex(x) for x in d)
        elif nopsonly(ops): cat='padding-nop'; note='only trailing/alignment nop count differs'
        elif symren(ops): cat='data-symbol-rename'; note='same instruction shape, data operand resolved to a different symbol name (content check: data_ptr_compare)'
        elif m.get(n) in ip: cat='compiler-effect'; note='no source edit in this function; same translation unit %s contains a source edit; code generation (register allocation / scheduling) differs; semantics not proven equal -> needs rerun evidence'%m.get(n)
        else: cat='UNEXPLAINED'; note=''
        cnt[cat]=cnt.get(cat,0)+1
        rows.append((n,cls,cat,m.get(n) or '-',trap,note))
    with open(f'changed_{c}.tsv','w') as f:
        f.write('# %s: old head3xx6 md5 %s -> head3xx7 md5 %s ; counts %s ; new trap insns (tw*) in changed code: %d\n'%(c,old[c],md5[c],cnt,sum(r[4] for r in rows)))
        f.write('#function\tstream_class\tcategory\tpart\tnew_trap_insns\tnote\n')
        for r in rows: f.write('\t'.join(map(str,r))+'\n')
    tot[c]=(len(D),cnt,sum(r[4] for r in rows)); print(c,tot[c])
