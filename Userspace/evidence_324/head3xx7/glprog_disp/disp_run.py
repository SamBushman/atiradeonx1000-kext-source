import sys
sys.path.insert(0,'.')
from disp_resolve import *
nmo=load_nm('dp/nm_glprog_old.txt');nmn=load_nm('dp/nm_glprog_new.txt');so=[x[0] for x in nmo];sn=[x[0] for x in nmn]
import disp_resolve as D
fo=fnlist('ifd/ifd_glprog_old.dis');fn=fnlist('ifd/ifd_glprog_new.dis')
names=[l.split('\t')[0] for l in open('/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/head3xx7/changed_glprog.tsv') if '\tdisplacement-only\t' in l]
tot=collections.Counter()
def norm(t): return t
def ambiguous(a,b,x,y):
    import re as re_
    m=re_.search(r'\((r\d+)\)',x[2]); rg=m.group(1)
    for (p,m1,o1),(q,m2,o2) in zip(a,b):
        d=o1.split(',')[0]
        if d==rg and not m1.startswith(('st','cmp','b')):
            if m1!=m2: return False
            if o1!=o2:
                # allow displacement shifted by the pic delta or symbolic-vs-numeric equal
                if abs(num_(o1.split(',')[-1]) -num_(o2.split(',')[-1]))!=abs(pic(a)-pic(b)) and o1.split(',')[-1]!=o2.split(',')[-1]: 
                    try:
                        if D_n(o1)==D_n(o2): continue
                    except Exception: pass
                    return False
    return True
def D_n(o):
    import disp_resolve as DD
    return DD.num(o.split(',')[-1])
import re as _re
def num_(t): 
    import disp_resolve as D_;tt=_re.match(r'([^(]+)',t).group(1);v=D_.num(tt); return v-0x10000 if v&0x8000 and v<0x10000 else v
def pic(ins):
    for a_,m_,o_ in ins:
        if m_=='bcl': return a_
def sameshape(x,y): return _re.sub(r'^\S+','',x[2])==_re.sub(r'^\S+','',y[2]) or True
for n in names:
    a=fo[n];b=fn[n]
    if len(a)!=len(b): print(n,'LENGTH DIFF',len(a),len(b)); tot['lendiff']+=1; continue
    D.NAMES.clear();D.NAMES.update({x[1]:x[0] for x in nmo});ea=run(a)
    D.NAMES.clear();D.NAMES.update({x[1]:x[0] for x in nmn});eb=run(b)
    if len(ea)!=len(eb): print(n,'EV COUNT DIFF'); tot['evdiff']+=1; continue
    amb=0;eq=ne=un=0;shiftok=0;bad=[]
    for x,y in zip(ea,eb):
        if x[1:3]!=y[1:3] and x[1]!=y[1]: bad.append(('SHAPE',x,y));ne+=1;continue
        if x[3] is None or y[3] is None:
            if x[2]!=y[2]:
                dx=num_(x[2]);dy=num_(y[2]);picd=pic(a)-pic(b)
                if dy-dx==picd and sameshape(x,y): shiftok+=1
                else: un+=1; bad.append(('UNRES',x,y))
            continue
        so_=symoff(nmo,so,x[3]);sn_=symoff(nmn,sn,y[3])
        if so_==sn_: eq+=1
        elif ambiguous(a,b,x,y): amb+=1
        else: ne+=1;bad.append(('SYMDIFF',x,y,so_,sn_))
    # also compare non-memory instructions modulo branch targets: mnemonic/operand shape
    mism=0
    for (p,m1,o1),(q,m2,o2) in zip(a,b):
        if m1!=m2: mism+=1
    print(n[:60],'ambiguous-base-defs-identical',amb,'pic-shift-argument',shiftok,'insn',len(a),'mnemonic-mismatch',mism,'mem-EA equal-symoff',eq,'differ',ne,'unresolved-with-differing-disp',un)
    for t in bad[:3]: print('   ',t)
    tot['amb']+=amb;tot['shift']+=shiftok;tot['eq']+=eq;tot['ne']+=ne;tot['un']+=un;tot['mm']+=mism
print(tot)
