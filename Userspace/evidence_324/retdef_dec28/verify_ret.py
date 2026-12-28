#!/usr/bin/env python3
"""verify_ret.py (fork G, Dec 28): independent BACKWARD path check of retdef's forward verdicts. usage: verify_ret.py CORPUS NAME [NAME..]
For each return point (blr / conditional blr / out-of-range branch) walks predecessors backwards; first r3 (f1) writer on each path is the 'definer'. Callee 'never' (per ret_need_exact) is transparent, other calls are definers (C).
Prints, per row: exact-table verdict, backward verdict, definers with instruction text."""
import sys,re,collections
import retdef as R
EX={}
for l in open('ret_need_exact.tsv'):
    q=l.rstrip('\n').split('\t')
    if not l.startswith('#'): EX[(q[0],q[1])]=q
def run(corpus,name):
    A=R.Analyzer(corpus)
    addr=[a for a,(n,s) in A.fns.items() if n==name][0]
    size=A.fns[addr][1]
    import bisect
    k=bisect.bisect_right(A.starts,addr)
    if k<len(A.starts) and A.starts[k]-addr>size: size=min(A.starts[k]-addr,0x10000)
    ins=A.decode(addr,size); end=addr+size
    succ=collections.defaultdict(set); pred=collections.defaultdict(set)
    exits=[]; flags=set(); exitkind={}
    for pc,i in sorted(ins.items()):
        if i is None: continue
        mn=i.mnemonic; t=R.target(i)
        if R.is_ret(i):
            exits.append(pc)
            if mn!='blr': succ[pc].add(pc+4)
            continue
        if R.is_call(i,pc):
            succ[pc].add(pc+4); continue
        if mn[0]=='b':
            if mn.endswith('ctr') or mn in('bctr','bcctr'):
                exits.append(pc); flags.add('BCTR'); exitkind[pc]=('IND',None)
                if mn!='bctr': succ[pc].add(pc+4)
                continue
            if t is None: continue
            if t<addr or t>=end:
                exits.append(pc); flags.add('OUTBR'); exitkind[pc]=('OUT',t)
                if mn not in('b','ba'): succ[pc].add(pc+4)
            else:
                succ[pc].add(t)
                if mn not in('b','ba'): succ[pc].add(pc+4)
            continue
        succ[pc].add(pc+4)
    for a,ss in succ.items():
        for b in ss: pred[b].add(a)
    res={}
    for reg in('r3','f1'):
        defs=collections.Counter()
        for ex in exits:
            ek=exitkind.get(ex)
            if ek and ek[0]=='OUT':
                eff=A.stub_effect(ek[1],None)
                if eff is None:
                    nm=A.fns.get(ek[1],(None,))[0]; tr=EX.get((corpus,nm)) if nm else None
                    v=tr[4 if reg=='r3' else 5][0] if tr else None
                    if v!='N': defs['TAIL %x %s'%(ek[1],nm or '?')]+=1; continue
                else:
                    wr=[x for x in eff if R.writes_reg(x.mnemonic,x.op_str,reg)]
                    if wr: defs['W stub %s %s'%(wr[0].mnemonic,wr[0].op_str)]+=1; continue
            elif ek and ek[0]=='IND' and 'SW' not in flags:
                back=[ins.get(ex-4*k) for k in range(1,9)]
                if not (any(b is not None and b.mnemonic in('lwzx','lwzux') for b in back) and any(b is not None and b.mnemonic=='mtctr' for b in back)):
                    defs['TAILIND']+=1; continue
            seen=set(); stack=[ex]  # walk back from the exit instruction itself (it does not write reg)
            first=True
            while stack:
                pc=stack.pop()
                if pc in seen and not first: continue
                seen.add(pc)
                i=ins.get(pc)
                if not first and i is not None:
                    mn=i.mnemonic
                    if R.is_call(i,pc) and not (R.target(i)==pc+4):
                        t=R.target(i); tr=None
                        if t is not None and not mn.endswith('ctrl'):
                            nm=A.fns.get(t,(None,))[0]; tr=EX.get((corpus,nm)) if nm else None
                        v=None
                        if tr: v=tr[4 if reg=='r3' else 5][0]
                        if v=='N': pass   # transparent callee: keep walking
                        else: defs['CALL %s %s'%(hex(t) if t else 'ind',(A.fns.get(t,('?',))[0] if t else ''))]+=1; continue
                    elif R.writes_reg(mn,i.op_str,reg) and not (mn in('mr','fmr') and i.op_str.replace(' ','').split(',')[0]==i.op_str.replace(' ','').split(',')[1]):
                        defs['W %x: %s %s'%(pc,mn,i.op_str)]+=1; continue
                first=False
                if pc==addr: defs['ENTRY']+=1; continue
                ps=pred.get(pc,())
                if not ps and pc!=addr: defs['ORPHAN']+=1; continue
                stack.extend(ps)
        v='never' if set(defs)<={'ENTRY'} else ('always' if 'ENTRY' not in defs else 'some')
        res[reg]=(v,defs)
    return res,flags,len(exits)
if __name__=='__main__':
    c=sys.argv[1]
    for n in sys.argv[2:]:
        try: res,fl,ne=run(c,n)
        except Exception as e: print(c,n,'ERR',e); continue
        ex=EX.get((c,n))
        print('%s %s exits=%d flags=%s table r3=%s f1=%s | backward r3=%s f1=%s'%(c,n,ne,sorted(fl),ex[4] if ex else '?',ex[5] if ex else '?',res['r3'][0],res['f1'][0]))
        for reg in('r3','f1'):
            for d,k in list(res[reg][1].items())[:6]: print('    ',reg,d,'x%d'%k)
