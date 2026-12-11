#!/usr/bin/env python3
"""reach.py STOCK.dylib NM_G INDEX [names...] - static reachability evidence for stock libGLProgrammability functions (#181).
Edges: bl/b/bc to a function entry; address constants built by lis/addis+addi/ori (incl. PIC base from bcl 20,31 + mfspr lr);
raw words in data sections equal to a function entry (vtables, function-pointer tables); exports; __mod_init_func."""
import sys,struct,bisect,re,collections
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
for l in open(sys.argv[2]):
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
call=collections.defaultdict(set); codeaddr=collections.defaultdict(set); dataref=collections.defaultdict(list); viastub=collections.defaultdict(set)
def scan(text):
    ta,ts,to=text[2],text[3],text[4]; cur=None; regs={}
    for a in range(ta,ta+ts,4):
        w=struct.unpack('>I',f[to+a-ta:to+a-ta+4])[0]; op=w>>26
        o=owner(a)
        if o!=cur: cur=o; regs={}
        if op in(18,16):
            aa=(w>>1)&1
            if op==18:
                d=w&0x03fffffc; d-= 0x4000000 if d&0x2000000 else 0
            else:
                d=None if (w&3)==3 else (w&0xfffc)-(0x10000 if w&0x8000 else 0)
            if d is not None and o is not None:
                t=(d if aa else a+d)&0xffffffff
                if t in names: call[t].add(o)
                elif stubtarget.get(t) in names: call[stubtarget[t]].add(o); viastub[stubtarget[t]].add(o)
            if op==16 and ((w>>21)&31)==20 and ((w>>16)&31)==31 and (w&1): regs['bcl']=a+4
        rd_=(w>>21)&31; ra=(w>>16)&31; imm=w&0xffff; simm=imm-0x10000 if imm&0x8000 else imm
        val=None
        if op==15:
            base=0 if ra==0 else regs.get(ra); val=None if base is None else ((simm<<16)+base)&0xffffffff; regs[rd_]=val
        elif op==14:
            base=0 if ra==0 else regs.get(ra); val=None if base is None else (base+simm)&0xffffffff; regs[rd_]=val
        elif op==24:
            v=regs.get(rd_); val=None if v is None else v|imm; regs[ra]=val
        elif op==25:
            v=regs.get(rd_); val=None if v is None else v|(imm<<16); regs[ra]=val
        elif op==31 and ((w>>1)&0x3ff)==444 and rd_==((w>>11)&31): regs[ra]=regs.get(rd_)
        elif op==31 and ((w>>1)&0x3ff)==339 and ((((w>>16)&31)|(((w>>11)&31)<<5))==8): regs[rd_]=regs.get('bcl')
        if val is not None and val in names and o is not None and val!=o: codeaddr[val].add(o)
for t_ in secs:
    if t_[1] in('__text','__textcoal_nt'): scan(t_)
# data scan
for sg,sn,sa,ss,so,fl in secs:
    if sn=='__text' or (fl&0xff)==1 or not so or sn in('__picsymbolstub1','__picsymbol_stub','__la_symbol_ptr','__textcoal_nt','__eh_frame'): continue
    for a in range(sa,sa+ss-3,4):
        v=struct.unpack('>I',f[so+a-sa:so+a-sa+4])[0]
        if v in names: dataref[v].append((sn,a))
# modinit
roots=set(a for a in exports if a in names)
for sg,sn,sa,ss,so,fl in secs:
    if sn=='__mod_init_func':
        for a in range(sa,sa+ss,4): roots.add(struct.unpack('>I',f[so+a-sa:so+a-sa+4])[0])
# reach over call + codeaddr edges; data-held function addrs listed separately
succ=collections.defaultdict(set)
for t,cs in call.items():
    for c in cs: succ[c].add(t)
for t,cs in codeaddr.items():
    for c in cs: succ[c].add(t)
seen=set(); q=list(roots)
while q:
    x=q.pop()
    if x in seen: continue
    seen.add(x); q.extend(succ[x]-seen)
datareach=set(); q=[t for t in dataref if t in seen or True]
import pickle
pickle.dump(dict(call=dict(call),viastub=dict(viastub),codeaddr=dict(codeaddr),dataref=dict(dataref),exports=exports,roots=roots,seen=seen,names=names,sizes=sizes),open('reach.pkl','wb'))
print('functions',len(names),'roots',len(roots),'reached-from-roots(no data edges)',len(seen),'data-held targets',len(dataref))
