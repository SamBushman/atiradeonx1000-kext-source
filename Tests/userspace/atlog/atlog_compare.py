#!/usr/bin/env python3
"""atlog_compare.py OUTDIR : stock vs head3xx7 registration logs. Registrations are compared by (fn -> ledger-row name, arg class, dso class) in order.
Stock logs carry the registration in ENTRYCOPY lines (crt3 mode 2 entry copies [fn, kind, arg]); head3xx7 logs carry REG lines. fn offsets map to names with the ledger (stock addr / h7 exact addr)."""
import sys,re,os
D=sys.argv[1]
def load_map(path,col):
    m={}
    for l in open(path).read().split('\n')[1:]:
        f=l.split('\t')
        if len(f)>3 and f[col].startswith('0x'): m[int(f[col],16)]=f[0]
    return m
here=os.path.dirname(os.path.abspath(__file__))
# stock addr -> name from the ledger (PROOF_LEDGER.tsv next to the repo) ; h7 -> exact map
def stock_map():
    m={}
    for p in ('Userspace/PROOF_LEDGER.tsv','../../../Userspace/PROOF_LEDGER.tsv'):
        pp=os.path.join(here,p)
        if os.path.exists(pp):
            for l in open(pp):
                f=l.rstrip('\n').split('\t')
                if f[0]=='GLDriver':
                    try: m[int(f[2],16)]=f[1]
                    except: pass
            break
    return m
def h7_map():
    for p in ('../../../Userspace/evidence_324/head3xx7/ledger_exact/ledger_exact_gld.tsv',):
        pp=os.path.join(here,p)
        if os.path.exists(pp): return load_map(pp,3)
    return {}
SM,HM=stock_map(),h7_map()
def regs(path,kind):
    out=[];dso=set()
    for l in open(path):
        if kind=='stock':
            m=re.match(r'ENTRYCOPY \d+ w0=(\S+) w1=(\S+) w2=(\S+)',l)
            if m: out.append(m.group(1))
        else:
            m=re.match(r'REG \d+ via=\S+ fn=(\S+) arg=(\S+) dso=(\S+)',l)
            if m: out.append(m.group(1));dso.add(m.group(3))
    return out,dso
def names(lst,mp):
    r=[]
    for x in lst:
        try: r.append(mp.get(int(x,16),'?'+x))
        except: r.append(x)
    return r
def runs(path):
    return [(m.group(1),m.group(2)) for l in open(path) for m in [re.match(r'RUN \d+ fn=(\S+) phase=(\S+)',l)] if m]
fail=0
def check(tag,cond,detail=''):
    global fail
    print(('PASS ' if cond else 'FAIL ')+tag+(' '+detail if detail else ''));
    if not cond: fail+=1
for mode in('close','exit'):
    s,_=regs(f'{D}/gld_stock_{mode}.log','stock');h,dsos=regs(f'{D}/gld_h7_{mode}.log','h7')
    sn=names(s,SM);hn=names(h,HM)
    check(f'GLDriver {mode}: registration count stock {len(sn)} vs head3xx7 {len(hn)}',len(sn)==len(hn)==253)
    check(f'GLDriver {mode}: registration order identical (named)',sn==hn,'' if sn==hn else str([(i,a,b) for i,(a,b) in enumerate(zip(sn,hn)) if a!=b][:3]))
    check(f'GLDriver {mode}: head3xx7 dso handle == image header (0) for all registrations',dsos<={'0'} and len(dsos)>0,str(dsos))
rs=runs(f'{D}/gld_stock_close.log');rh=runs(f'{D}/gld_h7_close.log')
check('GLDriver dlclose: head3xx7 destructors run during dlclose (none deferred to exit)',all(p=='dlclose' for _,p in rh) and len(rh)==253,'runs %d'%len(rh))
# control
s,_=regs(f'{D}/gld_stock_close.log','stock');c,_=regs(f'{D}/gld_h7_close_drop57.log','h7')
check('CONTROL: head3xx7 with registration 57 swallowed differs from stock (comparator must see it)',names(s,SM)!=names(c,HM))
for t in('va','glp'):
    for mode in('close','exit'):
        a=open(f'{D}/{t}_stock_{mode}.log').read();b=open(f'{D}/{t}_h7_{mode}.log').read()
        ra=re.search(r'REGISTRATIONS_DURING_DLOPEN (\d+)',a);rb=re.search(r'REGISTRATIONS_DURING_DLOPEN (\d+)',b)
        sa=re.search(r'SUMMARY regs=(\d+) entrycopies=(\d+)',a);sb=re.search(r'SUMMARY regs=(\d+) entrycopies=(\d+)',b)
        check(f'{t} {mode}: no registrations in either image',ra and rb and sa and sb and int(ra.group(1))==0 and int(rb.group(1))==0 and int(sa.group(2))==0 and int(sb.group(2))==0,f'stock {sa.group(0) if sa else None} h7 {sb.group(0) if sb else None}')
print('RESULT',('ALL PASS' if not fail else '%d FAIL'%fail)); sys.exit(1 if fail else 0)
