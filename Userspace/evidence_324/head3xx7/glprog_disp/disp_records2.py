#!/usr/bin/env python3
"""disp_records2.py OLD.dis NEW.dis NM_OLD NM_NEW IMG_OLD IMG_NEW CHANGED.tsv OUT.tsv [--perturb FUNC:NEWADDR_HEX:DELTA] [--perturb-slot FUNC:NEWADDR_HEX:DELTA]
Flow-sensitive (CFG fixpoint) base resolution. No rescue: a word whose two EAs both resolve and differ is EA-DIFF whatever the base register's definitions.
Classes: EXACT-EA-EQUAL (CFG-resolved, same symbol+offset), UNIQUE-DEF-EA-EQUAL (block not reached by the direct CFG - indirect-branch targets - but the base register has exactly one definition, a constant, in the function), EA-DIFF, UNRESOLVED, BRANCH-REL-EQUAL, BRANCH-DIFF, IMM-SAME-VALUE (raw words identical), OTHER.
--perturb alters the displacement of one new-image instruction; --perturb-slot alters the constant loaded by the instruction that defines the base register for that word (slot/base perturbation)."""
import sys,re,collections
sys.path.insert(0,sys.path[0])
import disp_resolve as D, cfg_resolve as C, macho_read as M
args=[x for x in sys.argv[1:]]
pert=pslot=None
for fl in('--perturb','--perturb-slot'):
    if fl in args:
        i=args.index(fl);f,ad,dl=args[i+1].split(':');v=(f,int(ad,16),int(dl,0))
        if fl=='--perturb': pert=v
        else: pslot=v
        del args[i:i+2]
od,nd,nmo_p,nmn_p,io_p,in_p,chg,out=args
nmo=D.load_nm(nmo_p);nmn=D.load_nm(nmn_p);so=[x[0] for x in nmo];sn=[x[0] for x in nmn]
NO={x[1]:x[0] for x in nmo};NN={x[1]:x[0] for x in nmn}
fo=D.fnlist(od);fn=D.fnlist(nd);io=M.load(io_p);im=M.load(in_p)
names=[l.split('\t')[0] for l in open(chg) if '\tdisplacement-only\t' in l]
def word(img,ad):
    w=M.rd(img,ad,4); return w.hex() if w else '?'
def val(t,N):
    t=t.strip()
    if t in N: return N[t]
    try: return int(t,0)
    except: return None
def pic(ins):
    for a_,m_,o_ in ins:
        if m_=='bcl': return a_
MEM=('lwz','lbz','lhz','lha','stw','stb','sth','lfs','lfd','stfs','stfd','lwzu','stwu','lmw','stmw')
def ea_of(ins,states,names_,a,mn,op):
    """-> (disp_text, base_reg, ea or None, how)"""
    o=[x.strip() for x in op.split(',')]
    if mn in MEM and len(o)>1: m=re.match(r'(.+)\((r\d+)\)$',o[1])
    elif mn=='addi' and len(o)==3 and o[1]!='0': m=re.match(r'(.+)',o[2]); m=(None if not m else type('M',(),{'group':lambda s,i,_o=o:[None,_o[2],_o[1]][i]})())
    else: return None
    if not m: return None
    dtxt,rg=m.group(1),m.group(2)
    try: d=D.sx(D.num(dtxt))
    except Exception: return (dtxt,rg,None,'bad-disp')
    st=states.get(a)
    if st is not None and rg in st[0]: return (dtxt,rg,(st[0][rg]+d)&0xffffffff,'jt-seeded' if a in states['_seeded'] else 'cfg')
    return (dtxt,rg,None,'cfg-unresolved' if st is not None else 'cfg-unreached')
def uniq_def(ins,rg,states):
    vals=set(); n=0
    for a,mn,op in ins:
        o=[x.strip() for x in op.split(',')] if op else []
        if o and o[0]==rg and not mn.startswith(('st','cmp','b','mt')) and mn not in('stmw',):
            n+=1; st=states.get(a) if a!='_seeded' else None
            if mn=='addis' and o[1] in(st[0] if st else {}) : vals.add((st[0][o[1]]+(D.num(o[2])<<16))&0xffffffff)
            elif mn=='addis' and st is None: vals.add(None)
            else: vals.add(None)
    return (list(vals)[0] if len(vals)==1 and None not in vals else None, n)
