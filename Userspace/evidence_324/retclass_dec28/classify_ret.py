#!/usr/bin/env python3
"""classify_ret.py (fork G, Dec 28): REAL-RETURN vs LEFTOVER/PASSTHROUGH for rows whose stock function defines r3 (need i) or f1 (need d) per ret_need_exact2.
usage: classify_ret.py ROWS.tsv OUT.tsv   (ROWS: corpus<TAB>name ...)
Evidence per row (all static, per-word, whole image):
 1 GL-API contract: GLEngine _gl*_Exec/_Comp/_CompExec entries with a void GL prototype -> LEFTOVER; non-void GL entries (glGenLists, glIsEnabled, glRenderMode, glGetError ...) and *_ListExec (return the next list node) -> REAL (dispatch contract).
 2 Return-path kinds (forward dataflow over the CFG): I = r3 still a copy of the incoming r3 (incl. `mr rX,r3` saved copies restored), C = result of a call, K = computed/loaded/constant. All exits I -> PASSTHROUGH (LEFTOVER).
 3 Direct callers in the image (bl F / tail b F): first r3 event on any path after the call: READ (consumer; a following call counts as READ of the argument) -> REAL-RETURN; callers that just return (blr) propagate to their own callers (cycle guarded).
 4 Address-taken (data word == entry, or code-materialised) -> indirect consumers unprovable -> UNDETERMINED (typed rerun) unless 1/2 decided.
 5 No consumer anywhere, not address-taken, not exported entry -> LEFTOVER (no consumer).  Exported/unreferenced -> UNDETERMINED.
f1 rows (need d) use the same procedure on f1."""
import sys,re,collections,bisect,struct,os
STRICT=os.environ.get('CLS_STRICT')=='1'   # calls do not count as reading r3 (a call's argument read is weak evidence)
sys.path.insert(0,'/home/sam/atiradeonx1000-kext-source/Tools/userspace'); sys.path.insert(0,'/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/retdef_dec28')
import retdef as R, fn_norm_diff as fnd
from capstone import *
MD=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
NONVOID={'GenLists','IsList','IsEnabled','RenderMode','GetError','IsTexture','AreTexturesResident','IsQuery','IsBuffer','MapBuffer','UnmapBuffer','IsShader','IsProgram','CreateShader','CreateProgram','GetUniformLocation','GetAttribLocation','IsFenceNV','TestFenceNV','IsFenceAPPLE','TestFenceAPPLE','IsRenderbufferEXT','IsFramebufferEXT','CheckFramebufferStatusEXT','IsVertexArrayAPPLE','AreProgramsResidentNV','IsProgramARB','IsProgramNV','IsOcclusionQueryNV','IsAsyncMarkerSGIX','FinishAsyncSGIX','PollAsyncSGIX','GenAsyncMarkersSGIX','GenFragmentShadersATI','GenSymbolsEXT','IsObjectBufferATI','NewObjectBufferATI','GetHandleARB','CreateProgramObjectARB','CreateShaderObjectARB','GetUniformLocationARB','GetAttribLocationARB','IsRenderbuffer','IsFramebuffer','CheckFramebufferStatus','ClientWaitSync','IsSync','FenceSync','MapBufferARB','UnmapBufferARB','IsBufferARB','IsQueryARB','AreTexturesResidentEXT','IsTextureEXT','GetPointerv_','GetString'}
class Corpus:
    def __init__(s,c):
        s.c=c; s.A=R.Analyzer(c); s.path=R.STOCK[c]
        s.starts=s.A.starts; s.fns=s.A.fns
        s.ins={}   # fn addr -> decoded dict
        for a in s.starts:
            sz=s.A.fns[a][1]; k=bisect.bisect_right(s.starts,a)
            if k<len(s.starts) and s.starts[k]-a>sz: sz=min(s.starts[k]-a,0x10000)
            s.ins[a]=(s.A.decode(a,sz) or {},a+sz)
        s.callers=collections.defaultdict(list)     # target -> [(fn addr, pc, kind)]
        for a,(ins,end) in s.ins.items():
            for pc,i in ins.items():
                if not i: continue
                m=i.mnemonic; t=R.target(i)
                if t is None or t not in s.fns: continue
                if R.is_call(i,pc) and t!=pc+4: s.callers[t].append((a,pc,'call'))
                elif m in('b','ba') and not (a<=t<end): s.callers[t].append((a,pc,'tail'))
        s.addrtaken=set()
        d=fnd.thin(s.path)
        starts=set(s.fns); s.slotoffs=collections.defaultdict(set)
        for name,vm,vs,fo,fs in fnd.segments(d):
            if name in('__PAGEZERO','__TEXT'): continue
            words=[struct.unpack('>I',d[o:o+4])[0] for o in range(fo,fo+min(fs,vs)-3,4)]
            for k,w in enumerate(words):
                if w in starts:
                    s.addrtaken.add(w)
                    j=k
                    while j>0 and (words[j-1] in starts or words[j-1]==0 or (0x1000<=words[j-1]<0x4000000 and False)): j-=1
                    s.slotoffs[w].add((k-j)*4)
        # PIC-materialised addresses: lis/addi or addis/addi pairs targeting a function are not tracked; text words in __TEXT const sections are covered by the loop above only outside __TEXT
        s.memo={}; s.icall=collections.defaultdict(list)   # slot offset -> [(fn, bctrl pc)]
        for a,(ins,end) in s.ins.items():
            pcs=sorted(p for p,i in ins.items() if i)
            for p in pcs:
                i=ins[p]
                if i.mnemonic in('bctrl',):
                    # look back for mtctr rX and the lwz rX,OFF(rY) feeding it
                    reg=None
                    for k in range(1,9):
                        b=ins.get(p-4*k)
                        if b and b.mnemonic=='mtctr': reg=b.op_str.strip(); mt=p-4*k; break
                    if not reg: continue
                    for k in range(1,9):
                        b=ins.get(mt-4*k)
                        if b and b.mnemonic=='lwz':
                            m=re.match(r'^(\w+),\s*(-?0x[0-9a-f]+|-?\d+)\((r\d+)\)$',b.op_str.strip())
                            if m and m.group(1)==reg: s.icall[int(m.group(2),16) if 'x' in m.group(2) else int(m.group(2))].append((a,p)); break
