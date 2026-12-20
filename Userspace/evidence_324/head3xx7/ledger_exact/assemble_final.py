import collections,re,sys
crt=re.compile(r'atexit|keymgr|_stub|pic_jump|get_globals|add_routine|run_routines|dlsym|dlopen|calloc|malloc|free_stub|cxa_|dyld_func_lookup|find_atexit|our_atexit|^_?restf|^_?savef|dyld_stub_binding')
for t in('gld','gleng','glprog','va'):
    ex={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(f'/home/sam/g5logs/g181/h7/objmap/exact_{t}.tsv')}
    rv={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(f'/home/sam/g5logs/g181/h7/ledgerdiff/ledgerdiff_{t}.tsv')}
    out=[]
    for n,e in ex.items():
        if n=='row': continue
        r=rv[n]
        if e[1]!='not-in-objs': out.append(e);continue
        if crt.search(n) and r[1] in('ambiguous','identical-by-extent','displacement-normalised-identical-by-extent'):
            out.append([n,'absent-from-head-image','','','','crt/atexit/stub code of the stock binary: no corpus object symbol in either build and its stock signature is absent from both head images (no head3xx6/7 code for this row); nothing to carry']);continue
        if r[1] in('identical','displacement-normalised-identical','changed'):
            out.append([n,r[1],r[2],r[3],r[4],r[5]+' [located by image nm name/demangle/split; no object-symbol address]'])
        else:
            out.append([n,'ambiguous',r[2],r[3],r[4],'NOT PLACED: no object-symbol address and no unique image symbol; rev3 extent class %s not used (containment unproven)'%r[1].replace('-by-extent','')])
    open(f'/home/sam/g5logs/g181/h7/objmap/final_{t}.tsv','w').write('row\tclass\th6_addr\th7_addr\textent_bytes\tnote\n'+'\n'.join('\t'.join(map(str,o)) for o in out)+'\n')
    print(t,len(out),dict(collections.Counter(o[1] for o in out)))
