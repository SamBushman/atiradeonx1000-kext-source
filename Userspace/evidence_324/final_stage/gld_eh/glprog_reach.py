import re,bisect,collections,sys
syms=[]
for l in open('stock_nm.txt'):
    f=l.split()
    if len(f)==3: syms.append((int(f[0],16),f[2]))
syms.sort(); A=[a for a,_ in syms]; names=set(n for _,n in syms)
def fn(a):
    i=bisect.bisect_right(A,a)-1; return syms[i][1] if i>=0 else None
calls=collections.defaultdict(set); ind=collections.defaultdict(list)
for l in open('stock_text.txt'):
    m=re.match(r'^([0-9a-f]{8})\t(\S+)\s*(.*)$',l.rstrip('\n'))
    if not m: continue
    a=int(m.group(1),16); mn,op=m.group(2),m.group(3); cur=fn(a)
    if mn in('bl','bla','b'):
        t=re.search(r'symbol stub for: (\S+)',op)
        if t: calls[cur].add(t.group(1))
        else:
            h=re.match(r'0x([0-9a-f]+)',op.strip())
            if h:
                t=fn(int(h.group(1),16))
                if t!=cur or mn!='b': calls[cur].add(t)
            else:
                n=op.split()[0] if op.split() else ''
                if n and n!=cur: calls[cur].add(n)
    elif mn in ('bctrl','blrl','bctr'): ind[cur].append('%x'%a)
ent=['_glpPPShaderLinearize','_glpFreePPShaderLinearize','_glpPPShaderToProgram','_glpFreePPShaderToProgram','_glpUniformToFloat']
seen=set(); st=list(ent)
while st:
    f=st.pop()
    if f in seen: continue
    seen.add(f); st.extend(x for x in calls.get(f,()) if x)
print('reachable',len(seen))
print('external',sorted(x for x in seen if x not in names))
print('indirect',{f:ind[f] for f in sorted(seen) if ind.get(f)})
print('EH-ish',sorted(f for f in seen if re.search(r'throw|allocate_exc|Unwind|terminate|catch|cxa|_Znw|_Zna|operator',f)))
if len(sys.argv)>1: print(sorted(seen))
