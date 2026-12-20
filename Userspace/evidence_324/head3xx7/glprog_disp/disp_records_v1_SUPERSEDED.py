#!/usr/bin/env python3
"""disp_records.py OLD.dis NEW.dis NM_OLD NM_NEW IMG_OLD IMG_NEW CHANGED.tsv OUT.tsv [--perturb FUNC:NEWADDR_HEX:DELTA]
One record per differing instruction word of every 'displacement-only' function in CHANGED.tsv; prints a PASS/FAIL summary (FAIL = any word classed DIFF/UNRESOLVED/BRANCH-DIFF/OTHER)."""
import sys,re,collections
sys.path.insert(0,sys.path[0])
import disp_resolve as D, macho_read as M
a=sys.argv[1:9]; pert=None
if '--perturb' in sys.argv:
    f,ad,dl=sys.argv[sys.argv.index('--perturb')+1].split(':'); pert=(f,int(ad,16),int(dl,0))
od,nd,nmo_p,nmn_p,io_p,in_p,chg,out=a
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
rows=[];C=collections.Counter()
for f in names:
    A=fo[f];B=fn[f]
    if pert and pert[0]==f:
        B=[(p,m,re.sub(r'(?<![\w])(0x[0-9a-f]+)\(',lambda mm:hex(int(mm.group(1),16)+pert[2])+'(',o,count=1) if p==pert[1] else o) for p,m,o in B]
    if len(A)!=len(B): rows.append((f,'','','','','','','','','','','LENGTH-DIFF','')); C['LENGTH-DIFF']+=1; continue
    D.NAMES.clear();D.NAMES.update(NO);ea=D.run(A);DO=D.LAST_DEFS
    D.NAMES.clear();D.NAMES.update(NN);eb=D.run(B);DN=D.LAST_DEFS
    evo={e[0]:e for e in ea};evn={e[0]:e for e in eb}
    pd=pic(A)-pic(B)
    for (p,m,o),(q,m2,o2) in zip(A,B):
        if m==m2 and o==o2: continue
        eo=evo.get(p);en=evn.get(q);cls='';eao=ean=so_=sn_=''
        if m.startswith('b') and m not in('bctr','bctrl'):
            try: cls='BRANCH-REL-EQUAL' if int(o.split(',')[-1],0)-p==int(o2.split(',')[-1],0)-q else 'BRANCH-DIFF'
            except: cls='BRANCH-DIFF'
        elif eo and en:
            eao,ean=eo[3],en[3]
            if eao is not None and ean is not None:
                x=D.symoff(nmo,so,eao);y=D.symoff(nmn,sn,ean);so_='%s+%d'%x;sn_='%s+%d'%y
                cls='EXACT-EA-EQUAL' if x==y else 'EA-DIFF'
                if x!=y:
                    # base register ambiguity (several definitions): textual defs identical?
                    rg=re.search(r'\((r\d+)\)',eo[2]).group(1)
                    ok=len(DO.get(rg,()))>1 and len(DN.get(rg,()))>1   # only a base register with several definitions is ambiguous; a unique-definition base must resolve exactly
                    for (p1,m1,o1),(q1,m3,o3) in zip(A,B):
                        if o1.split(',')[0]==rg and not m1.startswith(('st','cmp','b')):
                            if m1!=m3: ok=False
                            elif o1!=o3:
                                try:
                                    if val(o1.split(',')[-1],NO)!=val(o3.split(',')[-1],NN) and abs(val(o1.split(',')[-1],NO)-val(o3.split(',')[-1],NN))!=abs(pd): ok=False
                                except Exception: ok=False
                    if ok: cls='AMBIGUOUS-BASE-DEFS-IDENTICAL'
            else:
                try:
                    d1=D.num(re.match(r'([^(]+)',eo[2]).group(1));d2=D.num(re.match(r'([^(]+)',en[2]).group(1))
                    cls='PIC-SHIFT' if d2-d1==pd else 'UNRESOLVED'
                except Exception: cls='UNRESOLVED'
        else:
            va=val(o.split(',')[-1],NO);vb=val(o2.split(',')[-1],NN)
            cls='IMM-SAME-VALUE' if o.split(',')[:-1]==o2.split(',')[:-1] and va is not None and va==vb else 'OTHER'
        C[cls]+=1
        rows.append((f,hex(p),hex(q),m+' '+o,m2+' '+o2,word(io,p),word(im,q),'' if eao in('',None) else hex(eao),'' if ean in('',None) else hex(ean),so_,sn_,cls,hex(pd)))
with open(out,'w') as fh:
    fh.write('function\told_addr\tnew_addr\told_insn\tnew_insn\told_word\tnew_word\told_EA\tnew_EA\told_sym+off\tnew_sym+off\tclass\tpic_delta(old-new)\n')
    for r in rows: fh.write('\t'.join(str(x) for x in r)+'\n')
bad=sum(v for k,v in C.items() if k in('EA-DIFF','UNRESOLVED','BRANCH-DIFF','OTHER','LENGTH-DIFF'))
print(dict(C)); print('RESULT','FAIL' if bad else 'PASS',bad,'bad of',sum(C.values()),'differing words')
sys.exit(1 if bad else 0)
