import sys,re,difflib
def fn(path,start):
    L=open(path).read().split('\n'); out=[]; on=False
    for l in L:
        if not l: continue
        a,_,rest=l.partition(' ')
        if int(a,16)==start: on=True
        if on:
            out.append((a,rest))
            if rest.startswith('blr') : break
    return out
def norm(r):
    m,_,ops=r.partition(' ')
    if m in('b','bl','beq','bne','bgt','blt','bge','ble') or m.startswith('b') and m not in('blr','bctr','bctrl'):
        return m
    ops=re.sub(r'\br\d+\b','R',ops); ops=re.sub(r'\bf\d+\b','F',ops); ops=re.sub(r'\bcr\d\b','C',ops)
    return m+' '+ops
t=fn('tiger_all.dis',int(sys.argv[1],16)); l=fn('leopard_all.dis',int(sys.argv[2],16))
print(len(t),len(l))
a=[norm(r) for _,r in t]; b=[norm(r) for _,r in l]
for tag,i1,i2,j1,j2 in difflib.SequenceMatcher(None,a,b,autojunk=False).get_opcodes():
    if tag!='equal':
        print(tag,'T',[x for x in t[i1:i2]][:12],'\n   L',[x for x in l[j1:j2]][:12])
