#!/usr/bin/env python3
"""gen_gld_ir.py CLASS (fork F, Dec 20): ONE graph spec for all open GLDriver rows named CLASS__* (IRInst, Inst, ...). Object model = the IRInst/Compiler graph of fr_valuekey_simplify.spec + fr_regalloc_emitspillstore_gcall.spec: IRInst (+0 vtable slots 0x14 operand count, 0x40, 0x50, 0x74; +0x14 flags; +0x88 opcode info (+8 opcode); +0x8c.. operand records stride 0x18 {+0 vreg, +4 source inst, +0xc kind, +0x10 lanes}; +0x98/0x9c/0x94; +0x158 block), VReg, Compiler (+0x30c target (vtable slot 0x16c -> opcode table), +0x374/+0x378 arenas, +0x6c4 program). Params mapped by decompiled NAME. gcall Compiler__initStaticLocals first. Prints nothing; writes fam_gld_<class>.spec + .rows.tsv."""
import os,re,sys,glob
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import famlib
GD=famlib.load(os.path.expanduser('~/wt_perf_p2/Userspace/ATIRadeonX1000GLDriver/ppc'))
PCAND=re.compile(r'(out|Out|ptr|Ptr|vec|Vec|array|Array|table|Table|buf|Buf|record|Record|key|Key|node|Node|info|Info)$|^(out|dst|src|data|result|ref)')
C=sys.argv[1]; W=os.path.expanduser('~/wt_perf_p2/Userspace')
decl={}
for f in sorted(glob.glob(W+'/ATIRadeonX1000GLDriver/ppc/part_*.c')):
    t=open(f,errors='replace').read()
    for m in re.finditer(r'^[^\n(]*\b(\w+__\w+)\(([^)\n]*)\)\s*\n((?:  [^\n]*;\n)*)',t,re.M):
        ps=[p.strip() for p in m.group(2).split(',') if p.strip()]
        ty={}
        for d in m.group(3).split(';\n'):
            d=d.strip().replace('*',' * ')
            mm=re.match(r'(.*?)(\w+)$',d)
            if mm: ty[mm.group(2)]=d
        decl.setdefault(m.group(1),(ps,ty))
rows=[]
for l in open(os.path.expanduser('~/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv')):
    c=l.rstrip('\n').split('\t')
    if c[0]=='GLDriver' and c[5] in('NOT-ESTABLISHED','NO-EVIDENCE') and c[1].startswith(C+'__'): rows.append(c)
