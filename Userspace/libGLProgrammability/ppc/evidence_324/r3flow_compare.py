import re,sys,collections
RDIR='/home/sam/atiradeonx1000-kext-source/Userspace/libGLProgrammability/ppc/'
def parse(dis):
    ins={};txt={}
    for l in open(dis,errors='replace'):
        m=re.match(r'([0-9a-f]{8})\t(\S+)\t?(.*)',l.rstrip('\n'))
        if m:
            a=int(m.group(1),16); ins[a]=(m.group(2),m.group(3).split(';')[0].strip()); txt[a]=m.group(3)
    return ins,txt
def writes_r3(mn,op):
    ops=[o.strip() for o in op.split(',')] if op else []
    if not ops: return False
    if mn.startswith(('st','cmp','mt','b','tw','td','dcb','icb','sync','isync','eieio','cr','mcrf','nop','dst')): return False
    if ops[0]=='r3': return True
    if mn=='lmw':
        m=re.match(r'r(\d+)',ops[0]); return bool(m) and int(m.group(1))<=3
    return False
def flow(ins,txt,a,end,fnstart):
    state={a:{'ENTRY'}}; work=[a]; rets=set(); tails=set()
    def step():
        while work:
            pc=work.pop()
            if pc not in ins or not(a<=pc<end): continue
            cur=state[pc]; mn,op=ins[pc]; out=cur
            if mn in('bl','bctrl','blrl'): out={'CALL'}
            elif writes_r3(mn,op): out={'OTHER'}
            succ=[]
            if mn=='blr': rets.update(cur); continue
            if mn=='bctr': continue
            if mn=='b':
                m=re.match(r'0x([0-9a-f]+)',op)
                if m:
                    t=int(m.group(1),16)
                    if a<=t<end: succ=[t]
                    elif 'stub for' in txt.get(pc,'') or t in fnstart:
                        rets.add('TAILCALL'); tails.add(txt.get(pc,'').split('stub for: ')[-1] if 'stub for' in txt.get(pc,'') else hex(t)); continue
                    else: continue
                else:
                    rets.add('TAILCALL'); tails.add(op.split()[0]); continue
            elif mn.startswith('b') and mn not in('bl','bctrl','blrl'):
                m=re.search(r'0x([0-9a-f]+)',op)
                if mn.endswith('lr'): rets.update(cur); succ=[pc+4]
                else: succ=[pc+4]+([int(m.group(1),16)] if m else [])
            else: succ=[pc+4]
            for s in succ:
                if s not in state: state[s]=set(out); work.append(s)
                elif not out<=state[s]: state[s]|=out; work.append(s)
    step()
    while True:
        tg=set()
        for p2 in range(a,end,4):
            if p2 not in ins: continue
            mn2,op2=ins[p2]
            if mn2.startswith('b') and mn2 not in('blr','bctr','bctrl','blrl'):
                mm=re.search(r'0x([0-9a-f]+)',op2)
                if mm:
                    t2=int(mm.group(1),16)
                    if a<=t2<end and t2 not in state: tg.add(t2)
            if mn2 in('b','blr','bctr') and p2+4<end and p2+4 not in state: tg.add(p2+4)
        tg={t for t in tg if t in ins}
        if not tg: break
        for t in tg: state[t]={'OTHER'}; work.append(t)
        step()
    return rets&{'ENTRY','CALL','TAILCALL'}, tails
rins,rtxt=parse('head_sbs.dis')
lab={}; cur=None
for l in open('head_sbs.dis',errors='replace'):
    l=l.rstrip('\n')
    if l.endswith(':') and not l.startswith(('/','(')): cur=l[:-1]; lab[cur]=None
    else:
        m=re.match(r'([0-9a-f]{8})\t',l)
        if m and cur and lab.get(cur) is None: lab[cur]=int(m.group(1),16)
starts=sorted(v for v in lab.values() if v is not None); nxt={starts[i]:starts[i+1] for i in range(len(starts)-1)}
fnstart=set(starts)
asm={}
for fn in ('decls.h','extra_decls.h'):
    for l in open(RDIR+fn):
        m=re.match(r'extern (?:[\w \*]+?) (\w+)\(.*?\)(?: asm\("([^"]+)"\))?;',l)
        if m and m.group(2): asm[m.group(1)]=m.group(2)
cand=[l.rstrip('\n').split('\t') for l in open(RDIR+'r3_live_ret_candidates.tsv')]
out=[];miss=0
for c in cand:
    name=c[1]; sym=asm.get(name) or ('_'+name if not name.startswith(('FUN_','_')) else name)
    a=lab.get(sym) or lab.get(name) or lab.get('_'+name)
    if a is None:
        parts=name.split('__') if not name.startswith('_') else [name]
        if len(parts)>=2 and all(parts):
            pat=re.compile(r'^__ZN[KV]?'+''.join(r'\d+'+re.escape(p) for p in parts)+r'[EC]')
        else:
            pat=re.compile(r'^__Z\d+'+re.escape(name.lstrip('_'))+r'[A-Z0-9]') 
        cands=[k for k in lab if pat.match(k)]
        if len(cands)==1: a=lab[cands[0]]
        elif len(cands)>1: out.append((name,c[2],c[4],'-','AMBIG',';'.join(cands)[:60])); continue
    if a is None: miss+=1; out.append((name,c[2],c[4],'-','NOTFOUND','')); continue
    live,tails=flow(rins,rtxt,a,nxt.get(a,a+int(c[3])),fnstart)
    sl=set(c[4].split('+'))
    v='SAME' if live==sl else ('SUB' if live<sl else 'OTHER')
    out.append((name,c[2],c[4],'+'.join(sorted(live)) or 'none',v,';'.join(sorted(tails))[:50]))
print('not found',miss); print(collections.Counter(o[4] for o in out))
open('r3flow_compare.tsv','w').write('\n'.join('\t'.join(o) for o in out)+'\n')