def reads(i,reg):
    """does instruction i READ reg (before any write)? returns (read, write)"""
    m=i.mnemonic.rstrip('.'); ops=[o.strip() for o in i.op_str.split(',')] if i.op_str else []
    regs=re.findall(r'\b(?:r|f)\d+\b',i.op_str)
    if R.is_call(i,0) or m in('bctr','bctrl'): return ((not STRICT) and (reg in('r3','r4','r5','r6','r7','r8','r9','r10') and reg[0]=='r' or reg[0]=='f' and int(reg[1:])<=13), True)
    if m=='blr' : return (True,False)
    if m.startswith(('st','cmp','fcmp','mt','b','tw','dcb','icb')) and not m.startswith('stw') or m.startswith('st'):
        return (reg in regs,False) if not (m.startswith('st') and re.search(r'u\b|ux',m) and False) else (reg in regs,False)
    w=R.writes_reg(i.mnemonic,i.op_str,reg)
    srcs=regs[1:] if ops and re.match(r'^(r|f)\d+$',ops[0]) else regs
    return (reg in srcs, w)
def consumed(cp,F,reg,seen=None):
    """True if some in-image caller path reads reg after calling F (or propagates through a returning caller to a reader)."""
    key=(F,reg)
    if key in cp.memo: return cp.memo[key]
    seen=seen or set()
    if key in seen: return False
    seen=seen|{key}; cp.memo[key]=False; res=False
    for (a,pc,kind) in cp.callers.get(F,[]):
        ins,end=cp.ins[a]
        if kind=='tail':
            if consumed(cp,a,reg,seen): res=True; break
            continue
        # call: walk forward from pc+4, all paths, first event on reg
        stack=[pc+4]; vis=set(); hit=False
        while stack and not hit:
            p=stack.pop()
            while p in ins and p not in vis:
                vis.add(p); i=ins[p]
                if i is None: break
                rd,wr=reads(i,reg)
                if i.mnemonic=='blr':
                    if consumed(cp,a,reg,seen): hit=True
                    break
                if rd and not (R.is_call(i,p) and False): hit=True; break
                if wr: break
                m=i.mnemonic; t=R.target(i)
                if m[0]=='b' and not R.is_call(i,p) and not R.is_ret(i):
                    if m.endswith('ctr'): break
                    if t is not None and a<=t<end:
                        stack.append(t)
                    elif t is not None:
                        if consumed(cp,t,reg,seen) if t in cp.fns else False: hit=True
                        break
                    if m in('b','ba'): break
                p+=4
        if hit: res=True; break
    cp.memo[key]=res; return res
