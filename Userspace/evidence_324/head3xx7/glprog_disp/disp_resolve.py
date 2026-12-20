import re,bisect,sys,collections
def load_nm(p):
    s=[]
    for l in open(p):
        q=l.split()
        if len(q)==3 and re.match(r'[0-9a-f]{8}$',q[0]): s.append((int(q[0],16),q[2],q[1]))
    s.sort(); return s
def fnlist(p):
    d=collections.OrderedDict();cur=None
    for l in open(p,errors='replace'):
        l=l.rstrip('\n')
        m=re.match(r'([0-9a-f]{8})\t(\S+)\t?(.*)',l)
        if m:
            if cur is not None: d[cur].append((int(m.group(1),16),m.group(2),m.group(3).split(';')[0].strip()))
        else:
            m=re.match(r'(\S+):$',l)
            if m: cur=m.group(1); d[cur]=[]
    return d
def symoff(nm,st,a):
    i=bisect.bisect_right(st,a)-1
    return (nm[i][1],a-nm[i][0]) if i>=0 else ('?',a)
def sx(v): v&=0xffff; return v-0x10000 if v&0x8000 else v
def num(s): return int(s,0)
NAMES={}
def num(s):
    s=s.strip()
    if s in NAMES: return NAMES[s]
    return int(s,0)
def run(ins):
    class RR(dict):
        def __setitem__(s_,k,v):
            dict.__setitem__(s_,k,v); DEFS[k].add(v)
    R=RR();ev=[];SP={}
    DEFS=collections.defaultdict(set)   # R reg->const
    for a,mn,op in ins:
        o=[x.strip() for x in op.split(',')] if op else []
        def g(r): return R.get(r)
        try:
            if mn=='bcl': R['lr']=a+4
            elif mn=='mfspr' and o[1]=='lr' and 'lr' in R: R[o[0]]=R['lr']
            elif mn=='addis':
                base=0 if o[1]=='0' else g(o[1]); R[o[0]]=None if base is None else (base+(num(o[2])<<16))&0xffffffff
            elif mn=='addi' or mn=='li':
                if mn=='li': base=0;imm=o[1]
                else: base=0 if o[1]=='0' else g(o[1]); imm=o[2]
                R[o[0]]=None if base is None or not (re.match(r'-?(0x)?[0-9a-fA-F]+$',imm) or imm in NAMES) else (base+sx(num(imm)))&0xffffffff
                if mn=='addi' and o[1]!='0' and (re.match(r'-?(0x)?[0-9a-fA-F]+$',imm) or imm in NAMES): ev.append((a,'addi','%s(%s)'%(imm,o[1]),None if base is None else (base+sx(num(imm)))&0xffffffff))
            elif mn=='or' and len(o)==3 and o[1]==o[2]: R[o[0]]=g(o[1])
            elif mn=='lis': R[o[0]]=(num(o[1])<<16)&0xffffffff
            elif mn=='ori' and g(o[1]) is not None: R[o[0]]=g(o[1])|num(o[2])
            elif mn in('lwz','lbz','lhz','lha','stw','stb','sth','lfs','lfd','stfs','stfd','lwzu'):
                m=re.match(r'(-?0x[0-9a-f]+|-?\d+|[A-Za-z_][\w.$]*)\((r\d+)\)',o[1])
                if m and m.group(2)=='r1':
                    d=sx(num(m.group(1)))
                    if mn=='stw': SP[d]=g(o[0])
                    elif mn=='lwz': R[o[0]]=SP.get(d); continue
                if m:
                    d=sx(num(m.group(1)));b=g(m.group(2))
                    ev.append((a,mn,o[1],None if b is None else (b+d)&0xffffffff))
                if mn.startswith('l') and not mn.endswith('u'): R[o[0]]=None
            else:
                if o and re.match(r'r\d+$',o[0]) and mn not in('cmpw','cmpwi','cmplw','cmplwi','b','bl','bc','stw','stmw','mtspr','mtcrf'): R[o[0]]=None
        except Exception: pass
    global LAST_DEFS
    LAST_DEFS=DEFS
    out=[]
    for a,mn,t,e in ev:
        if e is None:
            m=re.match(r'(-?0x[0-9a-f]+|-?\d+|[A-Za-z_][\w.$]*)\((r\d+)\)',t); r=m.group(2); ds=DEFS.get(r,set())
            if len(ds)==1 and None not in ds: e=(list(ds)[0]+sx(num(m.group(1))))&0xffffffff
        out.append((a,mn,t,e))
    return out
