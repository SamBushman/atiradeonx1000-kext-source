#!/usr/bin/env python3
# disp_norm.py OLD_IMG NEW_IMG NAMES_FILE [OUT]  (fork H, Dec 19, coordinator-ordered): mechanical displacement-to-symbol normalisation
# for the head3xx7 'displacement-only' changed functions. For each function (nm address in each image, size = next nm symbol in that image):
#   * the two instruction streams must have equal length;
#   * every word pair must be bit-equal, OR differ only in the low 16 bits of a D-form instruction (opcodes 7,8,12-15,24-29 arithmetic/logical, 32-55 load/store)
#     (branch words may differ only if they are direct bl/b/bc whose resolved target is the same callee name + offset: handled via nm lookup);
#   * for every differing D-form word the effective address (EA = value of the base register + sign-extended displacement) must be computable by
#     the straight-line tracker below (bcl 20,31 / mflr / addis / addi / ori chains, per image) AND resolve to the same (data symbol, offset) in both images.
# The tracker invalidates the target register of every instruction it does not model. A function passes only if EVERY differing word resolves; any
# word it cannot resolve makes the function FAIL (no carry). Output: name, size_old, size_new, ndiff_words, nresolved, verdict.
import sys,struct,subprocess,re,bisect
old,new,names=sys.argv[1:4]; out=open(sys.argv[4],'w') if len(sys.argv)>4 else sys.stdout
def seg(img):
    t=subprocess.run(['otool','-l',img],capture_output=True,text=True).stdout
    m=re.search(r'segname __TEXT\s+vmaddr (0x[0-9a-f]+)\s+vmsize (0x[0-9a-f]+)\s+fileoff (\d+)',t)
    return int(m.group(1),16),int(m.group(3))
def nmtab(img):
    t=subprocess.run(['nm','-n',img],capture_output=True,text=True).stdout
    S=[]
    for l in t.splitlines():
        p=l.split()
        if len(p)==3 and re.match(r'^[0-9a-f]+$',p[0]): S.append((int(p[0],16),p[1],p[2]))
    return S
class Img:
    def __init__(s,path):
        s.d=open(path,'rb').read(); s.vm,s.fo=seg(path); s.S=nmtab(path); s.A=[a for a,_,_ in s.S]
        s.f={n:(a,t) for a,t,n in s.S}
    def word(s,a): o=a-s.vm+s.fo; return struct.unpack('>I',s.d[o:o+4])[0]
    def sym(s,ea):
        i=bisect.bisect_right(s.A,ea)-1
        if i<0: return None
        a,t,n=s.S[i]; return (n,ea-a)
    def size(s,name):
        a,t=s.f[name]; i=bisect.bisect_right(s.A,a)
        j=i
        while j<len(s.A) and s.A[j]==a: j+=1
        return (s.A[j]-a) if j<len(s.A) else 0
def sx(v): return v-0x10000 if v&0x8000 else v
DFORM_ARITH={7,8,12,13,14,15,24,25,26,27,28,29}
DFORM_LS=set(range(32,56))
def track(img,addr,nw):
    regs={}; res=[]   # per word: EA (or None) for D-form words
    for k in range(nw):
        a=addr+4*k; w=img.word(a); op=w>>26; rt=(w>>21)&31; ra=(w>>16)&31; ea=None
        if w==0x429f0005: regs['lr']=a+4; res.append(None); continue
        if (w&0xfc1fffff)==0x7c0802a6: regs[rt]=regs.get('lr'); regs={k2:v for k2,v in regs.items() if v is not None}; res.append(None); continue
        if op==15:   # addis rt,ra,imm  (ra==0 -> lis)
            base=0 if ra==0 else regs.get(ra)
            if base is not None: regs[rt]=(base+(sx(w&0xffff)<<16))&0xffffffff
            else: regs.pop(rt,None)
            res.append(None); continue
        if op==14:   # addi rt,ra,imm
            base=0 if ra==0 else regs.get(ra)
            if base is not None: ea=(base+sx(w&0xffff))&0xffffffff; regs[rt]=ea
            else: regs.pop(rt,None)
            res.append(ea); continue
        if op==24:   # ori
            if regs.get(rt) is not None: pass
            rs=rt; rA=ra
            if regs.get(rs) is not None: regs[rA]=regs[rs]|(w&0xffff)
            else: regs.pop(rA,None)
            res.append(None); continue
        if op in DFORM_LS:
            base=0 if ra==0 else regs.get(ra)
            if base is not None: ea=(base+sx(w&0xffff))&0xffffffff
            if op<44 and op not in (36,37,38,39,44,45,46,47) and op not in (52,53,54,55): regs.pop(rt,None)   # loads write rt
            if op in (33,35,37,39,41,43,45,49,51,53,55): regs.pop(ra,None)
            res.append(ea); continue
        # any other word: invalidate its RT and RA fields conservatively; branches end nothing (straight-line approximation)
        regs.pop(rt,None); regs.pop(ra,None)
        if op==18 or op==16 or op==19: pass
        res.append(None)
    return res
O=Img(old); N=Img(new)
for nm in [l.strip() for l in open(names) if l.strip()]:
    cands=[nm,'_'+nm]; ok=None
    for c in cands:
        if c in O.f and c in N.f: ok=c; break
    if ok is None: out.write('%s\t-\t-\t-\t-\tNOT-IN-NM\n'%nm); continue
    ao,_=O.f[ok]; an,_=N.f[ok]; so,sn=O.size(ok),N.size(ok)
    if so!=sn or so==0: out.write('%s\t%d\t%d\t-\t-\tSIZE-DIFFERS\n'%(nm,so,sn)); continue
    nw=so//4; eo=track(O,ao,nw); en=track(N,an,nw); nd=0; nres=0; bad=[]
    for k in range(nw):
        wo=O.word(ao+4*k); wn=N.word(an+4*k)
        if wo==wn: continue
        nd+=1; op=wo>>26
        if op in (18,16) and op==(wn>>26) and (wo&3)==(wn&3) and (wo&2)==0:
            if op==18: to=(wo&0x03fffffc); to=to-0x4000000 if to&0x2000000 else to; tn=(wn&0x03fffffc); tn=tn-0x4000000 if tn&0x2000000 else tn
            else: to=sx(wo&0xfffc); tn=sx(wn&0xfffc)
            if op==16 and (wo&0xffff0000)!=(wn&0xffff0000): bad.append('%x:bcflags'%(ao+4*k)); continue
            so_=O.sym(ao+4*k+to); sn_=N.sym(an+4*k+tn)
            if so_ is not None and so_==sn_: nres+=1
            else: bad.append('%x:branch %s!=%s'%(ao+4*k,so_,sn_))
            continue
        if op!=(wn>>26) or (wo&0xffff0000)!=(wn&0xffff0000): bad.append('%x:struct'%(ao+4*k)); continue
        if not (op in DFORM_ARITH or op in DFORM_LS): bad.append('%x:nonD'%(ao+4*k)); continue
        if eo[k] is None or en[k] is None: bad.append('%x:EA-unresolved'%(ao+4*k)); continue
        so_=O.sym(eo[k]); sn_=N.sym(en[k])
        if so_ is None or so_!=sn_: bad.append('%x:%s!=%s'%(ao+4*k,so_,sn_)); continue
        nres+=1
    out.write('%s\t%d\t%d\t%d\t%d\t%s\n'%(nm,so,sn,nd,nres,'IDENT-AFTER-NORMALISATION' if not bad else 'FAIL '+','.join(bad[:4])))
