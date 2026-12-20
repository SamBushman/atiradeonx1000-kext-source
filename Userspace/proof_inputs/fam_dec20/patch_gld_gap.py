#!/usr/bin/env python3
"""patch_gld_gap.py FAMILY (fork F, Dec 20): COVERAGE-GAP guards of G's batch 2 (gld_gap_sources.tsv from gap_dec20/gld_gap.py) applied to fam_gld_<FAMILY>.spec. For each row with traceable guards `argN+OFF` / `argN+0x88+0x8` compared against an immediate: clone arg N's object type per row (R<k>_<T>) with `pick OFF` over {imm-1, imm, imm+1, 0} (opcode: the clone's FM_OPINFO R<k>_OPI `pick 0x8`), and point that arg at the clone. Other guards (flag tests, call results, register compares) are not traceable to one field and are left to the generic graph."""
import re,sys,collections
F=sys.argv[1]; spec=open('fam_gld_%s.spec'%F).read()
G=collections.defaultdict(list)
for l in open('gld_gap_sources.tsv'):
    if l.startswith('#'): continue
    c=l.rstrip('\n').split('\t')
    if len(c)<8: continue
    m=re.fullmatch(r'arg(\d+)\+(0x[0-9a-f]+)(\+0x8)?',c[5])
    im=re.fullmatch(r'-?(0x[0-9a-f]+|\d+)',c[4])
    if not m or not im: continue
    G[c[0]].append((int(m.group(1)),int(m.group(2),0),bool(m.group(3)),int(c[4],0)))
def tdef(name):
    m=re.search(r'(?m)^type %s \S+(?: share)?\n(?:  .*\n)+'%re.escape(name),spec); return m.group(0)
def vals(i): return [v&0xffffffff for v in dict.fromkeys([i-1,i,i+1,0])]
newtypes=[];k=0;nfix=0
parts=re.split(r'(?m)^(?=func )',spec); hdr=parts[0]; funcs=parts[1:]
byrow=collections.defaultdict(list)
for i,f in enumerate(funcs): byrow[f.split()[1]].append(i)
for row,gs in sorted(G.items()):
    if row not in byrow: continue
    k+=1; per=collections.defaultdict(dict)   # argN -> {off: set}, opcode -> set
    for a,off,opc,imm in gs:
        if opc and off==0x88: per[a].setdefault('opc',set()).update(vals(imm))
        elif not opc: per[a].setdefault(off,set()).update(vals(imm))
    for fi in byrow[row]:
        f=funcs[fi]
        for a,d in per.items():
            mm=re.search(r'(?m)^  arg %d ptr (\w+)$'%a,f)
            if not mm: continue
            T=mm.group(1)
            try: base=tdef(T)
            except Exception: continue
            lines=base.rstrip('\n').split('\n'); head=lines[0].replace('type %s '%T,'type R%d_%s '%(k,T)); body=lines[1:]
            for off,vs in d.items():
                if off=='opc':
                    od=re.sub(r'^type FM_OPINFO ','type R%d_OPI '%k,tdef('FM_OPINFO').replace(' share','',1),count=1)
                    od=re.sub(r'(?m)^  pick 0x8 .*$','  pick 0x8 '+' '.join(hex(v) for v in sorted(vs)[:8]),od)
                    od=od.rstrip('\n')+'\n'
                    if od not in newtypes: newtypes.append(od)
                    body=[('  ptr 0x88 R%d_OPI'%k) if b.startswith('  ptr 0x88 ') else b for b in body]
                else:
                    ex=[b for b in body if re.match(r'  \w+ %s\b'%hex(off),b)]
                    if any(b.startswith('  ptr') for b in ex): continue
                    body=[b for b in body if b not in ex]+['  pick %s %s'%(hex(off),' '.join(hex(v) for v in sorted(vs)[:8]))]
            nt=head+'\n'+'\n'.join(body)+'\n'
            tn='R%d_%s'%(k,T)
            if nt not in newtypes and not any(x.startswith('type '+tn+' ') for x in newtypes): newtypes.append(nt)
            f=f.replace('  arg %d ptr %s\n'%(a,T),'  arg %d ptr %s\n'%(a,tn)); nfix+=1
        funcs[fi]=f
open('fam_gld_%s.spec'%F,'w').write(hdr+''.join(newtypes)+''.join(funcs))
print(F,k,'rows with traceable guards',nfix,'arg rewrites',len(newtypes),'types')
