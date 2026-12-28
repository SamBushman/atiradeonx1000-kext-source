#!/usr/bin/env python3
"""gen_exec.py (fork F, Dec 20): ONE graph spec for the GLEngine *_Exec / *_ListExec families (open ledger rows). ctx = GL context (0x7600 bytes): state-valid byte/short fields (+0x4a10 short < 0 passes the 'no begin' guard; +0x7574 error latch), list ctx fields of the CompExec spec, plus an objfill block so pointer fields dereference. Args typed from the decompiled parameter NAMES (pointer-like names -> ptr CX_DATA, enums/sizes -> small picks). Alt A: +0x4a10 high bit set (state OK); alt B: +0x4a10 = 0 and +0x7574 = 0x501 latch variants."""
import os,re,sys,glob
W=os.path.expanduser('~/wt_perf_p2/Userspace')
decl={}
for f in sorted(glob.glob(W+'/GLEngine/ppc/part_*.c')):
    t=open(f,errors='replace').read()
    for m in re.finditer(r'^(?:[a-z_0-9 ]+?[ *])(_?\w+)\(([^)\n]*)\)\s*\n((?:  [^\n]*;\n)*)\{',t,re.M):
        n=m.group(1); ps=[p.strip().split()[-1].lstrip('*') for p in m.group(2).split(',') if p.strip()]
        ty={}
        for p_ in m.group(2).split(','):
            if p_.strip(): ty[p_.strip().split()[-1].lstrip('*')]=p_.strip()
        for d in m.group(3).split(';\n'):
            d=d.strip()
            if d: 
                mm=re.match(r'(.*?)(\w+)$',d.replace('*',' * '))
                if mm: ty[mm.group(2)]=d
        decl.setdefault(n,(ps,ty))
PTRN=re.compile(r'^(v|m|value|values|params|pointer|ptr|data|array|points|matrix|coords|string|names|equation|table|image|pixels|bitmap|lists|indices|textures|buffers|fences|programs|ids|src|dst|out|result|vector|vec|texCoord)$|(Ptr|Data|Array|Matrix|Points|Params|Values)$')
PTR=re.compile(r'(pixels|data|params|param|ptr|array|textures|buffers|names|values|value|v$|coords|string|bitmap|table|indices|list|lists|image|equation|points|matrix|m$|src|dst|out|result|ids|fences|programs|objects)',re.I)
import famlib
BODY=famlib.load(W+'/GLEngine/ppc')
EXTRA={}
if os.path.exists('gleng_gap_all.tsv'):
    for l in open('gleng_gap_all.tsv'):
        c=l.rstrip('\n').split('\t')
        if len(c)>5 and re.fullmatch(r'arg\d+',c[5]) and re.fullmatch(r'-?(0x[0-9a-f]+|\d+)',c[4]): EXTRA.setdefault((c[0],int(c[5][3:])),[]).append(int(c[4],0))
def consts(n,p,cap=7):
    """constants the body compares/offsets the parameter p with (enum domains): values C from `p == C`, `p < C`, `p - C`, `C < p`, `p != C`, plus C-1/C+1 for ordering compares; most-used first, <= 6 values."""
    b=BODY.get(n) or BODY.get(n.lstrip('_'))
    if not b: return []
    body=b[2]; cnt={}
    def add(v,w=1):
        if 2<=v<=0xffffffff: cnt[v]=cnt.get(v,0)+w*(3 if v>=0x100 else 1)
    N=r'(0x[0-9a-fA-F]+|\d+)U?'
    for m in re.finditer(r'\b%s\b\s*(==|!=|<=|>=|<|>|-|\+)\s*\(?%s'%(re.escape(p),N),body):
        v=int(m.group(2),0); op=m.group(1); add(v,3)
        if op in('<','>=','-'): add(v-1,2)
        if op in('<=','>','-'): add(v+1,2)
    for m in re.finditer(r'%s\s*(==|!=|<=|>=|<|>)\s*\(?(?:u?int\))?\b%s\b'%(N,re.escape(p)),body):
        v=int(m.group(1),0); add(v,3); add(v-1,2); add(v+1,2)
    try: idx=DECLP.get(n,[]).index(p)
    except ValueError: idx=-1
    for imm in EXTRA.get((n,idx),[]):
        for v in (imm-1,imm,imm+1): add(v&0xffffffff if v<0 else v,6)
    return [v for v,_ in sorted(cnt.items(),key=lambda x:(-x[1],x[0]))][:cap]
DECLP={k:v[0] for k,v in decl.items()}
rows={}
for l in open(os.path.expanduser('~/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv')):
    c=l.rstrip('\n').split('\t')
    if c[0]=='GLEngine' and c[5] in('NOT-ESTABLISHED','NO-EVIDENCE') and re.search(r'_(Exec|ListExec)$',c[1]): rows[c[1]]=c