T='''type FM_ARENA 0x4000 share
  self 0x8 0x100
  self 0x10 0x3f00
type FM_OPCT 0x400 share
  pick 0x0 0 4
  pick 0x38 0 4
  pick 0x70 0 4
  pick 0xa8 0 4
  pick 0xe0 0 4
type FM_TVT 0x400 share
  fnqp 0x16c 3 FM_OPCT
type FM_TARGET 0x80 share
  ptr 0x0 FM_TVT
  pick 0x2c 1 100
type FM_PROG 0x4000 share
  ptr 0x8 FM_COMP
  ptr 0x384 FM_BLKA
  ptr 0x388 FM_BLKB
  ptr 0x394 FM_PDATA 50
  ptr 0x398 FM_PDATA 50
  ptr 0x3bc FM_BITSET
  pick 0xa8 0 1 100
  set 0x3a0 0
  pick 0x3ac 0
type FM_COMP 0x800 share
  ptr 0x3f0 FM_PSET
  ptr 0x3f4 FM_PSET
  ptr 0x3e0 FM_HTAB
  ptr 0x3e4 FM_HTAB
  ptr 0x3e8 FM_HTAB
  ptr 0x3d8 FM_VECT
  ptr 0x30c FM_TARGET
  ptr 0x374 FM_ARENA
  ptr 0x378 FM_ARENA
  ptr 0x6c4 FM_PROG
  pick 0x658 5 100
type FM_OPINFO 0x40 share
  pick 0x8 0 1 2 0x31 0xfb 0x1f
  ptr 0xc FM_COMP
type FM_VT 0x400 share
  fnq 0x14 1 1 2 3
  fnq 0x40 4 0 1
  fnq 0x50 2 0 1
  fnq 0x74 3 0 1
  fnq 0x0 2 0 1
  fnq 0x4 2 0 1
  fnq 0x8 2 0 1
  fnq 0xc 2 0 1
  fnq 0x10 2 0 1
  fnq 0x18 2 0 1
  fnq 0x1c 2 0 1
  fnq 0x20 2 0 1
  fnq 0x24 2 0 1
  fnq 0x28 2 0 1
  fnq 0x2c 2 0 1
  fnq 0x30 2 0 1
  fnq 0x34 2 0 1
  fnq 0x38 2 0 1
  fnq 0x3c 2 0 1
  fnq 0x44 2 0 1
  fnq 0x48 2 0 1
  fnq 0x4c 2 0 1
  fnq 0x54 2 0 1
  fnq 0x58 2 0 1
  fnq 0x5c 2 0 1
  fnq 0x60 2 0 1
  fnq 0x64 2 0 1
  fnq 0x68 2 0 1
  fnq 0x6c 2 0 1
  fnq 0x70 2 0 1
  fnq 0x78 2 0 1
  fnq 0x7c 2 0 1
  fnq 0x80 2 0 1
  fnq 0x84 2 0 1
  fnq 0x88 2 0 1
  fnq 0x8c 2 0 1
  fnq 0x90 2 0 1
  fnq 0x94 2 0 1
  fnq 0x98 2 0 1
  fnq 0x9c 2 0 1
  fnq 0xa0 2 0 1
  fnq 0xa4 2 0 1
  fnq 0xa8 2 0 1
  fnq 0xac 2 0 1
  fnq 0xb0 2 0 1
  fnq 0xb4 2 0 1
  fnq 0xb8 2 0 1
  fnq 0xbc 2 0 1
  fnq 0xc0 2 0 1
  fnq 0xc4 2 0 1
  fnq 0xc8 2 0 1
  fnq 0xcc 2 0 1
  fnq 0xd0 2 0 1
  fnq 0xd4 2 0 1
  fnq 0xd8 2 0 1
  fnq 0xdc 2 0 1
  fnq 0xe0 2 0 1
  fnq 0xe4 2 0 1
  fnq 0xe8 2 0 1
  fnq 0xec 2 0 1
  fnq 0xf0 2 0 1
  fnq 0xf4 2 0 1
  fnq 0xf8 2 0 1
  fnq 0xfc 2 0 1
  fnq 0x100 2 0 1
  fnq 0x104 2 0 1
  fnq 0x108 2 0 1
  fnq 0x10c 2 0 1
  fnq 0x110 2 0 1
  fnq 0x114 2 0 1
  fnq 0x118 2 0 1
  fnq 0x11c 2 0 1
  fnq 0x120 2 0 1
  fnq 0x124 2 0 1
  fnq 0x128 2 0 1
  fnq 0x12c 2 0 1
  fnq 0x130 2 0 1
  fnq 0x134 2 0 1
  fnq 0x138 2 0 1
  fnq 0x13c 2 0 1
  fnq 0x140 2 0 1
  fnq 0x144 2 0 1
  fnq 0x148 2 0 1
  fnq 0x14c 2 0 1
  fnq 0x150 2 0 1
  fnq 0x154 2 0 1
  fnq 0x158 2 0 1
  fnq 0x15c 2 0 1
  fnq 0x160 2 0 1
  fnq 0x164 2 0 1
  fnq 0x168 2 0 1
  fnq 0x16c 2 0 1
  fnq 0x170 2 0 1
  fnq 0x174 2 0 1
  fnq 0x178 2 0 1
  fnq 0x17c 2 0 1
  fnq 0x180 2 0 1
  fnq 0x184 2 0 1
  fnq 0x188 2 0 1
  fnq 0x18c 2 0 1
  fnq 0x190 2 0 1
  fnq 0x194 2 0 1
  fnq 0x198 2 0 1
  fnq 0x19c 2 0 1
  fnq 0x1a0 2 0 1
  fnq 0x1a4 2 0 1
  fnq 0x1a8 2 0 1
  fnq 0x1ac 2 0 1
  fnq 0x1b0 2 0 1
  fnq 0x1b4 2 0 1
  fnq 0x1b8 2 0 1
  fnq 0x1bc 2 0 1
  fnq 0x1c0 2 0 1
  fnq 0x1c4 2 0 1
  fnq 0x1c8 2 0 1
  fnq 0x1cc 2 0 1
  fnq 0x1d0 2 0 1
  fnq 0x1d4 2 0 1
  fnq 0x1d8 2 0 1
  fnq 0x1dc 2 0 1
  fnq 0x1e0 2 0 1
  fnq 0x1e4 2 0 1
  fnq 0x1e8 2 0 1
  fnq 0x1ec 2 0 1
  fnq 0x1f0 2 0 1
  fnq 0x1f4 2 0 1
  fnq 0x1f8 2 0 1
  fnq 0x1fc 2 0 1
type FM_BUF 0x40
  objfill 0 0x40
type FM_VEC 0x40
  set 0x0 4
  set 0x4 2
  ptr 0x8 FM_VDATA
type FM_VDATA 0x40
  ptr 0x0 FM_LEAF0
  ptr 0x4 FM_LEAF0
type FM_VREG 0x200
  ptr 0x2c FM_VEC
  ptr 0xb0 FM_LEAF
  pick 0x98 0 3 5
  pick 0x178 0 0xffffffff
type FM_LEAF0 0x100
  ptr 0x0 FM_VT
  ptr 0x88 FM_OPINFO
  set 0x14 0
type FM_LEAF 0x100
  ptr 0x0 FM_VT
  ptr 0x88 FM_OPINFO
  ptr 0x8c FM_VREG 50
  set 0x14 0
type FM_VKEY 0x240
  ptr 0xb0 FM_IRIL
  ptr 0x238 FM_COMP
  pick 0x224 0 0x01010101
  pick 0x228 0 0x01010101 0x01000000
  pick 0x22c 0 0x01010101
  pick 0x230 0 0x01010101
  pick 0xa0 0 1 4
  pick 0xa4 0 1 4
  set 0x170 0xffffffff
  pick 0x168 0 1 2 0xffffffff
  pick 0x16c 0 1 2 0xffffffff
  pick 0x174 0 1 2 0xffffffff
  pick 0x178 0 1 2 0xffffffff
  pick 0x17c 0 1 2 0xffffffff
  pick 0x180 0 1 2 0xffffffff
  pick 0x184 0 1 2 0xffffffff
  pick 0x188 0 1 2 0xffffffff
  pick 0x18c 0 1 2 0xffffffff
  pick 0x190 0 1 2 0xffffffff
  pick 0x194 0 1 2 0xffffffff
  pick 0x198 0 1 2 0xffffffff
  pick 0x19c 0 1 2 0xffffffff
  pick 0x1a0 0 1 2 0xffffffff
  pick 0x1a4 0 1 2 0xffffffff
  u32 0x20 0 3
  u32 0x24 0 3
  u32 0x28 0 3
  u32 0x2c 0 3
type FM_BLKB 0x400
  ptr 0x0 FM_VT
  ptr 0xcc FM_DLN
  ptr 0xf4 FM_VECT
  ptr 0xf8 FM_VECT
type FM_BLKA 0x400
  ptr 0x0 FM_VT
  ptr 0x8 FM_BLKB
  ptr 0xcc FM_DLN
  ptr 0xf4 FM_VECT
  ptr 0xf8 FM_VECT
type FM_VECT 0x20
  set 0x0 0x20
  set 0x4 0
  ptr 0x8 FM_VDAT
type FM_VDAT 0x100
type FM_PSET 0x400
type FM_HTAB 0x40
  set 0x0 1
  ptr 0x8 FM_BKTS
  fnq 0xc 2 0 1
  fnq 0x10 3 0 1
type FM_BKTS 0x10
  ptr 0x0 FM_BKT 60
type FM_BKT 0x20
  set 0x0 4
  u32 0x4 0 2
  ptr 0x8 FM_VDAT
type FM_DLN 0x40
type FM_PDATA 0x100
type FM_BITSET 0x100
  u32 0x0 1 3
  u32 0x4 0 40
type FM_BLOCK 0x400 share
  ptr 0x0 FM_VT
  ptr 0x8 FM_BLKB
  ptr 0xcc FM_DLN
  ptr 0xf4 FM_VECT
  ptr 0xf8 FM_VECT
type FM_IRI 0x1c0
  ptr 0x0 FM_VT
  ptr 0x4 FM_IRIL
  ptr 0x8 FM_IRIL
  pick 0x14 0 2 0x200
  pick 0x84 0
  ptr 0x88 FM_OPINFO
  ptr 0x8c FM_VREG
  ptr 0x90 FM_LEAF 70
  pick 0x94 0 0x3039
  pick 0x98 0 3 5
  pick 0x9c 0 0x01000000 0x01010101 0x00010000
  ptr 0xa4 FM_VREG
  ptr 0xa8 FM_LEAF 70
  ptr 0xbc FM_VREG
  ptr 0xc0 FM_LEAF 70
  ptr 0xd4 FM_VREG
  pick 0xa0 0 2 1 3
  pick 0xb8 0 2 1 3
  pick 0xd0 0 2 1 3
  pick 0x10 0 0x01010101 0x00010101
  ptr 0x158 FM_BLOCK
  set 0x14c 0x77
'''
ptr_names=re.compile(r'^(inst\d?|srcInst|newSource|source|src|use|def|producer|creator|dstInst|other\w*)$')
out=['# FAMILY spec: GLDriver %s__* (%d open rows), fork F Dec 20 (gen_gld_ir.py). Object model in the generator docstring. NOT G5-run; emulator-measured per member in %s.measure.tsv.'%(C,len(rows),'fam_gld_'+C),T]

