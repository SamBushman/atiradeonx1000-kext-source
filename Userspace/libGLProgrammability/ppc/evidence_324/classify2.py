#!/usr/bin/env python3
"""r3_callers_read2.py STOCK.dylib NM INDEX DIS CANDIDATES - r3_callers_read.py with call sites decoded from the binary (incl. stubs), because the .dis prints symbol names for internal calls and the text-based tool reported NODIRECT for every row (#324). Verdict READ / NOTREAD / NODIRECT."""
#!/usr/bin/env python3
"""reach.py STOCK.dylib NM_G INDEX [names...] - static reachability evidence for stock libGLProgrammability functions (#181).
Edges: bl/b/bc to a function entry; address constants built by lis/addis+addi/ori (incl. PIC base from bcl 20,31 + mfspr lr);
raw words in data sections equal to a function entry (vtables, function-pointer tables); exports; __mod_init_func."""
import sys,struct,bisect,re,collections
DIS=sys.argv[4]; CAND=sys.argv[5]
f=open(sys.argv[1],'rb').read()
if f[:4]==b'\xca\xfe\xba\xbe':
    n=struct.unpack('>I',f[4:8])[0]
    for i in range(n):
        ct,cs,off,sz,al=struct.unpack('>5I',f[8+20*i:28+20*i])
        if ct==18: f=f[off:off+sz]; break
magic,ct,cs,ft,nc,sc,fl=struct.unpack('>7I',f[:28]); off=28
secs=[]; 
for _ in range(nc):
    cmd,cl=struct.unpack('>2I',f[off:off+8])
    if cmd==1:
        seg=f[off+8:off+24].rstrip(b'\0').decode(); vm,vs,fo,fs,mp,ip,ns,fg=struct.unpack('>8I',f[off+24:off+56]); o=off+56
        for _ in range(ns):
            sn=f[o:o+16].rstrip(b'\0').decode(); sg=f[o+16:o+32].rstrip(b'\0').decode(); a,s,fo2,al,ro,nr,fl2,r1,r2=struct.unpack('>9I',f[o+32:o+68]); secs.append((sg,sn,a,s,fo2,fl2)); o+=68
    off+=cl
def rd(a):
    for sg,sn,sa,ss,so,fl in secs:
        if sa<=a<sa+ss and (fl&0xff)!=1 and so: return struct.unpack('>I',f[so+a-sa:so+a-sa+4])[0]
fn=sorted((int(a,16),int(s),n) for a,s,n in (l.rstrip('\n').split('\t') for l in open(sys.argv[3])))
st=[x[0] for x in fn]; names={x[0]:x[2] for x in fn}; sizes={x[0]:x[1] for x in fn}
def owner(a):
    i=bisect.bisect_right(st,a)-1
    return st[i] if i>=0 and a<st[i]+fn[i][1] else None
exports={}
for l in []:
    m=re.match(r'([0-9a-f]{8}) [TtSsDdAaIi] (\S+)',l)
    if m: exports[int(m.group(1),16)]=m.group(2)
stubcell={}
def u32(sec,a): return struct.unpack('>I',f[sec[4]+a-sec[2]:sec[4]+a-sec[2]+4])[0]
for sec in secs:
    if sec[1] in('__picsymbolstub1','__picsymbol_stub'):
        for sa in range(sec[2],sec[2]+sec[3],32):
            r={}; 
            for k in range(8):
                w=u32(sec,sa+4*k); op=w>>26; rd_=(w>>21)&31; ra=(w>>16)&31; imm=w&0xffff; simm=imm-0x10000 if imm&0x8000 else imm
                if op==16 and (w&1): r['b']=sa+4*k+4
                elif op==31 and ((w>>1)&0x3ff)==339 and ((((w>>16)&31)|(((w>>11)&31)<<5))==8) and 'b' in r and rd_!=0: r[rd_]=r['b']
                elif op==15 and ra in r: r[rd_]=(r[ra]+(simm<<16))&0xffffffff
                elif op in(32,33) and ra in r: stubcell[sa]=(r[ra]+simm)&0xffffffff
cellval={}
for sec in secs:
    if sec[1]=='__la_symbol_ptr':
        for a in range(sec[2],sec[2]+sec[3],4): cellval[a]=struct.unpack('>I',f[sec[4]+a-sec[2]:sec[4]+a-sec[2]+4])[0]
stubtarget={sa:cellval.get(c) for sa,c in stubcell.items()}

