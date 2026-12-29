#!/usr/bin/env python3
"""gld59_realign.py (G Dec 29): the 50 gld59 rows (proof_ledger/gld59/gld59_head.tsv: id name stock head size ...) were run against head bb5744bd. For each row take the bb5744bd function words at the run head address/size, mask direct-branch displacements and PIC-relative-free fields (b/bl/bc displacement bits), and search the current head 20782dd9 __text (and __textcoal_nt) for the same masked sequence; report the match addresses, whether the PROOF_LEDGER head_addr (copied from the bb5744bd run) is one of them, and the current symbol if any."""
import sys,csv,struct
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
OLD=e.Img('/home/sam/g5logs/g181/wr_imgs/head_gld_bb5744bd',0); NEW=e.Img('/home/sam/g5logs/g181/emu/gld/h7_gld',0)
def txt(I): 
    s=[x for x in I.sects if x[0]=='__text'][0]; return s[1],s[2]
def words(I,a,n): return struct.unpack('>%dI'%(n//4),bytes(I.mem[a:a+n]))
def mask(w):
    op=w>>26
    if op==18: return w&0xfc000003     # b/bl/ba
    if op==16: return w&0xffff0003     # bc
    return w
ledger={r['function']:r for r in csv.DictReader(open('/home/sam/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv'),delimiter='\t')}
SYMN={}
for n,t,a in NEW.syms: SYMN.setdefault(a,[]).append(n)
ntx,nsz=txt(NEW); nw=words(NEW,ntx,nsz)
nmask=[mask(w) for w in nw]
out=open('gld59_realign.tsv','w'); out.write('id\tname\tled_state\tledger_head_addr\told_run_head_addr\tsize\tmatches_in_current_head\tledger_addr_is_a_match\tcurrent_symbol_at_match\tverdict\n')
import collections; C=collections.Counter()
for l in open('/home/sam/g5logs/proof_ledger/gld59/gld59_head.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)<6 or l.startswith('#'): continue
    i,n,sa,ha,sz=q[0],q[1],q[2],int(q[3],16),int(q[4])
    owords=[mask(w) for w in words(OLD,ha,sz)]
    # trim trailing nop padding
    while owords and owords[-1]==0x60000000: owords.pop()
    k=len(owords); hits=[]; trimmed=''
    def search(ow):
        r=[]
        for j in range(0,len(nmask)-len(ow)+1):
            if nmask[j:j+len(ow)]==ow: r.append(ntx+4*j)
        return r
    hits=search(owords)
    if not hits and 0x4e800020 in owords:
        ow2=owords[:owords.index(0x4e800020)+1]; hits=search(ow2); trimmed=' (trimmed at first blr, %d words)'%len(ow2)
    led=ledger.get(n,{}); lh=led.get('head_addr','')
    lm=any(('0x%x'%h)==lh for h in hits)
    sy=','.join(x for h in hits[:3] for x in SYMN.get(h,[]))
    v='OK(ledger addr matches)' if lm else ('REALIGN(match elsewhere)' if hits else 'NO-MATCH')
    if len(hits)>1 and not lm: v='REALIGN-AMBIG(%d)'%len(hits)
    v+=trimmed; C[v.split(' (')[0]]+=1
    out.write('\t'.join([i,n,led.get('state',''),lh,'0x%x'%ha,str(sz),' '.join('%x'%h for h in hits[:6]),str(lm),sy,v])+'\n')
for k,v in C.items(): print(k,v)