def arg0type(name,ps,limit):
    """first-param object by the largest field offset the body reads: >= limit means the arg is a bigger object (Compiler / Program), chosen by their signature offsets"""
    b=GD.get(name)
    if not b or not ps: return None
    body=b[2]; p=re.escape(ps[0])
    offs={int(x,16) for x in re.findall(r'\(%s \+ (0x[0-9a-f]+)\)'%p,body)}|{int(x) for x in re.findall(r'\(%s \+ (\d+)\)'%p,body)}
    if not offs or max(offs)<limit: return None
    if offs&{0x30c,0x374,0x378,0x6c4,0x658,0x3f0,0x3f4,0x3f8}: return 'FM_COMP'
    if offs&{0x384,0x388,0x394,0x398,0x3bc,0x37c,0x3a0,0x3ac}: return 'FM_PROG'
    return None
tsv=[]
for c in rows:
    ps,ty=decl.get(c[1],([],{}))
    if not ps: ps=['inst']
    tsv.append('\t'.join([c[1],c[2],c[3],str(len(ps)),','.join(ps),c[5]]))
    for alt in range(1):
        out.append('func %s\n  gcall @IS Compiler__initStaticLocals 0'%c[1])
        for i,p in enumerate(ps):
            ptype=ty.get(p,'')
            fp=bool(re.match(r'\s*(float|double)\b',ptype))
            if fp: continue
            if i==0 and C in('IRInst','Inst','ValueKey') and arg0type(c[1],ps,0x240 if C=='ValueKey' else 0x1c0): out.append('  arg 0 ptr %s'%arg0type(c[1],ps,0x240 if C=='ValueKey' else 0x1c0)); continue
            if c[1]=='IRInst__literalForLane': out.append(['  arg 0 pick 0 1 2 3 4 5 6 7','  arg 1 pick 0 1 2 3','  arg 2 ptr FM_BUF','  arg 3 ptr FM_BUF'][i]); continue
            if i==0 and C in('IRInst','Inst'): out.append('  arg 0 ptr FM_IRI')
            elif i==0 and C=='ValueKey': out.append('  arg 0 ptr FM_VKEY')
            elif i==0 and C=='Block': out.append('  arg 0 ptr FM_BLOCK')
            elif i==0 and C=='Program': out.append('  arg 0 ptr FM_PROG')
            elif i==0 and C in('Compiler','Scheduler'): out.append('  arg 0 ptr FM_COMP')
            elif ptr_names.match(p): out.append('  arg %d ptr FM_IRI'%i)
            elif p in('compiler','compilerCtx','ctx','compilerContext'): out.append('  arg %d ptr FM_COMP'%i)
            elif p=='program': out.append('  arg %d ptr FM_PROG'%i)
            elif p in('ilType','ilRegisterType','interpSlot'): out.append('  arg %d pick 0 1 2 3 4 0x31 0xffffffff'%i)   # table index: keep in the enum range (out-of-range reads layout-dependent memory; G j169)
            elif p in('block','blockPtr'): out.append('  arg %d ptr FM_BLOCK'%i)
            elif re.search(r'(Reg|reg|vreg|operandRef|ref)$',p) and '*' in ptype: out.append('  arg %d ptr FM_VREG'%i)
            elif '*' in ptype or PCAND.search(p) or (c[1] in GD and famlib.deref(GD[c[1]][2],p)): out.append('  arg %d ptr FM_IRI'%i)
            else:
                pk=re.sub(r'\d+$','',p)
                if pk in('lane','laneIndex','laneA','laneB','component','comp'): out.append('  arg %d pick 0 1 2 3'%i)
                elif pk in('operandIndex','sourceIndex','srcIndex','operand','slot'): out.append('  arg %d pick 0 1 2 3'%i)
                elif pk in('valueNumber','valueNum','vn'): out.append('  arg %d pick 1 2 3 0x40'%i)
                elif pk in('negateFlag','negate','flag'): out.append('  arg %d pick 0 1'%i)
                elif pk in('resultScaleCode','scaleCode'): out.append('  arg %d pick 0 1 2 3'%i)
                else: out.append('  arg %d pick 0 1 2 3 4 0x31 0xffffffff'%i)

