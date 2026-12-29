#!/usr/bin/env python3
"""proven_sample_check.py (G Dec 29): for each sampled PROVEN-* row, disassemble stock and head words from the images of record and report whether the r3/f1-relevant instruction streams are equal (branch targets normalised to callee names) and the retdef verdicts of both sides."""
import sys,csv,re
sys.path.insert(0,'/home/sam/g5logs/g181/emu'); sys.path.insert(0,'/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/void_scan_dec29')
import emurun as e
from capstone import *
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
D='/home/sam/g5logs/g181/'
ST={'GLEngine':D+'emu/j137/GLEngine_stockcopy','GLDriver':D+'emu/gld/stock_gld','libGLProgrammability':D+'wr_imgs/stock_glprog'}
HD={'GLEngine':D+'emu/j137/GLEngine_rebuilt','GLDriver':D+'emu/gld/h7_gld','libGLProgrammability':D+'wr_imgs/head_glprog'}
L={}
for r in csv.DictReader(open('/home/sam/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv'),delimiter='\t'): L[(r['#corpus'],r['function'])]=r
img={}
def I(p):
    if p not in img: img[p]=e.Img(p,0)
    return img[p]
def tgt(i): 
    m=re.search(r'0x[0-9a-f]+$',i.op_str); return int(m.group(0),16) if m else None
def name(Im,a):
    for n,t,x in Im.syms:
        if x==a: return n
    try:
        import stubname; return stubname.stubname(Im,a)
    except Exception: return '?'
def norm(Im,a,n):
    out=[]
    for i in md.disasm(bytes(Im.mem[a:a+n]),a):
        if i.mnemonic in('nop',) and i.address>=a+n-4: continue
        if i.mnemonic in('bl','b','bla') and tgt(i) is not None and not(a<=tgt(i)<a+n): out.append('%s <%s>'%(i.mnemonic,name(Im,tgt(i)).lstrip('_')))
        elif i.mnemonic in('bl','b','bc','bdnz','beq','bne','blt','bgt','ble','bge') or i.mnemonic.startswith('b') and tgt(i) is not None and a<=tgt(i)<a+n: out.append('%s +%d'%(i.mnemonic,(tgt(i)-a)//4))
        else: out.append('%s %s'%(i.mnemonic,i.op_str))
    return out
for line in open(sys.argv[1]):
    q=line.rstrip('\n').split('\t'); c,n=q[0],q[1]; l=L[(c,n)]
    if c not in ST: print(c,n,'(image not pulled here)'); continue
    sa=int(l['stock_addr'],16); sz=int(l['size']); ha=l['head_addr']
    if not ha or ha=='-': print(c,n,'NO HEAD ADDR'); continue
    ha=int(ha,16)
    A=norm(I(ST[c]),sa,sz); B=norm(I(HD[c]),ha,sz)
    print('%s %s state=%s need=%s size=%d  streams %s (%d vs %d insns)'%(c,n[:50],q[2],q[3],sz,'EQUAL' if A==B else 'DIFFER',len(A),len(B)))
    if A!=B:
        for x,y in zip(A,B):
            if x!=y: print('    first diff: stock [%s] head [%s]'%(x,y)); break
        print('    stock tail:',A[-4:],' head tail:',B[-4:])
