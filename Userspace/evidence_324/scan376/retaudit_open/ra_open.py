#!/usr/bin/env python3
"""retaudit.py (fork H, Dec 19): for every CLOSED row, which return-type letters do ALL known fuzz ledgers give it (v/i/d/...), and does the STOCK function
define r3 (or f1) on a path to a blr?  r3 'D' = the last r3-writing instruction among the 12 before some blr/b?lr is a non-call write (li/lwz/add/...), 'C' = a bl (callee result left in r3), 'L' = none within the window.
Same for f1.  Static, no G5."""
import sys,os,re,glob,struct,csv,collections
sys.path.insert(0,'../wt/Tools/userspace')
import fn_norm_diff as f, capstone
MD=capstone.Cs(capstone.CS_ARCH_PPC,capstone.CS_MODE_32|capstone.CS_MODE_BIG_ENDIAN); MD.skipdata=True
STOCK={'GLEngine':'stock/GLEngine','GLDriver':'stock/gld_ATIRadeonX1000GLDriver','libGLProgrammability':'stock/libGLProgrammability.dylib','libGL':'stock/libGL.dylib','GA':'stock/ga_ATIRadeonX1000GA','VA':'stock/va_ATIRadeonX1000VADriver'}
CLOSED={'PROVEN-STATIC','PROVEN-SEMANTIC','VERIFIED-DIFFERENTIAL','DEVIATION-TESTED','TRACE-EQUIVALENT','FAULT-PATH-TESTED','CONSTANT-FOLDED-UNREACHABLE','FORCED-ARM-DATA-POKE'}
def corpus_of(fn):
    b=os.path.basename(fn)
    for k,c in (('full_ga','GA'),('full_gld','GLDriver'),('full_glprog','libGLProgrammability'),('full_libgl','libGL'),('full_va','VA')):
        if b.startswith(k): return c
    if 'gleng' in fn or b.startswith('led_') or 'ctx30' in b or 'plain' in b or fn.startswith('led/gleng'): return 'GLEngine'
    if 'fi_gld' in b or 'fi_sib' in b: return 'GLDriver'
    return None
T=collections.defaultdict(lambda: collections.defaultdict(set))   # corpus -> addr -> set(ret)
nled=0
for p in glob.glob('led/**/*.tsv',recursive=True):
    c=corpus_of(p)
    if not c: continue
    nled+=1
    for l in open(p,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if l.startswith('#') or len(q)<7: continue
        try: a=int(q[2],16)
        except: continue
        r=q[6].strip()[:1]
        if r: T[c][a].add(r)
W_NONE=('st','cmp','mt','b','tw','td','dcb','icb','sync','isync','eieio','cr','mcrf','nop','dst','lwarx','lwbrx_')
def dest(mn,op,reg):
    if not op: return None
    ops=[o.strip() for o in op.split(',')]
    if mn.startswith(W_NONE) and not mn.startswith(('stwcx',)) : return None
    if mn.startswith(('stwcx','stdcx')): return None
    if mn=='lmw':
        n=int(re.sub(r'\D','',ops[0]) or 99); return reg if reg=='r3' and n<=3 else None
    if mn in ('mtctr','mtlr','mr.x'): return None
    return ops[0]==reg
MEMO={}
def tgt(op):
    m=re.match(r'^(0x[0-9a-f]+)$',op.strip()); return int(m.group(1),16) if m else None
def analyse(corpus,addr,size,depth=0):
    key=(corpus,addr,depth)
    if key in MEMO: return MEMO[key]
    MEMO[key]=None
    try: raw=f.code(STOCK[corpus],addr,size)
    except SystemExit: return None
    ins=list(MD.disasm(raw,addr)); res={'r3':set(),'f1':set()}
    for k,i in enumerate(ins):
        mn=i.mnemonic
        if not (mn=='blr' or (mn.endswith('lr') and mn[0]=='b' and mn not in ('bl','blrl'))): continue
        for reg in ('r3','f1'):
            r='L'
            for x in reversed(ins[max(0,k-12):k]):
                if x.mnemonic in ('bl','bla'):
                    r='C'
                    t=tgt(x.op_str)
                    if t is not None and depth<3:
                        rr=analyse(corpus,t,300,depth+1)
                        if rr and 'D' in rr[reg]|set(): r='D*'
                        elif rr and rr[reg]<={'L'}: r='L*'
                    break
                if x.mnemonic in ('bctrl','blrl','bctr'): r='C'; break
                if dest(x.mnemonic,x.op_str,reg) is True:
                    r='D'
                    if x.mnemonic=='mr' and re.match(r'^%s,\s*%s$'%(reg,reg),x.op_str.replace(' ','')): r='L'
                    break
            res[reg].add(r)
    MEMO[key]=res
    return res
led=[r for r in csv.reader(open('../wt/Userspace/PROOF_LEDGER.tsv'),delimiter='\t') if r and not r[0].startswith('#')]
ext={}
for r in csv.reader(open('../wt/Userspace/proof_inputs/extent_all.tsv'),delimiter='\t'):
    if r and not r[0].startswith('#'):
        try: ext[(r[0],int(r[1],16))]=(int(r[3]),int(r[4]))
        except: pass
rows=[]; stat=collections.defaultdict(collections.Counter)
for r in led:
    c,n,a,sz,st=r[0],r[1],int(r[2],16),int(r[3]),r[5]
    if st in CLOSED or c!='GLDriver': continue
    stat[c]['closed']+=1
    ty=T[c].get(a,set())
    if not ty: stat[c]['no_ledger_type']+=1; continue
    e=ext.get((c,a)); end=max(sz,e[1] if e else 0); end=min(max(end,4),0x4000)
    res=analyse(c,a,end)
    if res is None: stat[c]['unreadable']+=1; continue
    allv = ty<= {'v'}
    anyv = 'v' in ty
    cls3=''.join(sorted(res['r3'])); clsf=''.join(sorted(res['f1']))
    rows.append((c,n,hex(a),st,''.join(sorted(ty)),cls3,clsf))
    if allv:
        stat[c]['typed_v']+=1
        if 'D' in res['r3']: stat[c]['v_r3_D']+=1
        elif 'D*' in res['r3']: stat[c]['v_r3_Dstar_callee_defines']+=1
        elif 'C' in res['r3']: stat[c]['v_r3_C_only_unresolved']+=1
        elif 'L*' in res['r3']: stat[c]['v_r3_Lstar_callee_void']+=1
        if 'D' in res['f1']: stat[c]['v_f1_D']+=1
    if (ty<= {'v','i'}) and 'D' in res['f1'] and 'd' not in ty and 'f' not in ty: stat[c]['vi_f1_D']+=1
    if 'i' in ty and not 'D' in res['r3'] and not 'C' in res['r3']: stat[c]['typed_i_but_r3_L']+=1
open('/home/sam/g5logs/g181/solo_idx/retaudit_gld_open.tsv','w').write('corpus\tname\taddr\tstate\tledger_ret\tr3\tf1\n'+'\n'.join('\t'.join(x) for x in rows)+'\n')
print('ledger files used',nled)
for c,s in sorted(stat.items()): print(c,dict(s))
