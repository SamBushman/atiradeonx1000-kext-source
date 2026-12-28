#!/usr/bin/env python3
"""retdef.py (fork G, Dec 28): EXACT return-register definedness of r3 and f1 for every function of the stock PPC images.
Per function: forward must/may dataflow over the per-word-decoded CFG. State per register = subset of {U,W,C}:
  U = value still the incoming one (untouched), W = written by a non-call instruction, C = result of a call (bl/bctrl/blrl, tail call, unresolved).
At every return (blr, conditional blr, branch to an out-of-line epilogue stub that ends in blr) the states are joined.
Verdict per register: never (only U at every return), always (U in no return state), some (U and a definition both reach returns).
Direct calls are interprocedural: callee summary never -> call is transparent for that register; always -> C; some -> {U,C}; unknown/external/indirect -> C.
Switch tables (bctr that is not a tail call) are over-approximated: edges to every orphan block leader (flag SWITCH).
usage: retdef.py OUT.tsv [corpus ...]    (stock images: proof_ledger/stock_dir; function lists: proof_ledger/wt/.../static/*.tsv)"""
import sys,os,re,struct,collections
sys.path.insert(0,'/home/sam/atiradeonx1000-kext-source/Tools/userspace')
import fn_norm_diff as fnd
from capstone import *
MD=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
SD='/home/sam/g5logs/proof_ledger/stock_dir/'
STOCK={'GLEngine':SD+'gleng_GLEngine','GLDriver':SD+'gld_ATIRadeonX1000GLDriver','libGLProgrammability':SD+'libGLProgrammability.dylib','libGL':SD+'libGL.dylib','GA':SD+'ga_ATIRadeonX1000GA','VA':SD+'va_ATIRadeonX1000VADriver'}
STATIC='/home/sam/g5logs/proof_ledger/wt/Userspace/proof_inputs/static/%s.tsv'
NOWRITE=('st','cmp','fcmp','mt','b','tw','td','dcb','icb','sync','isync','eieio','cr','mcrf','nop','dst','dss','lwsync','ptesync','eciwx','ecowx','stvx','lvsl_','twi','tdi','sc','rfi','trap')
import os
OPT=os.environ.get('RETDEF_OPT')=='1'   # optimistic: unresolved callees / indirect tail calls do not define r3,f1 (used to split definite vs unresolved-only)
class Fn: pass
def writes_reg(mn,op,reg):
    """True if instruction (non-branch) writes `reg` (a GPR/FPR name)."""
    mn=mn.rstrip('.')
    if mn in ('mr','fmr'):
        ops=[o.strip() for o in op.split(',')]
        if len(ops)==2 and ops[0]==ops[1]: return False
    ops=[o.strip() for o in op.split(',')] if op else []
    if not ops: return False
    if mn.startswith('st'):
        if mn.endswith(('u','ux','ufs','ufd')) or mn in('stwu','stbu','sthu','stfsu','stfdu','stwux','stbux','sthux','stfsux','stfdux'):
            m=re.search(r'\((r\d+)\)',op); 
            if m and m.group(1)==reg: return True
            if mn.endswith('ux') and len(ops)>=3 and ops[1]==reg: return True
        return False
    if mn.startswith(NOWRITE) and not mn.startswith(('stw','lwarx','mfc','mfs','mfl','mfm','mff','mfv','mftb')): return False
    if mn=='lmw':
        n=int(re.sub(r'\D','',ops[0])); return reg.startswith('r') and int(reg[1:])>=n
    if mn.startswith('l') and re.match(r'l(b|h|w|f)(z|a)?(u|ux)?$|l(bz|hz|ha|wz)u',mn) and 'u' in mn[2:]:
        m=re.search(r'\((r\d+)\)',op)
        if m and m.group(1)==reg: return True
        if mn.endswith('ux') and len(ops)>=3 and ops[1]==reg: return True
    return ops[0]==reg
def is_ret(i): return i.mnemonic in('blr','bclr') or (i.mnemonic.endswith('lr') and i.mnemonic[0]=='b' and i.mnemonic not in('bl','blrl','bctrl'))
def is_call(i,pc): 
    m=i.mnemonic
    if m in('bctrl','blrl') or m.endswith('ctrl') or m=='bcctrl': return True
    if m in('bl','bla') or (m[0]=='b' and m.endswith('l') and m not in ('blr',) and not m.endswith('lr') and not m.endswith('ctr') and m not in ('b','bla')):
        return True
    return False
