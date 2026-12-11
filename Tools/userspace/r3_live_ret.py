#!/usr/bin/env python3
"""r3_live_ret.py DIS INDEX PARTS_DIR - stock functions whose r3 at a `blr` is the value of a CALL or the function's ENTRY r3 (the function returns a callee's result / its own argument),
that the corpus writes with a bare `return;` somewhere or declares void-like (no `return expr` at all). Such a function works only while nothing between the call and the return writes r3 (-O0 luck);
the COVERAGE=1 image's __cyg_profile_func_exit hook does (#181 criterion 4)."""
import sys,re,glob
dis,idx,parts=sys.argv[1:4]
fn=sorted((int(a,16),int(s),n) for a,s,n in (l.rstrip('\n').split('\t') for l in open(idx)))
ins={}
for l in open(dis,errors='replace'):
    m=re.match(r'([0-9a-f]{8})\t(\S+)\t?(.*)',l.rstrip('\n'))
    if m: ins[int(m.group(1),16)]=(m.group(2),m.group(3).split(';')[0].strip())
src={}
for p in glob.glob(parts+'/part_*.c'):
    t=open(p,errors='replace').read()
    ms=list(re.finditer(r'^/\* (\S+) @ (0x[0-9a-f]+) \((\d+) bytes\) \*/\n',t,re.M))
    for i,m in enumerate(ms):
        src[int(m.group(2),16)]=(m.group(1),t[m.end():(ms[i+1].start() if i+1<len(ms) else len(t))],p.split('/')[-1])
def writes_r3(mn,op):
    ops=[o.strip() for o in op.split(',')] if op else []
    if not ops: return False
    if mn.startswith(('st','cmp','mt','b','tw','td','dcb','icb','sync','isync','eieio','cr','mcrf','nop','dst')) : return False
    if re.match(r'^r3$',ops[0]): return True
    if mn=='lmw':
        m=re.match(r'r(\d+)',ops[0]); return bool(m) and int(m.group(1))<=3
    return False
BR=re.compile(r'^0x([0-9a-f]+)')
res=[]
for a,sz,name in fn:
    if sz<8 or a not in src: continue
    end=a+sz; pcs=[p for p in range(a,end,4) if p in ins]
    # forward dataflow of set of r3 definitions, per pc
    state={a:{'ENTRY'}}; work=[a]; rets=set()
    seen=0
    while work:
        pc=work.pop()
        if pc not in ins or not(a<=pc<end): continue
        cur=state[pc]; mn,op=ins[pc]
        out=cur
        if mn in('bl','bctrl','blrl'): out={'CALL'}
        elif writes_r3(mn,op): out={'OTHER'}
        succ=[]
        if mn=='blr': rets|=cur; continue
        if mn=='bctr': continue       # tail call: handled by tail_pass
        if mn=='b':
            m=BR.match(op)
            if m: succ=[int(m.group(1),16)]
        elif mn.startswith('b') and mn not in('bl','bctrl','blrl') :
            m=re.search(r'0x([0-9a-f]+)',op)
            if mn.endswith('lr') :   # conditional return: beqlr etc
                rets|=cur; succ=[pc+4]
            else:
                succ=[pc+4]+([int(m.group(1),16)] if m else [])
        else: succ=[pc+4]
        for s in succ:
            if s not in state: state[s]=set(out); work.append(s)
            elif not out<=state[s]: state[s]|=out; work.append(s)
    live=rets&{'ENTRY','CALL'}
    if not live: continue
    nm,body,f=src[a]
    hdr=body.split('{',1)[0]
    b=body.split('{',1)[1] if '{' in body else ''
    bare=len(re.findall(r'^\s+return;',b,re.M))
    valret=len(re.findall(r'^\s+return\s+[^;]',b,re.M))
    if hdr.startswith(('void ','int ','undefined4 ')) and (bare>0 or valret==0):
        res.append((f,nm,hex(a),sz,'+'.join(sorted(live)),bare,valret))
for r in res: print('\t'.join(map(str,r)))
print(len(res),file=sys.stderr)
