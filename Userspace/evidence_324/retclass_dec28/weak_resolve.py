import classify_ret as C, re, retdef as R, sys
rows=[l.rstrip('\n').split('\t') for l in open('class725.tsv') if not l.startswith('#')]
cp={}
def entry_reads(X,G,reg='r3'):
    if G not in X.ins: return None
    ins,end=X.ins[G]; stack=[G]; vis=set()
    while stack:
        p=stack.pop()
        while p in ins and p not in vis:
            vis.add(p); i=ins[p]
            if i is None: break
            rd,wr=C.reads(i,reg) if not R.is_call(i,p) else (False,True)
            if rd: return True
            if wr: break
            t=R.target(i); m=i.mnemonic
            if R.is_ret(i): break
            if m[0]=='b':
                if m.endswith('ctr'): break
                if t is not None and G<=t<end: stack.append(t)
                if m in('b','ba'): break
            p+=4
    return False
for c,n,cl,ev in rows:
    if cl!='REAL-RETURN-WEAK': continue
    if c not in cp: cp[c]=C.Corpus(c)
    X=cp[c]; F=[a for a,(nm,s) in X.fns.items() if nm==n][0]
    out=[]
    for (a,pc,kind) in X.callers.get(F,[]):
        if kind!='call': continue
        ins,end=X.ins[a]; stack=[pc+4]; vis=set()
        while stack:
            p=stack.pop()
            while p in ins and p not in vis:
                vis.add(p); i=ins[p]
                if i is None: break
                if R.is_call(i,p):
                    t=R.target(i)
                    out.append((X.fns[a][0][:26],hex(pc),'argread by call',X.fns[t][0][:30] if t in X.fns else ('ind' if t is None else hex(t)),entry_reads(X,t) if t else None)); break
                rd,wr=C.reads(i,'r3')
                if rd: out.append((X.fns[a][0][:26],hex(pc),'read',i.mnemonic+' '+i.op_str)); break
                if wr: break
                m=i.mnemonic; t=R.target(i)
                if R.is_ret(i): break
                if m[0]=='b':
                    if m.endswith('ctr'): break
                    if t is not None and a<=t<end: stack.append(t)
                    if m in('b','ba'): break
                p+=4
    print(c[:6],n[:38],out[:4])