rows=[];Cn=collections.Counter()
for f in names:
    A=list(fo[f]);B=list(fn[f])
    if pert and pert[0]==f:
        B=[(p,m,re.sub(r'(?<![\w])(0x[0-9a-f]+)\(',lambda mm:hex(int(mm.group(1),16)+pert[2])+'(',o,count=1) if p==pert[1] else o) for p,m,o in B]
    if pslot and pslot[0]==f:
        # find the (textually nearest preceding) addis/li/lis defining the base register used at pslot[1], bump its immediate
        k=[i for i,x in enumerate(B) if x[0]==pslot[1]][0]
        rg=re.search(r'\((r\d+)\)',B[k][2]) or re.search(r',(r\d+),',B[k][2])
        rg=rg.group(1)
        for j in range(k-1,-1,-1):
            p,m,o=B[j]
            if o.split(',')[0]==rg and m=='addis':
                oo=o.split(',');oo[2]=hex(D.num(oo[2])+pslot[2]);B[j]=(p,m,','.join(oo));break
    if len(A)!=len(B): rows.append((f,'','','','','','','','','','','LENGTH-DIFF','')); Cn['LENGTH-DIFF']+=1; continue
    D.NAMES.clear();D.NAMES.update(NO);SA=C.solve(A)
    D.NAMES.clear();D.NAMES.update(NN);SB=C.solve(B)
    pd=pic(A)-pic(B)
    for (p,m,o),(q,m2,o2) in zip(A,B):
        if m==m2 and o==o2: continue
        eao=ean=so_=sn_='';cls=''
        if m.startswith('b') and m not in('bctr','bctrl'):
            try: cls='BRANCH-REL-EQUAL' if int(o.split(',')[-1],0)-p==int(o2.split(',')[-1],0)-q else 'BRANCH-DIFF'
            except: cls='BRANCH-DIFF'
        elif word(io,p)==word(im,q):
            cls='IMM-SAME-VALUE'   # identical raw instruction word although the printed symbol/number differs: the encoded constant is the same bits in both images (a relocated address would change when its target moves)
        else:
            D.NAMES.clear();D.NAMES.update(NO);ra=ea_of(A,SA,NO,p,m,o)
            D.NAMES.clear();D.NAMES.update(NN);rb=ea_of(B,SB,NN,q,m2,o2)
            if ra and rb:
                ea1,ea2=ra[2],rb[2];how=ra[3]+'/'+rb[3]
                if ea1 is None or ea2 is None:
                    # unique-definition fallback only if BOTH sides have no CFG state (indirect-branch target) and a single constant def
                    u1,n1=uniq_def(A,ra[1],SA);u2,n2=uniq_def(B,rb[1],SB)
                    if u1 is not None and u2 is not None and n1==1 and n2==1:
                        try:
                            ea1=(u1+D.sx(D.num(ra[0])))&0xffffffff; ea2=(u2+D.sx(D.num(rb[0])))&0xffffffff; how='unique-def'
                        except Exception: pass
                if ea1 is None or ea2 is None: cls='UNRESOLVED'
                else:
                    eao,ean=ea1,ea2
                    x=D.symoff(nmo,so,ea1);y=D.symoff(nmn,sn,ea2);so_='%s+%d'%x;sn_='%s+%d'%y
                    cls=('UNIQUE-DEF-EA-EQUAL' if how=='unique-def' else 'JT-SEEDED-EA-EQUAL' if 'jt-seeded' in how else 'EXACT-EA-EQUAL') if x==y and ea1==ea2 else 'EA-DIFF'
            else:
                va=val(o.split(',')[-1],NO);vb=val(o2.split(',')[-1],NN)
                cls='IMM-SAME-VALUE' if o.split(',')[:-1]==o2.split(',')[:-1] and va is not None and va==vb and word(io,p)==word(im,q) else 'OTHER'
        Cn[cls]+=1
        rows.append((f,hex(p),hex(q),m+' '+o,m2+' '+o2,word(io,p),word(im,q),'' if eao=='' else hex(eao),'' if ean=='' else hex(ean),so_,sn_,cls,hex(pd)))
with open(out,'w') as fh:
    fh.write('function\told_addr\tnew_addr\told_insn\tnew_insn\told_word\tnew_word\told_EA\tnew_EA\told_sym+off\tnew_sym+off\tclass\tpic_delta(old-new)\n')
    for r in rows: fh.write('\t'.join(str(x) for x in r)+'\n')
bad=sum(v for k,v in Cn.items() if k in('EA-DIFF','UNRESOLVED','BRANCH-DIFF','OTHER','LENGTH-DIFF'))
print(dict(Cn)); print('RESULT','FAIL' if bad else 'PASS',bad,'bad of',sum(Cn.values()),'differing words')
sys.exit(1 if bad else 0)
