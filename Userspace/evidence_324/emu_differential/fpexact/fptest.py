import fpexact, collections, sys
st=collections.defaultdict(lambda:[0,0]); bad=collections.defaultdict(list)
def kind(b):
    e=(b>>52)&0x7ff; m=b&0xfffffffffffff
    if e==0x7ff: return 'nan' if m else 'inf'
    if e==0: return 'zero' if m==0 else 'den'
    return 'fin'
for l in open('native_fp.txt'):
    p=l.split()
    op=p[0]; rm=int(p[1]); ops=[int(x,16) for x in p[2:5]]; res=int(p[6],16)
    if op not in ('fadd','fsub','fmul','fdiv','fmadd','fmsub','fnmadd','fnmsub','fadds','fsubs','fmuls','fdivs','fmadds','fmsubs','fnmadds','fnmsubs','fsqrt','fsqrts','frsp'): continue
    try: m=fpexact.model(op,rm,ops)
    except Exception as e: m=None
    st[op][1]+=1
    if m==res: st[op][0]+=1
    elif len(bad[op])<3: bad[op].append((rm,[hex(x) for x in ops],hex(res),hex(m) if m is not None else None))
for op,(a,n) in sorted(st.items()): print('%-8s %4d/%4d'%(op,a,n), bad[op][:2] if a<n else '')
