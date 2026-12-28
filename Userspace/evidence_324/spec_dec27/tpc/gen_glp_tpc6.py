#!/usr/bin/env python3
"""gen_glp_tpc2.py (Fork G, Dec 27): TParseContext family spec v2 from H's j241 first-fault table. Object model read from the glprog corpus source:
 this+4 = symbol table (vector of levels: [0]=begin,[1]=end), this+8 = TInfoSinkBase* ([0]=COW char data (rep header 12 bytes before), [4]=flags), args typed from the decompiled prototypes.
 Pointer args are GP_OBJ (vtable at +0 with callable slots), char* args are literal strings, ints small picks.  Global pool allocator: gset SRD_a7b7ba1c &NCTD (as F's solver specs)."""
import re,glob,os,sys
SRC=os.environ.get('GEN_SRC',os.path.expanduser('~/g5logs/g181/wt_fix/Userspace/libGLProgrammability/ppc'))
ROWS=[l.split()[0] for l in open(sys.argv[1])] if len(sys.argv)>1 else None
decl={}
for f in sorted(glob.glob(SRC+'/part_*.c')):
    t=open(f,errors='replace').read()
    for m in re.finditer(r'^(?:int|void|bool|undefined4|uint|char \*)\s+(TParseContext__\w+)\(([^)\n]*)\)\s*\n((?:  [^\n]*;\n)*)\{',t,re.M):
        ps=[p.strip() for p in m.group(2).split(',') if p.strip()]
        ty={}
        for d in m.group(3).split(';\n'):
            d=d.strip()
            mm=re.match(r'(.*?)(\w+)$',d)
            if mm: ty[mm.group(2)]=mm.group(1).strip()
        decl.setdefault(m.group(1),(ps,ty))
vt=''.join('  fnqp 0x%x %d GP_OBJ 70\n'%(o,(o//4)%16) for o in range(0,0x100,4))
T='''# FAMILY spec v6 (v4 + `_cpp` modelled through the existing FNFUZZ_DATA symbol `_cpp` (data_glp2_b7.tsv names both images' _cpp); two-level object so findFunction's **_cpp+0x158 read is valid; v5's SRD_a7b7b014 line was WRONG: bogus rebuilt address, poked stock a7b7b014 only)
# FAMILY spec v4 base (v3 + rb-tree/symbol-table/string/vcall-pointer models from j256 fault table): libGLProgrammability TParseContext__* — fork G Dec 27, from H j241 first faults (REPAIR). See spec_dec27/tpc_j241/README.md
type NCPAGE 0x800
type NCPOOL 0x40 share
  set 0x4 0x800
  set 0xc 0x7
  set 0x14 0x10
  ptr 0x1c NCPAGE
type NCTD 0x10
  ptr 0x0 NCPOOL
gset SRD_a7b7ba1c &NCTD
type CPPB 0x400
  set 0x158 0
type CPPA 0x400
  ptr 0x0 CPPB
  set 0x158 0
gset _cpp &CPPA
type GP_VT 0x100 share
'''+vt+'''type GP_OBJ 0x200 share
  ptr 0x0 GP_VT
  randfill 0x4 0x1fc 8
type GP_CHARS 0x80 share
  set 0x0 0
  set 0x4 0x40
  set 0x8 1
type GP_SINK 0x40 share
  ptr 0x0 GP_CHARS 100 0xc
  pick 0x4 0 2 4 6
type GP_REP 0x40 share
  set 0x0 4
  set 0x4 8
  set 0x8 1
  istr 0xc abcd
type GP_STRREF 0x20 share
  ptr 0x0 NCPOOL
  ptr 0x4 GP_REP 100 0xc
type GP_NODE 0x40 share
  set 0x0 0
  ptr 0x4 GP_HDR
  set 0x8 0
  set 0xc 0
  ptr 0x14 GP_REP 100 0xc
  ptr 0x18 GP_OBJ
type GP_HDR 0x40 share
  set 0x0 0
  ptr 0x4 GP_NODE 50
  self 0x8 0
  self 0xc 0
type GP_VEC 0x20 share
  set 0x0 0
  set 0x4 0
  set 0x8 0
type GP_PT 0x40 share
  ptr 0x0 GP_OBJ
  ptr 0x4 GP_OBJ
  ptr 0x8 GP_OBJ
  ptr 0xc GP_OBJ
type GP_LEVEL 0x40 share
  ptr 0x4 GP_HDR
type GP_LEVELS 0x40 share
  ptr 0x0 GP_LEVEL
  ptr 0x4 GP_LEVEL
  ptr 0x8 GP_LEVEL
type GP_SYMTAB 0x20 share
  ptr 0x0 GP_LEVELS
  ptr 0x4 GP_LEVELS 100 0xc
type GP_PC 0x100
  ptr 0x4 GP_SYMTAB
  ptr 0x8 GP_SINK
  ptr 0x14 GP_OBJ
  ptr 0x18 GP_OBJ
  ptr 0x30 GP_OBJ
  ptr 0x34 GP_HDR
'''
out=[T]; n=0
for name in sorted(decl):
    if ROWS and name not in ROWS: continue
    ps,ty=decl[name]; out.append('func %s'%name); n+=1
    for i,p in enumerate(ps):
        t=ty.get(p,'')
        if i==0: out.append('  arg 0 ptr GP_PC')
        elif 'char *' in t and 'unsigned' not in t and '*' in t: out.append('  arg %d str glsl_x'%i)
        elif p in ('text','identifier'): out.append('  arg %d ptr GP_STRREF'%i)
        elif p=='ptUserDef': out.append('  arg %d ptr GP_VEC'%i)
        elif p in ('publicType',): out.append('  arg %d ptr GP_PT'%i)
        elif '*' in t: out.append('  arg %d ptr GP_OBJ'%i)
        else: out.append('  arg %d pick 0 1 2 3 4 0x1700'%i)
open('fam_glp_TParseContext_v6.spec','w').write('\n'.join(out)+'\n'); print(n,'funcs')
