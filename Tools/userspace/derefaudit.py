#!/usr/bin/env python3
"""derefaudit.py (fork H Dec 20): for every credited row of every run, flag argument positions whose stock register is dereferenced (base register of a load/store before being overwritten, linear scan) while the run ledger pc types that position other than 'p' (literal/integer or null instead of a graph object)."""
import re,sys,csv,os,collections
W='/home/sam/g5logs/proof_ledger/wt/Userspace/proof_inputs'; H='/home/sam/g5logs/proof_ledger/h7'
CL=set()
st={}
for r in csv.reader(open('/home/sam/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv'),delimiter='\t'):
    if r[0].startswith('#') or r[0]=='corpus': continue
    st[(r[0],r[1])]=(r[5],int(r[2],16),int(r[3]))
CLOSEDS=('PROVEN-STATIC','PROVEN-SEMANTIC','VERIFIED-DIFFERENTIAL','DEVIATION-TESTED','DOCUMENTED-DEVIATION')
dumps={}
def dump(c):
    if c in dumps: return dumps[c]
    ins={}
    for l in open('%s/fpl/%s.dump'%(H,c)):
        t=l.rstrip('\n').split('\t')
        if len(t)>=3 and re.fullmatch(r'[0-9a-f]{8}',t[0]): ins[int(t[0],16)]=(t[1].strip(),t[2].strip())
    dumps[c]=ins; return ins
MEM=re.compile(r'^(l|st)(b|h|w|ha|hbrx|wbrx|fs|fd|mw|swi|wbrx|d)?(u)?(x)?$')
def derefs(c,addr,size):
    ins=dump(c); live=set(range(3,11)); out=set()
    a=addr
    while a<addr+size:
        if a in ins:
            mn,op=ins[a]; ops=[x.strip() for x in op.split(',')] if op else []
            base=None
            m=re.match(r'^(l|st)(bz|hz|ha|wz|b|h|w|fs|fd|mw|bzu|hzu|wzu|bzx|hzx|wzx|wx|dx)',mn)
            if mn.startswith(('lbz','lhz','lha','lwz','lfs','lfd','stb','sth','stw','stfs','stfd','lmw','stmw','lwarx','stwcx')) and ops:
                mm=re.search(r'\((r\d+)\)',ops[-1])
                if mm: base=mm.group(1)
                elif len(ops)>=3 and mn.endswith('x') and ops[-2].startswith('r'): base=ops[-2]   # indexed: ra
            if base and base.startswith('r'):
                n=int(base[1:])
                if n in live: out.add(n)
            # kill: a register written
            if ops and ops[0].startswith('r') and not mn.startswith(('st','cmp','b','mt','tw')):
                try: live.discard(int(ops[0][1:]))
                except: pass
            if mn.startswith('bl') and mn not in ('blr','bltlr'): live-=set(range(3,13))  # call clobbers
            if mn in ('blr',): pass
        a+=4
    return out
runs=[l.rstrip('\n').split('\t') for l in open(W+'/runs.tsv') if not l.startswith('#') and l.strip()]
flag=collections.defaultdict(list); n=0
for q in runs:
    corpus=q[1]
    try: rows=[l.rstrip('\n').split('\t') for l in open(W+'/runs/'+q[2]) if not l.startswith('#') and l.strip()]
    except OSError: continue
    for r in rows:
        if len(r)<6: continue
        nm=r[1]; s=st.get((corpus,nm))
        if not s or s[0] not in CLOSEDS: continue
        pc=r[5]
        if pc=='-': continue
        d=derefs(corpus,s[1],s[2]); n+=1
        bad=[(i,pc[i]) for i in range(len(pc)) if i>0 and (3+i) in d and pc[i] in "inf"]
        if bad: flag[(corpus,nm)].append((q[0],pc,bad))
print('credited run rows scanned',n,'flagged rows',len(flag))
for (c,nm),v in sorted(flag.items()):
    print(c,nm,s[0] if False else st[(c,nm)][0],'; '.join('%s pc=%s deref-at-pos%s'%(x[0],x[1],[b[0] for b in x[2]]) for x in v[:3]))