# keep the row set stable across ledger-state changes (rows credited since are still in H's ledgers): union with the committed chunk row list
_pin=os.environ.get('ROWS_PIN')
if _pin:
    _all={}
    for l in open(os.path.expanduser('~/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv')):
        c=l.rstrip('\n').split('\t')
        if c[0]=='GLEngine': _all[c[1]]=c
    for l in open(_pin):
        n=l.rstrip('\n').split('\t')[1]
        if n not in rows and n in _all: rows[n]=_all[n]
_only=os.environ.get('ROWS_ONLY')   # file of row names: generate ONLY these rows (state-independent), output prefix fam_gleng_extra
if _only:
    _al={}
    for l in open(os.path.expanduser('~/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv')):
        c=l.rstrip('\n').split('\t')
        if c[0]=='GLEngine': _al[c[1]]=c
    rows={n:_al[n] for n in open(_only).read().split() if n in _al and re.search(r'_(Exec|ListExec)$',n)}
OUTP='fam_gleng_extra' if _only else 'fam_gleng_exec'
base=open(W+'/proof_inputs/gleng_carry_dec20/fr_glColor3d_CompExec.spec').read().split('func _glColor3d_CompExec')[0]
base=re.sub(r'(?m)^#.*\n','',base).replace('C3_CTX','EX_CTX')
import itertools
_ix=itertools.count(4)
base=re.sub(r'(?m)^  fnrec[wp1v]? (0x[0-9a-f]+)\s*$',lambda m:'  fnq %s %d 0 1'%(m.group(1),4+next(_ix)%4),base)   # fnrec* are harness fns: a called ctx slot ends st=31 (wild-branch guard); fnq is a valid target
_CALLSLOTS=[0x49e0,0x49e4,0x49e8,0x49ec,0x49f0,0x49f4,0x49f8,0x49fc,0x4a00,0x4a04,0x4788,0x4710,0x470c,0x47ac,0x46ac,0x481c,0x46a8,0x46a4,0x4810,0x4894,0x4700,0x4718,0x469c,0x4704,0x46f0,0x47b4,0x46f4,0x47dc,0x479c,0x47bc,0x46a0,0x46fc,0x46f8]   # ctx+OFF holds a code pointer the Exec bodies call (census): fnq so the call is a valid target
base=re.sub(r'(?m)^(  fnq 0x4a08 \d+ 0 1)$',lambda m:m.group(1)+''.join('\n  fnq 0x%x %d 0 1'%(o,8+i%4) for i,o in enumerate(_CALLSLOTS)),base)
base=base.replace('  u16 0x4a10 0 65535\n','  u16 0x4a10 {A410}\n').replace('  pick 0x7574 0 0x502\n','  pick 0x7574 0 0x501\n  objfill 0x5000 0x400\n  ptr 0x5148 EX_SHP\n  ptr 0x468c EX_RINF\n  ptr 0x5430 EX_O5430\n  ptr 0x5420 EX_OBJ4E0\n  ptr 0x4a60 EX_OBJ360\n  ptr 0x4684 EX_OBJ660\n  ptr 0x4dd0 EX_OBJ240\n  ptr 0x2e58 EX_OBJ240\n  ptr 0x4dd4 EX_OBJ240\n  ptr 0x744c EX_OBJF0\n')
out=['# FAMILY spec: GLEngine *_Exec / *_ListExec (%d open rows), fork F Dec 20 (gen_exec.py). ctx = GL context: +0x4a10 short (alt A: >= 0x8000 so `-1 < (short)` fails -> state OK path; alt B: 0..0x7fff), +0x7574 error latch, +0x53e8 list header, +0x4de0/+0x4df8 hook, objfill block at +0x5000. Args typed from decompiled parameter names (pointer-like -> CX_DATA). RUN WITHOUT FNFUZZ_LISTCTX. NOT emulator-verified.'%len(rows),'type EX_O5430 0x40 share\n  ptr 0x20 EX_OBJ360\ntype EX_OBJ4E0 0x4e0 share\n  randfill 0 0x4e0 0x40\ntype EX_OBJ360 0x360 share\n  randfill 0 0x360 0x40\ntype EX_OBJ660 0x660 share\n  randfill 0 0x660 0x40\ntype EX_OBJ240 0x240 share\n  randfill 0 0x240 0x40\ntype EX_OBJF0 0xf0 share\n  randfill 0 0xf0 0x40\ntype EX_RINF 0x120 share\n  u32 0x44 1 3\n  u8 0x79 0 1\n  randfill 0x80 0x40 0x40000000\ntype EX_SHP 0x8040\n  u8 0x8024 0 1\ntype CX_DATA 0x100\n  randfill 0 0x100 0x40000000\ntype CX_NAMES 0x40\n'+''.join('  pick 0x%x 0 1 2 5\n'%o for o in range(0,0x40,4))]
shared,_,rest=base.partition('type EX_CTXA ')
rest='type EX_CTXA '+rest
out.append(shared)
for a,tag in (('0x8000 0xffff','A'),('0 0x7fff','B')): out.append(rest.replace('EX_CTXA','@@A@@').replace('EX_CTXB','@@B@@').replace('@@A@@','EX_CTX%sa'%tag).replace('@@B@@','EX_CTX%sb'%tag).replace('{A410}',a))
DLINES='  u8 0x4691 1 1\n  u8 0x4664 0 1\n  pick 0x310 0 0x80000000 1\n  pick 0x31c 0 0x15555 0x800000 0x17000000\n  pick 0x50ac 0 1\n  u8 0x2e54 0 1\n  u8 0x3094 0 1\n'   # state-machine ctx (dirty-word walk after the 0x4691 gate): Begin/Accum/Clear/CopyPixels/RasterPos/Readpixels class
if os.environ.get('EXEC_STATE_ALT'): out.append(rest.replace('EX_CTXA','@@A@@').replace('EX_CTXB','@@B@@').replace('@@A@@','EX_CTXDa').replace('@@B@@','EX_CTXDb').replace('{A410}','0x8000 0xffff').replace('type EX_CTXDa 0x5600\n','type EX_CTXDa 0x5600\n'+DLINES))
tsv=[]; nfound=0
for n,c in sorted(rows.items()):
    ps,ty=decl.get(n,([],{})); nfound+=bool(ps)
    if not ps: ps=['ctx','a','b']
    NAMEP=re.compile(r'^(programs|queries|ids|fences|names|buffers|textures|framebuffers|renderbuffers|objects|lists|arrays|pipelines|shaders|handles)$')
    CNT=re.compile(r'^(n|count|num|number|size|length|range|n[A-Z]\w*)$')
    ncs=max([len(consts(n,p,16)) for p in ps[1:]]+[0])
    _sm=bool(os.environ.get('EXEC_STATE_ALT')) and '0x4691' in ((BODY.get(n) or ('','',''))[2])   # tried Dec 20 09:55: did not improve emu coverage (RasterPos/Begin/Accum), off by default
    for alt in (('AB' if ncs<=7 else 'ABC')+('D' if _sm else '')):
        out.append('func %s\n  arg 0 ptr EX_CTX%sa'%(n,'A' if alt=='C' else alt))
        for i,p in enumerate(ps[1:],1):
            d=ty.get(p,'')
            fp=bool(re.match(r'\s*(double|float)\b',d))
            if fp: continue
            if '*' in d and NAMEP.match(p): out.append('  arg %d ptr CX_NAMES'%i)
            elif '*' in d or PTR.search(p) or PTRN.match(p) or (p in('v1','v2') and re.match(r'_glRect[dfis]v_',n)):
                out.append('  arg %d ptr %s'%(i,'CX_NAMES' if NAMEP.match(p) else 'CX_DATA'))
            else:
                cs=consts(n,p,16)
                if alt=='C': cs=cs[7:14]
                else: cs=cs[:7]
                vals=([0]+cs) if cs else [0,1,2,3,4,0x1700,0x1701]
                if CNT.match(p) and alt!='C': vals=[0,1,2,0xffffffff]+cs[:4]
                out.append('  arg %d pick %s'%(i,' '.join(hex(v) if v>9 else str(v) for v in dict.fromkeys(vals))))
    tsv.append('\t'.join([n,c[2],str(len(ps)),'decl' if n in decl else 'nodecl',c[5]]))
open(OUTP+'.spec','w').write('\n'.join(out)+'\n'); open(OUTP+'.rows.tsv','w').write('#name\tstock_addr\tnparams\tsrc\tstate\n'+'\n'.join(tsv)+'\n')
print(len(rows),'rows;',nfound,'with a decompiled declaration')

import re as _re
parts=_re.split(r'(?m)^(?=func )',open(OUTP+'.spec').read()); hdr=parts[0]; byn={}
for p in parts[1:]: byn.setdefault(p.split()[1],[]).append(p)
names=sorted(byn); CH=128
for f in glob.glob(OUTP+'_*.spec'): os.remove(f)
with open(OUTP+'.chunks.tsv','w') as o:
    for i,n in enumerate(names): o.write('%02d\t%s\n'%(i//CH,n))
for i in range(0,len(names),CH): open(OUTP+'_%02d.spec'%(i//CH),'w').write(hdr+''.join(''.join(byn[n]) for n in names[i:i+CH]))
os.remove(OUTP+'.spec')
