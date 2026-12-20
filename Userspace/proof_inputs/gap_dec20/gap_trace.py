#!/usr/bin/env python3
"""gap_trace.py (fork F, Dec 20): trace each guard of gapguard_b0_root.tsv (G, coverage-gap report) back to an ARG or a ctx/graph FIELD in the stock GLEngine image. For every guard: the compare (reg, imm), then the last definition of the tested register earlier in the function (linear scan from entry, same block chain): lwz/lha/lhz/lbz rK,off(rB) with rB an untouched arg register -> 'argN+off'; the tested register itself an untouched arg -> 'argN'; mr chains followed; anything else 'other:<insn>'. Output gap_guard_sources.tsv: row, guard, branch mnemonic, side needed, imm, source, field width."""
import sys,os,re,struct
sys.path.insert(0,os.path.expanduser('~/wt_perf_p2/Tools/userspace/emu')); import solve_reach as sr
img=sr.Image(os.path.expanduser('~/g5logs/proof_ledger/ca/img/stock_gleng_GLEngine'))
led={}
for l in open(os.path.expanduser('~/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv')):
    c=l.rstrip('\n').split('\t')
    if c[0]=='GLEngine': led[c[1]]=int(c[2],16)
rows=[l.rstrip('\n').split('\t') for l in open('gapguard_b0_root.tsv')][1:]
out=[]; cache={}
ARGS={'r%d'%i:i-3 for i in range(3,11)}
def func_ins(name):
    if name in cache: return cache[name]
    a=led[name]; lo,hi=img.func_of(a); ins=img.insns(a,min(hi,a+0x4000)); cache[name]=(a,ins); return a,ins
def trace(ins,entry,cmpaddr,reg,depth=0):
    # last definition of reg before cmpaddr, scanning backwards linearly
    a=cmpaddr-4
    while a>=entry:
        i=ins.get(a)
        if i is None: a-=4; continue
        m=i.mnemonic; ops=[x.strip() for x in i.op_str.split(',')]
        if ops and ops[0]==reg and m not in('cmpwi','cmpw','cmplwi','cmplw','stw','sth','stb','stfs','stfd','b','bl','blr','bctr'):
            if m in('lwz','lha','lhz','lbz'):
                mm=re.match(r'(-?0x[0-9a-f]+|-?\d+)\((r\d+)\)',ops[1])
                if mm:
                    off=int(mm.group(1),0); base=mm.group(2)
                    src=trace_base(ins,entry,a,base)
                    return '%s+0x%x'%(src,off & 0xffffffff if off>=0 else off),m
            if m=='mr': return trace(ins,entry,a,ops[1],depth+1) if depth<6 else ('other:mr',m)
            if m in('addi','addis') and depth<8:
                s2,_=trace(ins,entry,a,ops[1],depth+1)
                kk=int(ops[2],0)*(65536 if m=='addis' else 1)
                mm=re.match(r'(arg\d+)$',s2); m2=re.match(r'add:(arg\d+):(-?\d+)$',s2)
                if mm: return 'add:%s:%d'%(mm.group(1),kk),m
                if m2: return 'add:%s:%d'%(m2.group(1),kk+int(m2.group(2))),m
            if m in('li','lis','addi') : return 'const:%s %s'%(m,i.op_str),m
            return 'other:%s %s'%(m,i.op_str),m
        if m=='bl' and reg in('r3','r4','r5','r6','r7','r8','r9','r10','r0','r11','r12'): return 'call-result' if reg=='r3' else 'other:clobbered-by-call',m
        a-=4
    if reg in ARGS: return 'arg%d'%ARGS[reg],'entry'
    return 'other:undefined-at-entry','entry'
def trace_base(ins,entry,at,reg):
    s,_=trace(ins,entry,at,reg,1)
    return s
for r in rows:
    name,leader,guard,side,cmp_=r[0],r[1],r[2],r[3],r[4]
    if name not in led: out.append((name,leader,guard,side,'','','no-ledger-addr','')); continue
    entry,ins=func_ins(name)
    m=re.match(r'([0-9a-f]+): (cmp\w+) cr\d,(r\d+),(.*)',cmp_)
    if not m: out.append((name,leader,guard,side,cmp_,'','no-compare','')); continue
    caddr=int(m.group(1),16); reg=m.group(3); imm=m.group(4)
    src,w=trace(ins,entry,caddr,reg)
    bm=re.match(r'[0-9a-f]+: (\w+) ',guard)
    ci=ins.get(caddr)
    immv=ci.op_str.split(',')[-1].strip() if ci else imm
    out.append((name,leader,guard.split(': ')[1] if ': ' in guard else guard,side,immv,src,w,m.group(2)))
open('gap_guard_sources.tsv','w').write('#row\tunreached_leader\tbranch\tside_needed\tcompare_imm_or_reg\tsource\tload_width\tcmp_op\n'+'\n'.join('\t'.join(x) for x in out)+'\n')
import collections
c=collections.Counter(('arg' if x[5].startswith('arg') else 'other' if x[5].startswith('other') or x[5].startswith('no-') or x[5].startswith('const') or x[5]=='call-result' else 'field') for x in out)
print(len(out),c)
