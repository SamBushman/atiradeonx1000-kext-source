#!/usr/bin/env python3
"""Stock tail calls (bctr / b <other function>) and calls (bl/bctrl) at which argument registers r3..r10 are still the function's ENTRY values on every path:
the C of such a function must pass them on; a call that supplies fewer args (or a function that declares fewer params) works only by -O0 register luck.
usage: tail_passthrough.py GLPROG.dis INDEX.tsv PARTS_DIR"""
import sys,re,glob
dis,idx,parts=sys.argv[1:4]
fn=[]
for l in open(idx):
    a,s,n=l.rstrip('\n').split('\t'); fn.append((int(a,16),int(s),n))
fn.sort(); starts=[f[0] for f in fn]
ins={}
for l in open(dis,errors='replace'):
    m=re.match(r'([0-9a-f]{8})\t(\S+)\t?(.*)',l.rstrip('\n'))
    if m: ins[int(m.group(1),16)]=(m.group(2),m.group(3))
# declared params from the corpus
decl={}
for p in glob.glob(parts+'/part_*.c'):
    t=open(p,errors='replace').read()
    for m in re.finditer(r'^/\* (\S+) @ (0x[0-9a-f]+) \((\d+) bytes\) \*/\n(?:\w[\w \*]*?) (\w+)\(([^)]*)\)',t,re.M):
        ps=[x for x in m.group(5).split(',') if x.strip()]
        decl[int(m.group(2),16)]=(m.group(1),len(ps))
def regs_written(mn,op):
    ops=[o.strip() for o in op.split(',')] if op else []
    w=set()
    def rr(o): return [int(x) for x in re.findall(r'\br(\d+)\b',o)]
    if not ops: return w
    if mn.startswith(('st','cmp','mt','b','tw','td','dcb','icb','sync','isync','eieio','cr','mcrf','nop')) and not mn.startswith('mtspr'):
        if mn in('stwu','stbu','sthu'): w.update(rr(ops[-1]))
        return w
    if mn=='mtspr': return w
    w.update(rr(ops[0]))
    if mn.startswith('l') and mn.endswith('u') or mn in('lwzu','lbzu','lhzu'): w.update(rr(ops[-1]))
    if mn=='lmw':
        r0=rr(ops[0])[0]; w.update(range(r0,32))
    return w
out=[]
for a,sz,name in fn:
    if sz<8 or sz>2000: continue
    end=a+sz; clob=set(); cur=a
    # forward linear scan with branch merging: union of clobbers along ALL paths (conservative = r considered entry only if never written before the site in address order)
    written=set(); pending={}   # target addr -> written set at the branch (merge by union)
    for pc in range(a,end,4):
        if pc not in ins: continue
        mn,op=ins[pc]
        if pc in pending: written|=pending.pop(pc)
        isb=mn in('b','bl','bctr','bctrl','blr','blrl') or mn.startswith('b')
        if mn in('bl','bctrl','blrl'):
            pass_regs=[r for r in range(3,11) if r not in written]
            # prefix of consecutive entry-valued arg registers starting at r3
            pre=0
            for r in range(3,11):
                if r in written: break
                pre+=1
            if pre>=1:
                d=decl.get(a)
                out.append((name,hex(a),hex(pc),mn,pre,d[1] if d else '?'))
            written|=set(range(3,13))|{0}
        elif mn in('bctr','b') :
            tgt=None
            m=re.match(r'0x([0-9a-f]+)',op)
            if mn=='b' and m:
                tgt=int(m.group(1),16)
            if (mn=='bctr') or (tgt is not None and not (a<=tgt<end)):
                pre=0
                for r in range(3,11):
                    if r in written: break
                    pre+=1
                d=decl.get(a)
                out.append((name,hex(a),hex(pc),'TAIL-'+mn,pre,d[1] if d else '?'))
            elif tgt is not None:
                pending[tgt]=pending.get(tgt,set())|written
        elif mn.startswith('b') and mn not in('blr',):
            m=re.search(r'0x([0-9a-f]+)',op)
            if m: pending[int(m.group(1),16)]=pending.get(int(m.group(1),16),set())|written
        else:
            written|=regs_written(mn,op)
for r in out: print('\t'.join(map(str,r)))
