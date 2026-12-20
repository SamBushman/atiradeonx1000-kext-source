#!/usr/bin/env python3
"""patch_gld_gap.py SPECFILE [SOURCES.tsv ...] (fork F, Dec 20): traceable guards (gld_gap_sources.tsv / gld_gap_vk597.tsv from gap_dec20/gld_gap.py) applied to fam_gld_<FAMILY>.spec. A guard whose compare register traces to `argN+o1+o2+...+ok` (o1..o(k-1) pointer fields, ok the compared word) against an immediate: the type chain from arg N down to the field is CLONED per row (R<k>_<T>, shared flag dropped) and the last field gets `pick ok {imm-1, imm, imm+1, 0}` (for pointer words that are only compared with 0 the existing percentage line is kept). Guards that are call results, flag tests or register compares are not traceable to one field and are left to the generic graph."""
import re,sys,collections
SPECF=sys.argv[1]; F=SPECF; srcs=sys.argv[2:] or ['gld_gap_sources.tsv']; spec=open(SPECF).read()
G=collections.defaultdict(list)
for sf in srcs:
  for l in open(sf):
    if l.startswith('#'): continue
    c=l.rstrip('\n').split('\t')
    if len(c)<8: continue
    c5=re.sub(r'^add:(arg\d+):(\d+)\+(0x[0-9a-f]+)$',lambda m:'%s+0x%x'%(m.group(1),int(m.group(2))+int(m.group(3),16)),c[5])
    m=re.fullmatch(r'arg(\d+)((?:\+0x[0-9a-f]+)+)',c5)
    im=re.fullmatch(r'-?(0x[0-9a-f]+|\d+)',c[4])
    if not m or not im: continue
    G[c[0]].append((int(m.group(1)),[int(x,16) for x in m.group(2).split('+')[1:]],int(c[4],0),c[6] if len(c)>6 else 'lwz'))
tdefs={m.group(1):m.group(0) for m in re.finditer(r'(?m)^type (\w+) \S+(?: share)?\n(?:  .*\n)+',spec)}
def vals(i): return [v&0xffffffff for v in dict.fromkeys([i-1,i,i+1,0])]
NEWCHILD=True
newtypes={}
def clone(T,offs,vs,tag,w='lwz'):
    """returns the name of a clone of T whose field path offs ends in pick vs (or None)"""
    if T not in tdefs: return None
    lines=tdefs[T].rstrip('\n').split('\n'); body=lines[1:]
    off=offs[0]; key=hex(off)
    ex=[b for b in body if re.match(r'  \w+ %s\b'%key,b)]
    if len(offs)==1:
        if any(b.startswith('  ptr') for b in ex): return None
        if w in('lbz','lbzx'): fld='  u8 %s %d %d'%(key,max(0,min(vs)&0xff) if min(vs)>=0 else 0,min(max(v for v in vs if v<=0xff),0xff))
        elif w in('lhz','lha'): fld='  u16 %s %d %d'%(key,0,min(max(v for v in vs if v<=0xffff),0xffff))
        else: fld='  pick %s %s'%(key,' '.join(hex(v) for v in sorted(vs)[:8]))
        nb=[b for b in body if b not in ex]+[fld]
    else:
        pl=[b for b in ex if b.startswith('  ptr')]
        if not pl:
            if not NEWCHILD or ex: return None
            gn='%s_G%d'%(tag,len(newtypes)); tdefs[gn]='type %s 0x%x\n  set 0x0 0\n'%(gn,max(0x100,(max(offs[1:])+0x20)&~0xf)); pl=['  ptr %s %s'%(key,gn)]; body=body+pl
        ch=pl[0].split()[2]; cn=clone(ch,offs[1:],vs,tag,w)
        if cn is None: return None
        nb=[('  ptr %s %s%s'%(key,cn,(' '+' '.join(pl[0].split()[3:])) if len(pl[0].split())>3 else '')) if b==pl[0] else b for b in body]
    name='%s_%s'%(tag,T); n=name
    h=re.sub(r'^type \w+ (\S+)(?: share)?$',lambda m:'type %s %s'%(n,m.group(1)),lines[0])
    newtypes[n]=h+'\n'+'\n'.join(nb)+'\n'; return n
G={r:g for r,g in G.items()}
parts=re.split(r'(?m)^(?=func )',spec); hdr=parts[0]; funcs=parts[1:]
byrow=collections.defaultdict(list)
for i,f in enumerate(funcs): byrow[f.split()[1]].append(i)
k=0;nfix=0
for row,gs in sorted(G.items()):
    if row not in byrow: continue
    k+=1; per=collections.defaultdict(list)
    for a,offs,imm,w in gs: per[a].append((offs,imm,w))
    for fi in byrow[row]:
        f=funcs[fi]
        for a,lst in per.items():
            mm=re.search(r'(?m)^  arg %d ptr (\w+)$'%a,f)
            if not mm: continue
            T=mm.group(1); cur=T; tag='R%d'%k; ok=False
            # apply guards sequentially onto the evolving clone
            for offs,imm,w in lst:
                src=cur
                if src not in tdefs and src in newtypes:
                    tdefs[src]=newtypes[src]
                cn=clone(src,offs,vals(imm),tag+'x%d'%len(newtypes),w) if src in tdefs else None
                if cn: cur=cn; tdefs[cn]=newtypes[cn]; ok=True
            if ok: f=f.replace('  arg %d ptr %s\n'%(a,T),'  arg %d ptr %s\n'%(a,cur)); nfix+=1
        funcs[fi]=f
used=set(re.findall(r'\b(R\d+x\d+_\w+)\b',''.join(funcs)))
# keep every clone referenced transitively
changed=True
while changed:
    changed=False
    for n,t in newtypes.items():
        if n in used: 
            for r in re.findall(r'\b(R\d+x\d+_\w+)\b',t):
                if r not in used: used.add(r); changed=True
nt=''.join(t for n,t in newtypes.items() if n in used)
open(SPECF,'w').write(hdr+nt+''.join(funcs))
print(F,k,'rows with traceable guards',nfix,'arg rewrites',len(used),'types')