def read_after(cp,a,pc,reg,seen):
    ins,end=cp.ins[a]; stack=[pc+4]; vis=set()
    while stack:
        p=stack.pop()
        while p in ins and p not in vis:
            vis.add(p); i=ins[p]
            if i is None: break
            rd,wr=reads(i,reg)
            if i.mnemonic=='blr':
                if consumed(cp,a,reg,seen): return True
                break
            if rd: return True
            if wr: break
            m=i.mnemonic; t=R.target(i)
            if m[0]=='b' and not R.is_call(i,p) and not R.is_ret(i):
                if m.endswith('ctr'): break
                if t is not None and a<=t<end: stack.append(t)
                elif t is not None:
                    if t in cp.fns and consumed(cp,t,reg,seen): return True
                    break
                if m in('b','ba'): break
            p+=4
    return False
def indirect_consumers(cp,F,reg):
    offs=cp.slotoffs.get(F,set()); sites=[]
    for o in offs:
        for (a,p) in cp.icall.get(o,[]):
            if read_after(cp,a,p,reg,set()): sites.append((o,a,p))
    return offs,sites
def exit_kinds(cp,F,reg):
    """forward dataflow of 'what is reg at each exit': I (copy of incoming), C (call result), K (computed)"""
    ins,end=cp.ins[F]; a=F
    IN={}; work=[]; kinds=set()
    copies0=frozenset([reg]) if reg=='r3' else frozenset()
    def push(pc,st):
        if pc not in ins or ins[pc] is None: return
        cur=IN.get(pc)
        if cur is None: IN[pc]=st; work.append(pc); return
        # join: copies = intersection, kind = union
        nc=(cur[0]&st[0], cur[1]|st[1], cur[2]&st[2])
        if nc!=cur: IN[pc]=nc; work.append(pc)
    # state = (set of regs holding incoming value, kind-set of reg, stack slots holding incoming)
    push(a,(frozenset([reg]),frozenset(['I']),frozenset()))
    while work:
        pc=work.pop(); i=ins[pc]; cps,kd,slots=IN[pc]; m=i.mnemonic.rstrip('.'); t=R.target(i)
        nxt=pc+4
        if R.is_ret(i):
            kinds|=set(kd) if reg in cps else (set(kd)-{'I'})|({'K'} if 'I' in kd else set())
            if m!='blr': push(nxt,(cps,kd,slots))
            continue
        ops=[o.strip() for o in i.op_str.split(',')] if i.op_str else []
        if R.is_call(i,pc):
            if t==pc+4: push(nxt,(cps,kd,slots)); continue
            push(nxt,(frozenset(),frozenset(['C']),slots)); continue
        if m[0]=='b':
            if m.endswith('ctr'): kinds|={'C'}; continue
            if t is None: continue
            if t<a or t>=end:
                kinds|=set(kd) if reg in cps else {'C'}
                if m not in('b','ba'): push(nxt,(cps,kd,slots))
                continue
            push(t,(cps,kd,slots))
            if m not in('b','ba'): push(nxt,(cps,kd,slots))
            continue
        ncps=set(cps); nkd=kd; nsl=set(slots)
        if m=='mr' and len(ops)==2 and re.match(r'^r\d+$',ops[0]):
            if ops[1] in cps: ncps.add(ops[0])
            else: ncps.discard(ops[0])
            if ops[0]==reg: nkd=frozenset(['I']) if ops[1] in cps else frozenset(['K'])
        elif m=='fmr' and len(ops)==2 and reg[0]=='f':
            if ops[1] in cps: ncps.add(ops[0])
            else: ncps.discard(ops[0])
            if ops[0]==reg: nkd=frozenset(['I']) if ops[1] in cps else frozenset(['K'])
        elif m in('stw','stfs','stfd','sth','stb') and len(ops)==2:
            mm=re.match(r'^(-?0x[0-9a-f]+|-?\d+)\(r1\)$',ops[1])
            if mm and ops[0] in cps: nsl.add(mm.group(1))
            elif mm: nsl.discard(mm.group(1))
        elif m in('lwz','lfs','lfd') and len(ops)==2:
            mm=re.match(r'^(-?0x[0-9a-f]+|-?\d+)\(r1\)$',ops[1])
            d=ops[0]
            if mm and mm.group(1) in nsl: ncps.add(d); 
            else: ncps.discard(d)
            if d==reg: nkd=frozenset(['I']) if (mm and mm.group(1) in nsl) else frozenset(['K'])
        else:
            for r in list(ncps):
                if R.writes_reg(i.mnemonic,i.op_str,r): ncps.discard(r)
            if R.writes_reg(i.mnemonic,i.op_str,reg): nkd=frozenset(['K'])
        push(nxt,(frozenset(ncps),frozenset(nkd),frozenset(nsl)))
    return kinds
