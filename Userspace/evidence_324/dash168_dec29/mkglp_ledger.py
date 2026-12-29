import sys,struct
sys.path.insert(0,'/home/sam/g5logs/proof_ledger/wt/Tools/userspace')
import sigdecl, proof_static as ps
S=ps.Img('/home/sam/g5logs/proof_ledger/stock_dir/libGLProgrammability.dylib')
dec=sigdecl.decl_sigs('/home/sam/g5logs/proof_ledger/wt','libGLProgrammability')
rows=[l.rstrip('\n').split('\t') for l in open('/home/sam/g5logs/proof_ledger/h7/dash168/dash168_rows.tsv') if l.startswith('libGLProgrammability')]
from capstone import *
from capstone.ppc import *
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN); md.detail=True
LDST=('lwz','lbz','lhz','lha','stw','stb','sth','lfs','lfd','stfs','stfd','lwzu','stwu','lmw','stmw','lwzx','lbzx','lhzx','lhax','stwx','stbx','sthx','lfsx','lfdx','stfsx','stfdx','lwbrx','lwarx','stwcx.','dcbt','dcbz')
out=open('ledger_glp_typed_i.tsv','w'); out.write('#anchor\t_AddAtom\t97b85cd8\tdb40\n')
info=open('glp_argshape.tsv','w'); info.write('name\tdecl\tpc\tptr_args\twhy\n')
for k,r in enumerate(rows):
    name,sa,sz,ha=r[1],int(r[2],16),int(r[3]),int(r[5],16)
    b=S.m.read(sa,sz)
    ins=list(md.disasm(bytes(b),sa))
    written=set(); ptr=set(); used=set()
    for i in ins:
        m=i.mnemonic; ops=i.op_str
        regs=[]
        import re
        # source reads: any rN appearing
        _o=ops
        if not m.startswith(('st','cmp','b','mt','tw','dcb')) and ',' in _o: _o=_o.split(',',1)[1]
        elif not m.startswith(('st','cmp','b','mt','tw','dcb')): _o=''
        for mm in re.finditer(r'\br(\d+)\b',_o): regs.append(int(mm.group(1)))
        # base register of d(rA) forms
        mb=re.search(r'\((r\d+)\)',ops)
        if mb and m in LDST:
            rb=int(mb.group(1)[1:])
            if 3<=rb<=10 and rb not in written: ptr.add(rb)
        mx=re.match(r'(?:\w+), (r\d+), (r\d+)$',ops) if m.endswith('x') and m in LDST else None
        if mx and m in LDST:
            ra,rb2=int(mx.group(1)[1:]),int(mx.group(2)[1:])
            for q in (ra,rb2):
                if 3<=q<=10 and q not in written: ptr.add(q)   # base or index: conservative -> p only if used as base below
        for q in regs:
            if 3<=q<=10 and q not in written: used.add(q)
        # destination write: first operand for non-store, non-compare, non-branch
        first=ops.split(',')[0].strip()
        if first.startswith('r') and not m.startswith(('st','cmp','b','mt','tw','dcb')):
            written.add(int(first[1:]))
    decl=dec.get(name,'')
    n=max(len(decl), (max(used)-2) if used else 0)
    pc=''.join('p' if (3+j) in ptr else 'i' for j in range(n))
    out.write('%d\t%s\t%x\t%x\t%d\t%s\ti\n'%(43000+k,name,sa,ha,sz,pc or 'i'))
    info.write('%s\t%s\t%s\t%s\t\n'%(name,decl,pc,sorted(ptr)))