def target(i):
    m=re.search(r'0x[0-9a-f]+',i.op_str); return int(m.group(0),16) if m else None
class Img:
    def __init__(s,path): s.path=path; s.cache={}
    def words(s,addr,size):
        try: return fnd.code(s.path,addr,size)
        except SystemExit: return None
class Analyzer:
    def __init__(s,corpus):
        s.corpus=corpus; s.img=Img(STOCK[corpus]); s.memo={}; s.inprog=set()
        s.fns={}
        for l in open(STATIC%corpus):
            q=l.rstrip('\n').split('\t')
            if l.startswith('#') or len(q)<4: continue
            try: s.fns[int(q[2],16)]=(q[1],int(q[3]))
            except: pass
        s.starts=sorted(s.fns)
    def decode(s,addr,size):
        raw=s.img.words(addr,size)
        if raw is None: return None
        ins={}
        for k in range(0,len(raw)//4*4,4):
            r=list(MD.disasm(raw[k:k+4],addr+k))
            ins[addr+k]=r[0] if r else None
        return ins
    def summary(s,addr):
        """(r3 verdict set, f1 verdict set, flags) for a function entry; None entry -> unknown."""
        if addr in s.memo: return s.memo[addr]
        if addr in s.inprog or addr not in s.fns: return None
        s.inprog.add(addr)
        res=s.analyse(addr)
        s.inprog.discard(addr); s.memo[addr]=res; return res
    def stub_effect(s,t,reg):
        """effect of branching to out-of-range target t treated as epilogue stub: returns 'ret' state ops or None (tail call)"""
        raw=s.img.words(t,200)
        if raw is None: return None
        seq=[]
        for k in range(0,len(raw)//4*4,4):
            r=list(MD.disasm(raw[k:k+4],t+k))
            if not r: return None
            i=r[0]
            if is_ret(i) and i.mnemonic=='blr': return seq
            if is_call(i,t+k) or i.mnemonic[0]=='b': return None
            seq.append(i)
        return None
    def analyse(s,addr):
        name,size=s.fns[addr]
        import bisect
        k=bisect.bisect_right(s.starts,addr)
        if k<len(s.starts) and s.starts[k]-addr>size: size=min(s.starts[k]-addr,0x10000)   # table sizes can stop before the epilogue; run to the next function start
        ins=s.decode(addr,size)
        flags=set()
        if not ins: return ({'r3':set(),'f1':set()},{'NODATA'})
        end=addr+size
        regs=('r3','f1')
        IN={}   # pc -> {reg:set}
        work=[]
        def push(pc,st):
            if pc not in ins or ins[pc] is None: return
            cur=IN.get(pc)
            if cur is None: IN[pc]={r:set(st[r]) for r in regs}; work.append(pc); return
            ch=False
            for r in regs:
                if not st[r]<=cur[r]: cur[r]|=st[r]; ch=True
            if ch: work.append(pc)
        rets={'r3':set(),'f1':set()}
        init={'r3':{'U'},'f1':{'U'}}
        push(addr,init)
        orphan_done=set()
        sw_states=[]
        def run():
            while work:
                pc=work.pop()
                i=ins[pc]; st={r:set(IN[pc][r]) for r in regs}; mn=i.mnemonic
                nxt=pc+4
                if is_ret(i):
                    for r in regs: rets[r]|=st[r]
                    if mn=='blr': continue   # unconditional return
                    push(nxt,st); continue
                t=target(i)
                if is_call(i,pc):
                    if t is not None and t==pc+4:   # PIC thunk
                        push(nxt,st); continue
                    summ=None
                    if t is not None and not mn.endswith('ctrl') and mn not in('bctrl','blrl'):
                        summ=s.summary(t)
                    ns={}
                    for r in regs:
                        if summ is None: ns[r]=set(st[r]) if OPT else {'C'}
                        else:
                            v=summ[0][r]
                            if not v: ns[r]=set(st[r]) if s.fns[t][1]<=0x40 else {'C'}   # tiny no-blr body = save/restore millicode falling into a later symbol: transparent; otherwise treat as defined
                            elif v=={'U'}: ns[r]=set(st[r])
                            elif 'U' in v: ns[r]=set(st[r])|{'C'}
                            else: ns[r]={'C'}
                    if summ is None: flags.add('CALL_UNKNOWN')
                    elif any(v for v in ()): pass
                    push(nxt,ns); continue
                if mn[0]=='b':
                    if mn in('bctr','bcctr') or mn.endswith('ctr'):
                        # tail call via ctr or switch: decide by preceding mtctr+lwzx pattern
                        back=[ins.get(pc-4*k) for k in range(1,9)]
                        sw=any(b is not None and b.mnemonic in('lwzx','lwzux') for b in back) and any(b is not None and b.mnemonic=='mtctr' for b in back)
                        if sw: flags.add('SWITCH'); sw_states.append(st); 
                        else:
                            for r in regs: rets[r]|=(st[r] if OPT else {'C'}); flags.add('TAILCALL_IND')
                        if mn!='bctr' and mn!='bcctr' or mn.startswith('bc') and mn!='bctr': push(nxt,st)
                        continue
                    if t is None: flags.add('BADBR'); continue
                    uncond=mn in('b','ba')
                    if t<addr or t>=end:
                        # out-of-function branch: epilogue stub or tail call
                        eff=s.stub_effect(t,None)
                        ns={r:set(st[r]) for r in regs}
                        if eff is not None:
                            for x in eff:
                                for r in regs:
                                    if writes_reg(x.mnemonic,x.op_str,r): ns[r]={'W'}
                            for r in regs: rets[r]|=ns[r]
                            flags.add('EPILOGUE_STUB')
                        else:
                            summ=s.summary(t) if t in s.fns else None
                            for r in regs:
                                if summ is None: rets[r]|=(st[r] if OPT else {'C'})
                                else:
                                    v=summ[0][r]
                                    if not v or v=={'U'}: rets[r]|=st[r] if v else {'C'}
                                    elif 'U' in v: rets[r]|=st[r]|{'C'}
                                    else: rets[r]|={'C'}
                            flags.add('TAILCALL')
                        if not uncond: push(nxt,st)
                        continue
                    push(t,st)
                    if not uncond: push(nxt,st)
                    continue
                for r in regs:
                    if writes_reg(mn,i.op_str,r): st[r]={'W'}
                push(nxt,st)
        run()
        # switch tables: over-approximate edges to orphan leaders until fixpoint
        for _ in range(8):
            if not sw_states: break
            leaders=[]
            pcs=sorted(p for p in ins if ins[p] is not None)
            prevterm=True
            for p in pcs:
                i=ins[p]
                if p not in IN and p!=addr:
                    prev=ins.get(p-4)
                    if prev is None or prev.mnemonic in('b','ba','blr','bctr') or (prev is not None and is_ret(prev) and prev.mnemonic=='blr') or p in orphan_done:
                        if p not in orphan_done: leaders.append(p)
            if not leaders: break
            j={r:set() for r in regs}
            for st in sw_states:
                for r in regs: j[r]|=st[r]
            for p in leaders:
                orphan_done.add(p); push(p,j)
            n0=len(sw_states); run()
            if len(sw_states)==n0 and not work: 
                pass
        if not rets['r3'] and not rets['f1']: flags.add('NORET')
        return (rets,flags)
def verdict(v):
    if not v: return 'none'
    if v=={'U'}: return 'never'
    if 'U' not in v: return 'always'
    return 'some'
def main():
    out=sys.argv[1]; cs=sys.argv[2:] or list(STOCK)
    with open(out,'w') as fo:
        fo.write('#corpus\tname\taddr\tsize\tr3\tr3kinds\tf1\tf1kinds\tflags\n')
        for c in cs:
            A=Analyzer(c); n=0
            for a in A.starts:
                r=A.summary(a)
                if r is None:
                    fo.write('%s\t%s\t%#x\t%d\tERR\t-\tERR\t-\tANALYSIS-CYCLE\n'%(c,A.fns[a][0],a,A.fns[a][1])); continue
                rets,fl=r
                k=lambda v:''.join(sorted(x for x in v if x!='U')) or '-'
                fo.write('%s\t%s\t%#x\t%d\t%s\t%s\t%s\t%s\t%s\n'%(c,A.fns[a][0],a,A.fns[a][1],verdict(rets['r3']),k(rets['r3']),verdict(rets['f1']),k(rets['f1']),','.join(sorted(fl)) or '-'))
                n+=1
            print(c,n,file=sys.stderr)
if __name__=='__main__': main()
