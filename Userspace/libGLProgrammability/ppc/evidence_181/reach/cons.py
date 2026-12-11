import pickle,collections,sys
d=pickle.load(open('reach.pkl','rb')); names=d['names']; call=d['call']; code=d['codeaddr']; data=d['dataref']
succ=collections.defaultdict(set)
for t,cs in list(call.items())+list(code.items()):
    for c in cs: succ[c].add(t)
def closure(roots):
    seen=set(); q=list(roots); par={}
    while q:
        x=q.pop()
        if x in seen: continue
        seen.add(x)
        for y in succ[x]:
            if y not in seen: par.setdefault(y,x); q.append(y)
    return seen,par
roots=set(a for a in d['roots'] if a in names)
seenE,parE=closure(roots)                       # exports + mod_init only
seenA,parA=closure(roots|set(a for a in data if a in names))   # + every data-held function address (vtables/tables) as a root
import re
def key(s): return re.sub(r'[^A-Za-z0-9]','',s)
T=[l.strip() for l in open('t14.txt') if l.strip()]
for a,n in sorted(names.items()):
    if any(key(n).startswith(key(t)) for t in T):
        path=[]; x=a
        while x in parA: x=parA[x]; path.append(names[x][:28])
        print(hex(a),n[:46],'| exp+init:',a in seenE,'| +data-roots:',a in seenA,'| data-held:',bool(data.get(a)),'|path:',' <- '.join(path[:6]))
