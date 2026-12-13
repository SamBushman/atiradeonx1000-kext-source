#!/usr/bin/env python3
"""r3_live_ret.py DIS INDEX PARTS_DIR  (last output column = every r3 definition kind reaching a blr; OTHER = some exit returns a value the function loaded/computed itself, which a plain entry-arg / call-result return would get wrong: #324 regression found by the forced-r3 fnfuzz) - stock functions whose r3 at a `blr` is the value of a CALL or the function's ENTRY r3 (the function returns a callee's result / its own argument),
that the corpus writes with a bare `return;` somewhere or declares void-like (no `return expr` at all). Such a function works only while nothing between the call and the return writes r3 (-O0 luck);
the COVERAGE=1 image's __cyg_profile_func_exit hook does (#181 criterion 4)."""
import sys,re,glob
dis,idx,parts=sys.argv[1:4]
fn=sorted((int(a,16),int(s),n) for a,s,n in (l.rstrip('\n').split('\t') for l in open(idx)))
ins={}; ins_txt={}
for l in open(dis,errors='replace'):
    m=re.match(r'([0-9a-f]{8})\t(\S+)\t?(.*)',l.rstrip('\n'))
    if m: ins[int(m.group(1),16)]=(m.group(2),m.group(3).split(';')[0].strip()); ins_txt[int(m.group(1),16)]=m.group(3)
fnstart={x[0] for x in fn}
nxt={fn[i][0]:fn[i+1][0] for i in range(len(fn)-1)}   # a function extends to the next INDEX entry: the INDEX size can stop short of a shared tail (PrintAttribute 0x97baf480: size 456, code continues to 0x97baf68c) (#324)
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
    end=nxt.get(a,a+sz); pcs=[p for p in range(a,end,4) if p in ins]
    # forward dataflow of set of r3 definitions, per pc
    state={a:{'ENTRY'}}; work=[a]; rets=set(); tails=set()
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
        if mn=='bctr':       # a `bctr` that is the LAST real instruction of the function is an indirect tail call (vtable/function-pointer jump: the callee's r3 is returned to our caller; #324 ThreadModel__vslot8); a mid-function bctr is jump-table dispatch (skipped)
            if (pc+4>=a+sz or all(q in ins and ins[q][0]=='nop' for q in range(pc+4,a+sz,4))): rets|={'TAILCALL'}; tails.add('bctr')
            continue
        if mn=='b':
            m=BR.match(op)
            if m:
                t=int(m.group(1),16)
                if a<=t<end: succ=[t]
                elif 'stub for' in ins_txt.get(pc,'') or t in fnstart:   # `b` to an import stub / another function = tail call: the callee's r3 is returned to OUR caller (#324: previously dropped)
                    rets|={'TAILCALL'}; tails.add(re.sub(r'.*stub for: ','',ins_txt.get(pc,'')) if 'stub for' in ins_txt.get(pc,'') else hex(t)); continue
                else:       # a `b` out of the function to code that is not an INDEX entry (a C++ method outside the ledger, a shared tail): still a tail call, the callee's r3 is returned (#324: yy_delete_buffer tail-calls yy_flex_free)
                    rets|={'TAILCALL'}; tails.add(hex(t)); continue
            else:       # `b _symbol`: otool prints the target of a tail call to a named function (`b __Z12yy_flex_freePv`) by name, which BR (0x...) does not match: the function was treated as having no such exit
                rets|={'TAILCALL'}; tails.add(op.strip()[:40]); continue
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
    # jump-table (bctr) targets are not CFG successors above: seed every unreached block start with an UNKNOWN r3 definition and continue (#324)
    # (their ENTRY liveness is not known, but their calls/tail calls are)
    while True:
        tgts=set()
        for p2 in pcs:
            mn2,op2=ins[p2]
            if mn2.startswith('b') and mn2 not in('blr','bctr','bctrl','blrl'):
                mm=re.search(r'0x([0-9a-f]+)',op2)
                if mm:
                    t2=int(mm.group(1),16)
                    if a<=t2<end and t2 not in state: tgts.add(t2)
            if mn2 in('b','blr','bctr') and p2+4<end and p2+4 not in state: tgts.add(p2+4)
        tgts={t for t in tgts if t in ins}
        if not tgts: break
        for t in tgts: state[t]={'OTHER'}; work.append(t)
        while work:
            pc=work.pop()
            if pc not in ins or not(a<=pc<end): continue
            cur=state[pc]; mn,op=ins[pc]; out=cur
            if mn in('bl','bctrl','blrl'): out={'CALL'}
            elif writes_r3(mn,op): out={'OTHER'}
            succ=[]
            if mn=='blr': rets|=cur; continue
            if mn=='bctr':
                if (pc+4>=a+sz or all(q in ins and ins[q][0]=='nop' for q in range(pc+4,a+sz,4))): rets|={'TAILCALL'}; tails.add('bctr')
                continue
            if mn=='b':
                m=BR.match(op)
                if m:
                    t=int(m.group(1),16)
                    if a<=t<end: succ=[t]
                    else:
                        rets|={'TAILCALL'}; tails.add(re.sub(r'.*stub for: ','',ins_txt.get(pc,'')) if 'stub for' in ins_txt.get(pc,'') else hex(t)); continue
                else: rets|={'TAILCALL'}; tails.add(op.strip()[:40]); continue
            elif mn.startswith('b') and mn not in('bl','bctrl','blrl'):
                m=re.search(r'0x([0-9a-f]+)',op)
                if mn.endswith('lr'): rets|=cur; succ=[pc+4]
                else: succ=[pc+4]+([int(m.group(1),16)] if m else [])
            else: succ=[pc+4]
            for s_ in succ:
                if s_ not in state: state[s_]=set(out); work.append(s_)
                elif not out<=state[s_]: state[s_]|=out; work.append(s_)
    live=rets&{'ENTRY','CALL','TAILCALL'}
    if not live: continue
    nm,body,f=src[a]
    hdr=body.split('{',1)[0]
    b=body.split('{',1)[1] if '{' in body else ''
    bare=len(re.findall(r'^\s+return;',b,re.M))
    valret=len(re.findall(r'^\s+return\s+[^;]',b,re.M))
    if hdr.startswith(('void ','int ','undefined4 ')) and (bare>0 or valret==0):
        res.append((f,nm,hex(a),sz,'+'.join(sorted(live)),bare,valret,','.join(sorted(tails))[:60],'+'.join(sorted(rets))))
for r in res: print('\t'.join(map(str,r)))
print(len(res),file=sys.stderr)
