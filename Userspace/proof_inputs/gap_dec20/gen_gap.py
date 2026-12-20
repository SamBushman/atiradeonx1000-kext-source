#!/usr/bin/env python3
"""gen_gap.py (fork F, Dec 20): directed specs for G's coverage-gap rows (gapguard_b0_root.tsv, 166 GLEngine rows). Inputs: gap_guard_sources.tsv (gap_trace.py: each guard traced to argN or argN+field). Per row ONE func (2 alternatives): ctx = list/GL ctx of fam_gleng_compexec.spec with the traced ctx fields overridden by picks that straddle every compare immediate (imm-1, imm, imm+1, 0, 1, 0x8000, 0xffff, -1); args N>0 guarded by a compare get the same straddling pick; `addi rX,rS,K; cmplwi rX,imm` guards (enum range checks) pick (-K)+{0..imm+1}; fields of pointer args (argN+off, N>0) go in a per-row node type. Guards the trace could not resolve ('other:*'/const/call-result) are listed in gap_unresolved.tsv. Run WITHOUT FNFUZZ_LISTCTX."""
import os,re,sys,collections
sys.path.insert(0,os.path.expanduser('~/wt_perf_p2/Userspace/proof_inputs/fam_dec20')); import famlib
W=os.path.expanduser('~/wt_perf_p2/Userspace'); D=famlib.load(W+'/GLEngine/ppc')
src=[l.rstrip('\n').split('\t') for l in open('gap_guard_sources.tsv') if not l.startswith('#')]
base=open(W+'/proof_inputs/fam_dec20/fam_gleng_compexec.spec').read()
shared=re.sub(r'(?m)^# .*\n','',base.split('type CX_CTXA ')[0])
ctxA=re.search(r'type CX_CTXA .*?(?=type CX_CTXB )',base,re.S).group(0)
ctxA=ctxA.replace('  u16 0x4a10 0 65535\n','').replace('  u8 0x4df8 1 1\n','')
PTRN=re.compile(r'^(v|m|value|values|params|pointer|ptr|data|array|points|matrix|coords|string|names|equation|table|image|pixels|bitmap|lists|indices|textures|buffers|fences|programs|ids|src|dst|out|result|vector|vec|texCoord)$|(Ptr|Data|Array|Matrix|Points|Params|Values)$')
def num(s):
    try: return int(s,0)
    except: return None
guards=collections.defaultdict(list); unres=[]
for r in src:
    n=r[0]; s=r[5]
    if n not in D: continue
    imm=num(r[4]); w=r[6]
    m=re.match(r'arg(\d+)\+(0x[0-9a-f]+|-?\d+)$',s)
    a=re.match(r'arg(\d+)$',s); k=re.match(r'const:addi r\d+, (r\d+), (-?0x[0-9a-f]+|-?\d+)$',s)
    if m: guards[n].append(('field',int(m.group(1)),int(m.group(2),0),w,imm))
    elif a: guards[n].append(('arg',int(a.group(1)),None,w,imm))
    elif re.match(r'add:arg(\d+):(-?\d+)$',s):
        mm=re.match(r'add:arg(\d+):(-?\d+)$',s); guards[n].append(('addarg',int(mm.group(1)),int(mm.group(2)),w,imm))
    elif k: unres.append((n,r[1],'addi-const; arg unknown',s))
    else: unres.append((n,r[1],s,r[2]))
def straddle(imm,w):
    v=[]
    if imm is not None:
        for d in (-1,0,1): v.append((imm+d)&0xffffffff)
    v+= [0,1,0x8000,0xffff,0xffffffff]
    if w in('lha','lhz'): v=[x&0xffff for x in v]
    if w=='lbz': v=[x&0xff for x in v]
    out=[]
    for x in v:
        if x not in out: out.append(x)
    return out[:8]
out=['# Gap-row specs (fork F Dec 20, gen_gap.py) from G coverage_gap_guards + gap_trace.py. RUN WITHOUT FNFUZZ_LISTCTX. Not emulator-verified.',shared]
rowsout=[]
for n in sorted(guards):
    ps,ty,body=D[n]; fl=collections.defaultdict(list); al={}
    for kind,N,off,w,imm in guards[n]:
        if kind=='field': fl[(N,off,w)].extend(straddle(imm,w))
        elif kind=='addarg':
            K=off; im=imm if imm is not None else 4; al.setdefault(N,[]).extend([(-K+t)&0xffffffff for t in (-1,0,1,im-1,im,im+1)])
        else: al.setdefault(N,[]).extend(straddle(imm,w))
    def uniq(v):
        o=[]
        for x in v:
            if x not in o: o.append(x)
        return o[:8]
    # ctx type: base fields + overrides for N==0
    cn='GAP_CTX_%s'%re.sub(r'\W','_',n)
    lines=[ctxA.replace('CX_CTXA',cn).rstrip('\n')]
    for (N,off,w),v in sorted(fl.items()):
        if N!=0: continue
        v=uniq(v); fieldkind={'lha':'u16','lhz':'u16','lbz':'u8'}.get(w,None)
        lines.append('  %s 0x%x %s'%(('pick' if fieldkind is None else 'pick'),off,' '.join('0x%x'%x for x in v)) if fieldkind is None else '  pick 0x%x %s'%(off,' '.join('0x%x'%(x<<16 if w in('lha','lhz') else x<<24 if w=='lbz' else x) for x in v)))
    out.append('\n'.join(lines))
    nodetypes=[]
    for N in sorted({k[0] for k in fl if k[0]!=0}):
        tn='GAP_N%d_%s'%(N,re.sub(r'\W','_',n)); nl=['type %s 0x400'%tn]
        for (NN,off,w),v in sorted(fl.items()):
            if NN==N: nl.append('  pick 0x%x %s'%(off,' '.join('0x%x'%(x<<16 if w in('lha','lhz') else x<<24 if w=='lbz' else x) for x in uniq(v))))
        out.append('\n'.join(nl)); nodetypes.append((N,tn))
    ntm=dict(nodetypes)
    for alt in range(2):
        out.append('func %s\n  arg 0 ptr %s'%(n,cn))
        for i,p in enumerate(ps[1:],1):
            d=ty.get(p,'')
            if re.match(r'\s*(float|double)\b',d): continue
            if i in ntm: out.append('  arg %d ptr %s'%(i,ntm[i]))
            elif i in al: out.append('  arg %d pick %s'%(i,' '.join('0x%x'%x for x in uniq(al[i]))))
            elif '*' in d or PTRN.match(p): out.append('  arg %d ptr CX_DATA'%i)
            else: out.append('  arg %d pick 0 1 2 3 4 0x1700'%i)
    rowsout.append((n,len(guards[n]),','.join(sorted({'arg%d%s'%(g[1],('+0x%x'%g[2]) if g[2] is not None else '') for g in guards[n]}))))
open('fam_gap_gleng.spec','w').write('\n'.join(out)+'\n')
open('fam_gap_gleng.rows.tsv','w').write('#row\tn_guards_traced\tfields_args_driven\n'+''.join('%s\t%d\t%s\n'%x for x in rowsout))
open('gap_unresolved.tsv','w').write('#row\tleader\twhy\tdetail\n'+''.join('%s\t%s\t%s\t%s\n'%x for x in unres))
print(len(rowsout),'rows with traced guards;',len(unres),'unresolved guards;',len({u[0] for u in unres}-set(guards)),'rows with none traced')
import subprocess,sys;subprocess.check_call([sys.executable,'../fam_dec20/shortnames.py','fam_gap_gleng.spec'])  # names must be <=31 chars