# light IRInst copy for 3rd+ IRInst args (pool): leaves terminal, no recursion
_m=re.search(r'type FM_IRI 0x1c0\n(?:  .*\n)+',T+'\n')
_l=_m.group(0).replace('type FM_IRI 0x1c0','type FM_IRIL 0x1c0').replace('FM_VREG','FM_VREG0').replace('FM_LEAF','FM_LEAF0').replace('  ptr 0x4 FM_IRIL\n','').replace('  ptr 0x8 FM_IRIL\n','')
T=T+'\ntype FM_VREG0 0x200\n  ptr 0x2c FM_VEC\n  ptr 0xb0 FM_LEAF0\n  pick 0x98 0 3 5\n  pick 0x178 0 0xffffffff\n'+_l
_o=[];_n=0
for _x in out:
    if _x.startswith('func '): _n=0
    if _x.endswith('ptr FM_IRI'):
        _n+=1
        if _n>2: _x=_x+'L'
    _o.append(_x)
out=[out[0],T]+_o[2:]
if C=='Program':   # verified rows that j169 still runs: pin their enum args (G, j169)
    for _n in ('interpSlotOfIlType','laneKindOfIlType','laneKindOfInterpSlot'):
        if 'func Program__%s\n'%_n not in '\n'.join(out)+'\n': out.append('func Program__%s\n  gcall @IS Compiler__initStaticLocals 0\n  arg 0 ptr FM_PROG\n  arg 1 pick 0 1 2 3 4 0x31 0xffffffff'%_n)
open('fam_gld_%s.spec'%C,'w').write('\n'.join(out)+'\n'); open('fam_gld_%s.rows.tsv'%C,'w').write('#name\tstock_addr\tsize\tnparams\tparams\tstate\n'+'\n'.join(tsv)+'\n')
print(C,len(rows),'rows',sum(1 for c in rows if c[1] in decl),'decl')
