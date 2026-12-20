#!/usr/bin/env python3
# usage: d38_rows_audit.py name... -> per-row: declared return type in the GLEngine corpus, source call sites (+kinds), stock disassembly callers (from exec_consumers_audit output /tmp/ec.txt produced by execconsumers.py run in ~/g5logs/g181)
import re,glob,sys,collections
G='/home/sam/g5logs/g181/wt_fix/Userspace/GLEngine/ppc/'
ec=open('/tmp/ec.txt').read().split('\n') if len(sys.argv)>1 else []
print('entry\tdecl_return\tsrc_sites\tsite_kinds\tstock_asm_callers')
for n in sys.argv[1:]:
    decl='?'; kinds=collections.Counter(); sites=[]
    for f in sorted(glob.glob(G+'part_*.c')):
        L=open(f,errors='replace').read().split('\n')
        for i,l in enumerate(L):
            if n not in l: continue
            m=re.match(r'^\s*(void|int|undefined\d?|uint|long|float|double)\s+\*?'+re.escape(n)+r'\s*\(',l)
            if m: decl=decl if decl!='?' else m[1]
            elif re.match(r'^\s*\*?'+re.escape(n)+r'\s*\(',l) or re.search(r'[=;(,{]\s*\*?'+re.escape(n)+r'\s*\(',l):
                kinds['void-cast call' if re.search(r'\(\s*void\s*\(\s*\*\s*\)',l) else 'bare call']+=1; sites.append(f.split('/')[-1]+':%d'%(i+1))
    asm=[x for x in ec if len(x.split())>=3 and x.split()[2]==n]
    print('%s\t%s\t%d\t%s\t%s'%(n,decl,len(sites),dict(kinds),'; '.join(' '.join(x.split()[0:1]+x.split()[3:]) for x in asm) or 'none (table/slot only)'))
