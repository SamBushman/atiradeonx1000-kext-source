#!/usr/bin/env python3
"""vafuzz.py (fork F, Dec 19): coverage-guided emulator search for ctx field values that reach the unhit blocks of a ctx-only GLEngine function.
usage: vafuzz.py ENTRY LO HI LEADERFILE OUTJSON [ITERS] [SEED] [EXTRAARGS...]
Learns ctx field offsets (and one pointer level) by scanning the function for loads off the ctx register, then does greedy corpus search (mutate one/few fields), keeping each state that reaches a new leader."""
import os,re,sys,json,random
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0,os.path.expanduser('~/wt_perf_p2/Tools/userspace'))
import emu_cov as E, callflow as C
entry=int(sys.argv[1],16); lo=int(sys.argv[2],16); hi=int(sys.argv[3],16)
L=set(int(x,16) for x in open(sys.argv[4]).read().split(','))
out=sys.argv[5]; iters=int(sys.argv[6]) if len(sys.argv)>6 else 3000; random.seed(int(sys.argv[7]) if len(sys.argv)>7 else 1)
S=C.Img(C.IMG+'stock_gleng_GLEngine',True,{})
ins=C.decode(S,lo,hi)
MEM=re.compile(r'^(r\d+),(-?(?:0x[0-9a-f]+|\d+))\((r\d+)\)$')
ctxregs={'r3'}; fields={}; ptrs={}; alias={'r3':'ctx'}
LD=('lwz','lhz','lha','lbz','lwzx')
fnoffs=set()
RESETS=set(int(x,16) for x in os.environ.get('RESETS','').split(',') if x)
for a in sorted(ins):
    if a in RESETS: alias={'r3':'ctx'}
    i=ins[a]; o=','.join(i.ops); m=MEM.match(o)
    if i.m=='mtctr' and isinstance(alias.get(i.ops[0]),tuple): fnoffs.add(alias[i.ops[0]][1])
    if i.m in('bl','bctrl') and os.environ.get('CLOBBER'):
        for r in ['r%d'%k for k in range(3,13)]: alias.pop(r,None)
        continue
    if i.m in('bl','bctrl'): continue
    if i.m=='mr' and len(i.ops)==2:
        d,s=i.ops
        if s in ctxregs or alias.get(s)=='ctx': alias[d]='ctx'
        elif isinstance(alias.get(s),tuple): alias[d]=alias[s]
        elif d in alias: del alias[d]
        continue
    if m and i.m in LD:
        rd,off,base=m.group(1),int(m.group(2),0),m.group(3)
        if alias.get(base)=='ctx':
            if off>=0x20: 
                fields.setdefault(off,set()).add(i.m)
                if i.m=='lwz': alias[rd]=('p',off)
        elif isinstance(alias.get(base),tuple):
            po=alias[base][1]; ptrs.setdefault(po,{}).setdefault(off,set()).add(i.m)
            if rd in alias: del alias[rd]
        elif rd in alias: del alias[rd]
    elif i.ops and i.ops[0] in alias and i.m not in('stw','sth','stb','cmpwi','cmplwi','cmpw','cmplw'): del alias[i.ops[0]]
# a field is a pointer if something loads through it
for po in ptrs: fields.setdefault(po,set()).add('lwz')
PTRF={int(k,16):v for k,v in (x.split('=') for x in os.environ.get('PTRF','').split(',') if x)}
for o in PTRF: fields.pop(o,None)
print('ctx fields',len(fields),'pointer fields',len(ptrs),file=sys.stderr)
VALS=[0,1,2,3,4,5,7,8,0x10,0x20,0x40,0xff,0x100,0x1000,0xffff,0x10000,0x7fffffff,0x80000000,0xffffffff,0x501,0x4,0x1c00,0x20000,0x90000]
for a in sorted(ins):
    i=ins[a]
    if i.m in('cmpwi','cmplwi','cmpw') and i.ops:
        try:
            v=int(i.ops[-1],0)
            for d in (0,1,-1): 
                if 0<=v+d<0x100000: VALS.append(v+d)
        except ValueError: pass
VALS=sorted(set(VALS))
def val(off,kinds):
    if off in (0,4) and random.random()<0.5: return 'S'
    if 'lbz' in kinds and len(kinds)==1: return random.choice([0,1,2,3,0xff])
    return random.choice(VALS)
