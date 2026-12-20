import re,collections,sys
S=[];cur=None
for l in open('audit_dis/stock_gleng_GLEngine.dis',errors='replace'):
    l=l.rstrip('\n'); m=re.match(r'^(\S+):$',l)
    if m: cur=m.group(1); continue
    q=l.split('\t')
    if cur and len(q)>1:
        try: a=int(q[0],16)
        except: continue
        S.append((a,cur,q[1],q[2].split(';')[0].strip() if len(q)>2 else '', l))
def uses_r3_src(m,o):
    ops=[x.strip() for x in o.split(',')]
    if m in ('blr','bctrl','bctr') : return m=='bctrl'  # indirect call reads r3 as arg
    if m in ('bl','bla'): return 'ARG'      # direct call: r3 may be an argument
    if m.startswith('b') and m not in ('bl',): return False
    if m.startswith(('st','cmp','mt','tw')) or m in ('stfs','stfd'): return bool(re.search(r'\br3\b',o))
    if m.startswith(('lwz','lbz','lhz','lha','lfs','lfd','lwa')): return bool(re.search(r'\(r3\)',o))
    return any(re.fullmatch(r'r3',x) or re.search(r'\(r3\)',x) for x in ops[1:])
def writes_r3(m,o):
    ops=[x.strip() for x in o.split(',')]
    if m.startswith(('st','cmp','mt','b','tw')): return False
    return bool(ops) and ops[0]=='r3'
out=[]
for i,(a,fn,m,o,l) in enumerate(S):
    if not (m in('bl','b') and re.search(r'^_gl\w*_Exec$',o)): continue
    kind='tail' if m=='b' else 'call'
    st='unknown'
    if kind=='tail': st='TAIL (caller returns it)'
    else:
        for j in range(i+1,min(i+25,len(S))):
            a2,f2,m2,o2,_=S[j]
            if f2!=fn: break
            u=uses_r3_src(m2,o2)
            if u is True: st='READ'; break
            if u=='ARG': st='clobbered-by-next-call (args r3? check)'; break
            if writes_r3(m2,o2): st='overwritten'; break
            if m2=='blr': st='falls-to-return(r3 left)'; break
            if m2=='b' or (m2.startswith('b') and m2 not in('bl','blr','bctrl','bctr')): 
                # branch: stop scanning (conservative)
                pass
    out.append((fn,hex(a),o,kind,st))
c=collections.Counter(x[4] for x in out); print(c)
for r in out:
    if r[4] not in ('overwritten',): print(*r)
