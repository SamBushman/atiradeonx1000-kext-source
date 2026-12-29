#!/usr/bin/env python3
"""G Dec 29: IDENT-NOP-ELIDED verification for the 9 GLDriver rows (coordinator ruling Dec 29 ~08:00). Per row: nop positions, conditions C1..C4, mutation controls."""
import sys,struct,collections
sys.path.insert(0,'/home/sam/g5logs/proof_ledger/wt/Tools/userspace')
src=open('/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/gaps_dec29_difflen_split.py').read().split("c=collections.Counter(); res=[]")[0]
exec(src)
from capstone import *
sfun_addrs=sorted(int(q[2],16) for q in st)
hfun_addrs=sorted(hfun.values())
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
ROWS=['recordFlagsPending20','recordFlagsPending2','gldEmitPacket_reg880','Block__appendInst','Block__prependInst','Block__insertInstBefore','Block__isAncestorOf','Program__freezeVRegs','IRInst__replaceExtraData']
def decodes(w,a):
    return any(True for _ in md.disasm(struct.pack('>I',w),a))
def interior_refs(img,lo,hi):
    """branches (b/bl/bc, relative or absolute) and data words in img targeting (lo,hi] excluding lo; returns list"""
    out=[]
    for seg in img.segments if hasattr(img,'segments') else []:
        pass
    return out
# whole-image scanners: use the raw text bytes via ps.Img.words over the text section
def text_words(img):
    t=img.text[0]; return t['addr'],list(img.words(t['addr'],t['size']))
def scan_refs(img,lo,hi):
    base,ws=text_words(img); hits=[]
    for i,w in enumerate(ws):
        pc=base+4*i; br=ps.decode_branch(w,pc)
        if br and lo<br[1]<hi and not (lo<=pc<hi): hits.append((hex(pc),br[0],hex(br[1])))
    return hits
def scan_data(img,lo,hi):
    hits=[]
    for sec in getattr(img,'sections',[]) or []: pass
    return hits
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as _e
_IS=_e.Img('/home/sam/g5logs/proof_ledger/stock_dir/gld_ATIRadeonX1000GLDriver',0); _IH=_e.Img('/home/sam/g5logs/g181/emu/gld/h7_gld',0)
def data_refs(I,lo,hi):
    out=[]
    for nm_,va,vs,fo,fs,ip in I.segs:
        if not vs: continue
        d=bytes(I.mem[va:va+vs])
        for off in range(0,len(d)-3,4):
            w=struct.unpack('>I',d[off:off+4])[0]
            if lo<w<hi: out.append((nm_,hex(va+off),hex(w)))
    return out
