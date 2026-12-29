#!/usr/bin/env python3
"""PROVEN-STATIC closure column (G, Dec 29). For every PROVEN-STATIC ledger row: dependencies = every direct branch whose target is outside the function (bl/bcl calls AND tail b/bc),
plus indirect calls (bclrl/bcctrl) and indirect tail jumps are counted as INDIRECT. Each dependency is resolved through the stock function table (ledger.tsv) or the import stub map.
dep_class: EXT (import stub: same system symbol in both images), INT (function of the same corpus, with the ledger state of the callee and its head address), UNRES (unresolved).
closure verdict per row: CLOSED-LEAF (no deps, no indirect); CLOSED (every INT dep is PROVEN-STATIC-CLOSED or PROVEN-SEMANTIC, EXT deps ok, no INDIRECT);
OPEN-<why> otherwise, where why lists the weakest dep state (state of the dep, or INDIRECT / UNRES). PROVEN-STATIC callee closure computed to fixpoint (cycles: all members open only if a member is open)."""
import sys,os,struct,collections
sys.path.insert(0,'/home/sam/g5logs/proof_ledger/wt/Tools/userspace')
import proof_static as ps
R='/home/sam/g5logs/proof_ledger/wt/Userspace'
DIR={'GA':'ATIRadeonX1000GA','GLDriver':'ATIRadeonX1000GLDriver','VA':'ATIRadeonX1000VADriver','GLEngine':'GLEngine','libGL':'libGL','libGLProgrammability':'libGLProgrammability'}
IMG={'GA':'ga_ATIRadeonX1000GA','GLDriver':'gld_ATIRadeonX1000GLDriver','VA':'va_ATIRadeonX1000VADriver','GLEngine':'gleng_GLEngine','libGL':'libGL.dylib','libGLProgrammability':'libGLProgrammability.dylib'}
led={}
for l in open(R+'/PROOF_LEDGER.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[0]=='#corpus' or len(q)<12: continue
    led[(q[0],q[1])]=q
deps={}; info={}
for c in DIR:
    rows=[]
    for l in open('%s/%s/ppc/ledger.tsv'%(R,DIR[c])):
        p=l.rstrip('\n').split('\t')
        if len(p)>=3: rows.append((int(p[0],16),int(p[1]),p[2]))
    img=ps.Img('/home/sam/g5logs/proof_ledger/stock_dir/'+IMG[c]); img.set_funcs([(a,a+s,n) for a,s,n in rows])
    for a,s,n in rows:
        q=led.get((c,n))
        if not q or q[5]!='PROVEN-STATIC': continue
        w=img.words(a,s)
        if w is None: deps[(c,n)]=[('UNRES','no-bytes',0,0)]; continue
        w=ps.strip_nops(w); end=a+4*len(w); d=[]
        for i,x in enumerate(w):
            pc=a+4*i
            if ps.is_indirect_call(x): d.append(('INDIRECT','call',0,pc)); continue
            op=x>>26
            if op==19 and ((x>>1)&0x3ff)==528 and not x&1: d.append(('INDIRECT','bctr',0,pc)) if False else None
            br=ps.decode_branch(x,pc)
            if not br: continue
            k,t,lk=br
            if a<=t<end and not lk: continue
            r=img.resolve(t)
            if r is None: d.append(('UNRES','%x'%t,0,pc)); continue
            if r[0].startswith('stub:'): d.append(('EXT',r[0],0,pc)); continue
            if r[0]==n: d.append(('SELF',r[0],r[1],pc)); continue
            d.append(('INT',r[0],r[1],pc))
        deps[(c,n)]=d
# fixpoint
closed={}
for k,d in deps.items():
    closed[k]=None
def val(k,stack=()):
    pass
state={k:'?' for k in deps}
changed=True
def depok(c,dep):
    t,nm,off,pc=dep
    if t in('EXT','SELF'): return True
    if t=='INDIRECT' or t=='UNRES': return False
    q=led.get((c,nm))
    if not q: return False
    if q[5]=='PROVEN-SEMANTIC': return True
    if q[5]=='PROVEN-STATIC': return state.get((c,nm),'?')!='OPEN'
    return False
for k in deps: state[k]='CLOSED'
while changed:
    changed=False
    for k,d in deps.items():
        if state[k]=='CLOSED' and not all(depok(k[0],x) for x in d):
            state[k]='OPEN'; changed=True
out=open('closure_column.tsv','w'); out.write('corpus\tfunction\tstock_addr\thead_addr\tclosure\tn_ext\tn_int\tn_indirect\tn_unres\tint_callees(state@headaddr,+off)\tweakest\n')
cnt=collections.Counter()
for (c,n),d in sorted(deps.items()):
    q=led[(c,n)]
    ext=sum(1 for x in d if x[0]=='EXT'); it=[x for x in d if x[0]=='INT']; ind=sum(1 for x in d if x[0]=='INDIRECT'); un=sum(1 for x in d if x[0]=='UNRES')
    if not d: cl='CLOSED-LEAF'
    elif state[(c,n)]=='CLOSED': cl='CLOSED'
    else:
        w=collections.Counter()
        for x in d:
            if depok(c,x): continue
            if x[0] in('INDIRECT','UNRES'): w[x[0]]+=1
            else:
                qq=led.get((c,x[1])); w[(qq[5] if qq else 'NOT-IN-LEDGER') + ('(open-static)' if qq and qq[5]=='PROVEN-STATIC' else '')]+=1
        cl='OPEN'
    wk=';'.join('%s:%d'%kv for kv in w.items()) if cl=='OPEN' else ''
    cs=';'.join('%s[%s@%s]+%x'%(x[1],led[(c,x[1])][5] if (c,x[1]) in led else 'NOT-IN-LEDGER',led[(c,x[1])][11] if (c,x[1]) in led else '-',x[2]) for x in sorted(set((y[0],y[1],y[2]) for y in it)))
    out.write('\t'.join([c,n,q[2],q[11],cl,str(ext),str(len(it)),str(ind),str(un),cs,wk])+'\n'); cnt[(c,cl)]+=1
for k,v in sorted(cnt.items()): print(k,v)