sites=collections.defaultdict(list)
for t_ in secs:
    if t_[1] in('__text','__textcoal_nt'):
        ta,ts,to=t_[2],t_[3],t_[4]
        for a in range(ta,ta+ts,4):
            w=struct.unpack('>I',f[to+a-ta:to+a-ta+4])[0]
            if w>>26 in (18,) and (w&1) and not (w>>1)&1:
                d=w&0x03fffffc; d-= 0x4000000 if d&0x2000000 else 0; t=(a+d)&0xffffffff
                if t in names: sites[t].append(a)
                elif stubtarget.get(t) in names: sites[stubtarget[t]].append(a)
ins={}
for l in open(DIS,errors='replace'):
    m=re.match(r'([0-9a-f]{8})\t(\S+)\t?(.*)',l.rstrip('\n'))
    if m: ins[int(m.group(1),16)]=(m.group(2),m.group(3).split(';')[0].strip())
def regs(op): return [int(x) for x in re.findall(r'\br(\d+)\b',op)]
def reads_r3(mn,op):
    ops=[o.strip() for o in op.split(',')] if op else []
    if mn.startswith(('st','cmp','mt','tw','td')): return 3 in regs(op)
    if mn=='blr' or mn=='bctrl': return True
    if mn=='bl' or mn.startswith('b'): return False
    return any(3 in regs(o) for o in ops[1:]) or (mn in('rlwimi',) and 3 in regs(ops[0]))
def wr3(mn,op):
    ops=[o.strip() for o in op.split(',')] if op else []
    if not ops or mn.startswith(('st','cmp','mt','b','tw','td')): return False
    return ops[0]=='r3'

def readers(addr):
    out=[]
    for c in sites.get(addr,[]):
        pc=c+4; res=None
        for _ in range(40):
            if pc not in ins: break
            mn,op=ins[pc]
            if reads_r3(mn,op): res=(pc,mn,op); break
            if wr3(mn,op) or mn in('bl','bctrl'): break
            if mn in('b','blr'): break
            pc+=4
        out.append((c,res))
    return out
memo={}
def consumed(a,stack=()):
    # returns (verdict, evidence) verdict in USED, PASSTHRU_UNKNOWN(exported/no caller), UNUSED
    if a in memo: return memo[a]
    if a in stack: return ('UNUSED','cycle')
    ev=[]; v='UNUSED'
    for c,res in readers(a):
        if not res: continue
        pc,mn,op=res
        if mn=='blr':
            o=owner(c)
            if o is None: ev.append('blr in ?@%x'%c); v='UNKNOWN' if v=='UNUSED' else v; continue
            if not sites.get(o): ev.append('blr in %s (no direct caller)'%names[o]); v='UNKNOWN' if v=='UNUSED' else v; continue
            sv,se=consumed(o,stack+(a,))
            if sv=='USED': v='USED'; ev.append('via %s: %s'%(names[o],se)); 
            elif sv=='UNKNOWN' and v=='UNUSED': v='UNKNOWN'; ev.append('via %s: %s'%(names[o],se))
        else:
            v='USED'; ev.append('%x %s %s in %s'%(pc,mn,op,names.get(owner(c),'?')))
    memo[a]=(v,'; '.join(ev[:3])); return memo[a]

import subprocess
exp=set()
for l in subprocess.run(['nm','-g',sys.argv[1]],capture_output=True,text=True).stdout.splitlines() if False else []: pass
# data words equal to function entries
dataref=set()
fnset=set(st)
for sg,sn,sa,ss,so,fl2 in secs:
    if sn in ('__data','__const','__const_coal','__DATA','__nl_symbol_ptr','__la_symbol_ptr','__gcc_except_tab','__const_data') or (sg=='__DATA'):
        for k in range(0,ss-3,4):
            w=struct.unpack('>I',f[so+k:so+k+4])[0]
            if w in fnset: dataref.add(w)
expaddrs=set(int(l.split()[0],16) for l in open(sys.argv[2]) if len(l.split())==3 and l.split()[1]=='T')
rows=[]
for l in open(CAND):
    fl=l.rstrip('\n').split('\t'); a=int(fl[2],16)
    v,e=consumed(a)
    rows.append((fl[1],fl[2],fl[8],len(sites.get(a,[])),a in expaddrs,a in dataref,v,e[:80]))
import collections
c=collections.Counter()
for r in rows:
    c[(r[2],'EXP' if r[4] else '-','DATA' if r[5] else '-',r[6])]+=1
for k,v in sorted(c.items()): print(v,k)
open('classify.tsv','w').write('\n'.join('\t'.join(map(str,r)) for r in rows)+'\n')