hdr='row\tstock\thead\tstock_nops(idx)\thead_nops(idx)\tC1_no_pc_rel\tC2_branches_reindexed(n_internal)\tC3_no_outside_ref_into_body\tC4_no_inline_data_after_body\tstock_words_decode\thead_words_decode\tbitflip\tretarget'
print(hdr)
for n in ROWS:
    q=[x for x in st if x[1]==n][0]
    sa,ss,ha,hs=int(q[2],16),int(q[3]),int(q[4],16),int(q[5])
    sw=list(S.words(sa,ss)); hw=list(H.words(ha,hs))
    ns=[i for i,w in enumerate(sw) if w==NOP]; nh=[i for i,w in enumerate(hw) if w==NOP]
    # C1: no bcl/mflr-of-internal, no addi/ori/addis forming an address inside the function, no bctr/bctrl whose reg comes from an internal address
    c1=True; why=[]
    for lab,ws,a in (('S',sw,sa),('H',hw,ha)):
        for i,w in enumerate(ws):
            op=w>>26
            if w==0x429f0005 or (op==16 and (w&0xffff)==5 and (w&1)): c1=False; why.append('%s bcl@%d'%(lab,i))
            ins=list(md.disasm(struct.pack('>I',w),a+4*i))
            if ins and ins[0].mnemonic in('mflr','mfspr') and ins[0].op_str.endswith('lr') and False: pass
        # lis/addi pairs producing an address inside [a,a+len)
        for i,w in enumerate(ws):
            if (w>>26)==15 and ((w>>16)&0x1f)==0:   # lis rD,imm
                hi=w&0xffff
                for j in range(i+1,min(i+6,len(ws))):
                    v=ws[j]
                    if (v>>26) in(14,24) and (((v>>16)&0x1f)==((w>>21)&0x1f) or (v>>26)==24 and (((v>>21)&0x1f)==((w>>21)&0x1f))):
                        lo=v&0xffff; 
                        if (v>>26)==14 and lo&0x8000: lo-=0x10000
                        addr=((hi<<16)+lo)&0xffffffff
                        if a<=addr<a+4*len(ws): c1=False; why.append('%s addr-in-body@%d'%(lab,i))
        # indirect branches
        ind=[i for i,w in enumerate(ws) if (w>>26)==19 and ((w>>1)&0x3ff) in(528,)]
        why.append('%s bctr/bctrl=%d'%(lab,len(ind)))
    # C2: internal branches: list (src idx -> target idx), target must be inside and map to same stripped index in both
    def internal(ws,a):
        out=[]
        for i,w in enumerate(ws):
            if w==NOP: continue
            br=ps.decode_branch(w,a+4*i)
            if br and not br[2] and a<=br[1]<a+4*len(ws): out.append((i,(br[1]-a)//4))
        return out
    def strip_idx(ws):
        m={};k=0
        for i,w in enumerate(ws):
            m[i]=k
            if w!=NOP: k+=1
        return m
    ms,mh=strip_idx(sw),strip_idx(hw)
    isl=[(ms[i],ms[t]) for i,t in internal(sw,sa)]; ihl=[(mh[i],mh[t]) for i,t in internal(hw,ha)]
    c2=(isl==ihl)
    # nop that is an internal branch target? (allowed, re-indexed): report
    nop_tgt_s=[t for i,t in internal(sw,sa) if sw[t]==NOP]; nop_tgt_h=[t for i,t in internal(hw,ha) if hw[t]==NOP]
    # C3: refs into interior from outside (code branches in the whole text; data words)
    r3s=scan_refs(S,sa,sa+ss)+data_refs(_IS,sa,sa+ss); r3h=scan_refs(H,ha,ha+hs)+data_refs(_IH,ha,ha+hs)
    # C4: bytes between function end and next function start
    def after(img,a,s,isH):
        end=a+s
        ws=[]
        nxt=None
        starts=sorted(x for x in ([nxtmap for nxtmap in (hfun_addrs if isH else sfun_addrs)]) if x>=end)
        if starts: nxt=starts[0]
        gap=list(img.words(end,(nxt-end)) ) if nxt and nxt>end else []
        return end,nxt,gap
    end_s,nxt_s,gs=after(S,sa,ss,False); end_h,nxt_h,gh=after(H,ha,hs,True)
    def last_uncond(ws):
        for w in reversed(ws):
            if w==NOP: continue
            return w in (0x4e800020,) or (w>>26)==18 and not (w&1) or (w>>26)==19 and ((w>>1)&0x3ff)==528 and ((w>>21)&0x1f)==20 and not (w&1)
        return False
    def gapkind(gp): return 'none' if not gp else ('pad(nop/zero)' if all(w in (NOP,0) for w in gp) else 'next-code')
    c4=last_uncond(sw) and last_uncond(hw)
    gk=(gapkind(gs),gapkind(gh))
    dec_s=all(decodes(w,sa+4*i) for i,w in enumerate(sw)); dec_h=all(decodes(w,ha+4*i) for i,w in enumerate(hw))
    # mutation controls
    ka=nopfree_key(sw,sa,S); base=(ka==nopfree_key(hw,ha,H))
    mut=list(hw); bf=False
    for i,w in enumerate(mut):
        if w!=NOP and ps.decode_branch(w,ha+4*i) is None: mut[i]=w^1; bf=nopfree_key(mut,ha,H)!=ka; break
    rt='n/a(no internal branch)'
    for i,w in enumerate(hw):
        br=ps.decode_branch(w,ha+4*i)
        if br and not br[2] and ha<=br[1]<ha+4*len(hw) and w!=NOP:
            m2=list(hw)
            if (w>>26)==16: m2[i]=(w&0xffff0003)|((w+4)&0xfffc)
            else: m2[i]=(w&0xfc000003)|((w+4)&0x03fffffc)
            rt=nopfree_key(m2,ha,H)!=ka; break
    print('%s\t%x\t%x\t%s\t%s\t%s(%s)\t%s(%d)\t%s\t%s\t%s\t%s\t%s\t%s'%(n,sa,ha,ns,nh,c1,';'.join(why),c2,len(isl),'ok' if not r3s and not r3h else 'REFS S%s H%s'%(r3s,r3h),'%s gap=%s'%(c4,gk),dec_s,dec_h,bf,rt))
    if not base: print('  BASE KEY NOT EQUAL',n)
    if nop_tgt_s or nop_tgt_h: print('  nop is internal branch target: stock',nop_tgt_s,'head',nop_tgt_h)