GLAPI=re.compile(r'^_gl([A-Z]\w*?)_(Exec|Comp|CompExec|ListExec|IMM_Exec|STD_Exec|VBO_Exec|VAR_Exec|ListExec)$')
def classify(cp,name,reg):
    a=[x for x,(n,s) in cp.fns.items() if n==name]
    if not a: return ('UNDETERMINED','no function in table')
    F=a[0]
    m=GLAPI.match(name)
    if m and cp.c=='GLEngine':
        base=re.sub(r'(ARB|EXT|NV|ATI|APPLE|SGIX)$','',m.group(1))
        if m.group(2)=='ListExec': return ('REAL-RETURN','ListExec contract: returns the next list node (dispatch loop reads r3)') if reg=='r3' else ('UNDETERMINED','ListExec f1')
        if m.group(1) in NONVOID or base in NONVOID: return ('REAL-RETURN','non-void GL prototype (%s)'%m.group(1))
    if re.match(r'^__Zd[al]Pv|^__ZN.*D[0124]Ev$|^__ZN.*C[12]E',name) and reg=='r3': return ('LEFTOVER','C++ operator delete/dtor/ctor: void return by the ABI (r3 is leftover)')
    kinds=exit_kinds(cp,F,reg)
    cons=consumed(cp,F,reg)
    taken=F in cp.addrtaken
    ncall=len(cp.callers.get(F,[]))
    ev='exit kinds %s; in-image callers %d; consumer %s; address-taken %s'%(''.join(sorted(kinds)) or '-',ncall,'YES' if cons else 'no',taken)
    if m and cp.c=='GLEngine' and not cons: return ('LEFTOVER','void GL prototype entry (%s) and no in-image consumer; '%name+ev)
    if kinds and kinds<={'I'}: return ('LEFTOVER','PASSTHROUGH: %s is the incoming value at every return; '%reg+ev)
    if cons: return ('REAL-RETURN','a caller reads %s after the call; '%reg+ev)
    if taken:
        offs,sites=indirect_consumers(cp,F,reg)
        nsites=sum(len(cp.icall.get(o,[])) for o in offs)
        sites=[x for x in sites if x[0]>=8]
        if sites: return ('REAL-RETURN-POSSIBLE','possible indirect consumer: bctrl site(s) through vtable/table slot offset %s read %s (e.g. fn %x pc %x); '%(sorted(offs),reg,sites[0][1],sites[0][2])+ev)
        if offs and nsites>0 and not any(o in (0,) for o in offs): return ('LEFTOVER','address-taken slot offset %s: %d indirect call sites through that offset, none reads %s after the call; '%(sorted(offs),nsites,reg)+ev)
        return ('UNDETERMINED','address-taken (slot offsets %s, %d indirect sites); '%(sorted(offs),nsites)+ev)
    if ncall==0: return ('UNDETERMINED','no in-image caller (exported/unreferenced); '+ev)
    return ('LEFTOVER','all %d in-image callers ignore %s (first event write or none); '%(ncall,reg)+ev)
if __name__=='__main__':
    need={}
    for l in open('/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/retdef_dec28/ret_need_exact2.tsv'):
        q=l.rstrip('\n').split('\t')
        if not l.startswith('#'): need[(q[0],q[1])]=q
    rows=[l.rstrip('\n').split('\t')[:2] for l in open(sys.argv[1]) if l.strip() and not l.startswith('#')]
    CP={}; out=open(sys.argv[2],'w'); out.write('#row\tcorpus\tclass\tevidence\n')
    C=collections.Counter()
    for c,n in rows:
        if c not in CP: CP[c]=Corpus(c)
        e=need.get((c,n)); reg='r3' if (not e or e[6][0]=='i') else 'f1'
        try: cl,ev=classify(CP[c],n,reg)
        except Exception as ex: cl,ev='UNDETERMINED','classifier error %r'%ex
        C[(c,cl)]+=1; out.write('%s\t%s\t%s\t%s [%s]\n'%(n,c,cl,ev,reg))
    for k,v in sorted(C.items()): print(k,v)