def new_state():
    st={}
    for k,c in ACAND.items():
        if c: st[('a',k)]=random.choice(c)
    for off in fields: st[off]=val(off,fields[off])
    for po,d in ptrs.items():
        for off,k in d.items(): st[(po,off)]=val(off,k)
    return st
def pack(items):
    """items: {off:(value,kinds)} -> {wordoff:value} honouring sizes (big-endian)"""
    w={}
    for off,(v,k) in items.items():
        if v=='S': continue
        if 'lwz' in k or 'lwzx' in k or not k: w[off]=w.get(off,0)|(v&0xffffffff); continue
        base=off&~3; sh=off&3
        if k<= {'lbz'}: w[base]=w.get(base,0)|((v&0xff)<<(24-8*sh))
        else: w[base]=w.get(base,0)|((v&0xffff)<<(16-8*sh))
    return w
def render(st,fnstubs):
    t=[]
    for po,d in ptrs.items():
        t.append('type PB%x 0x400'%po)
        items={off:(st[(po,off)],d[off]) for off in d}
        for off,v in sorted(pack(items).items()): t.append('  set 0x%x 0x%x'%(off,v))
        for off in sorted(d):
            if st[(po,off)]=='S': t.append('  self 0x%x 0'%off)
    t.append('type CTX 0x9400')
    items={off:(st[off],fields[off]) for off in fields if off not in ptrs}
    for off,v in sorted(pack(items).items()): t.append('  set 0x%x 0x%x'%(off,v))
    for off in sorted(fields):
        if off in ptrs: t.append('  ptr 0x%x PB%x'%(off,off))
    for off,v in fnstubs.items(): t.append('  set 0x%x 0x%x'%(off,v))
    for off,ty in PTRF.items(): t.append('  ptr 0x%x %s'%(off,ty))
    return '\n'.join(t)
# function-pointer fields: indirect calls through ctx fields (lwz rX,off(ctx); mtctr rX)
fnoffs={o for o in fnoffs if o in fields}
for o in fnoffs: fields.pop(o,None)
print('fn fields',[hex(o) for o in sorted(fnoffs)],file=sys.stderr)
STUBS=[0x2d10,0x19f9c,0x19fa4]
def fnst(): return {o:random.choice(STUBS) for o in fnoffs}
extra=sys.argv[8:]
ACAND={k:x.split(':')[1:] if x.startswith('pick') else None for k,x in enumerate(extra)}
def run(st,fs):
    t=os.environ.get('EXTRATYPES','').replace('\\n','\n')+'\n'+render(st,fs)+'\nfunc F\n  arg 0 ptr CTX\n'+''.join('  arg %d %s\n'%(k+1,('pick '+st[('a',k)]) if ACAND[k] else x.replace(':',' ')) for k,x in enumerate(extra))
    t=t.replace('func F','func '+os.environ.get('FUNC','_gleCompileVertexArray'))
    r,ret,cov=E.run(t,entry,'vf')
    return r,ret,cov
best=set(); corpus=[]
cur=(new_state(),fnst())
for it in range(iters):
    if it%40==0 or not corpus: st,fs=new_state(),fnst()
    else:
        st,fs,_=random.choice(corpus); st=dict(st); fs=dict(fs)
        for _ in range(random.choice([1,1,2,3,5])):
            k=random.choice(list(st))
            if isinstance(k,tuple) and k[0]=='a': st[k]=random.choice(ACAND[k[1]]); continue
            kinds=fields.get(k) if not isinstance(k,tuple) else ptrs[k[0]][k[1]]
            st[k]=val(k,kinds)
        if fs and random.random()<0.2: o=random.choice(list(fs)); fs[o]=random.choice(STUBS)
    r,ret,cov=run(st,fs)
    h=cov&L
    if not ret or ret[0]!='True': continue
    if h-best:
        best|=h; corpus.append((st,fs,h)); print(it,len(best),'/',len(L),file=sys.stderr,flush=True)
json.dump({'entry':hex(entry),'corpus':[{'state':{str(k):v for k,v in st.items()},'fn':{str(k):v for k,v in fs.items()},'hit':sorted(hex(a) for a in h),'text':render(st,fs)} for st,fs,h in corpus],'unhit':sorted(hex(a) for a in L-best),'ptrs':{hex(k):{hex(o):1 for o in d} for k,d in ptrs.items()},'fields':sorted(fields),'fnoffs':sorted(fnoffs)},open(out,'w'))
print('FINAL',len(best),'/',len(L),'unhit',' '.join('%x'%a for a in sorted(L-best)))
