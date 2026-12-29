#!/usr/bin/env python3
"""consumer_scan.py (fork G, Dec 28): who can read r3 returned by _glDrawRangeElements_{VBO,VAR,CVA,}_Exec?  usage: consumer_scan.py IMG TAG name=addr ...
(A) direct b/bl/bc/ba targeting the function start from anywhere (self branches inside the function listed separately);
(B) every aligned word of every segment equal to the function address (absolute slot / table entry); for each, every text instruction that loads that data word (PIC lwz/addi chain resolved by recomputing the same chain: pic base from bcl 20,31,+4; mflr) is listed with its use: the next <=12 instructions that read the loaded register (stw -> table store, mtctr/mtlr/blrl -> call, cmp, mr -> propagated);
(C) every `mtctr`/`bctrl`/`blrl` site in the image is counted (information only: a call through a table slot cannot be matched statically except by displacement; the displacement scan is the libGL/GLEngine slot enumeration in ../gleng_exec_slots_dec28).
Every counter printed; nothing swallowed."""
import sys,struct,collections,bisect
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
IMG,TAG=sys.argv[1],sys.argv[2]; FUN=dict(a.split('=') for a in sys.argv[3:]); FUN={k:int(v,16) for k,v in FUN.items()}
I=e.Img(IMG,0); md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN); md.detail=False
m=bytes(I.mem); N=len(m)
T=[s for s in I.sects if s[0]=='__text'][0]; lo,sz=T[1],T[2]
ins={}
for p in range(lo,lo+sz,4):
    for i in md.disasm(m[p:p+4],p): ins[p]=i
cnt=collections.Counter(); cnt['text_words']=len(ins)
W=lambda a:struct.unpack('>I',m[a:a+4])[0]
tg={v:k for k,v in FUN.items()}
rows=[]
# (A)
for p,i in ins.items():
    if i.mnemonic in('b','bl','ba','bla','beq','bne','blt','bgt','ble','bge','bdnz','bdz') or i.mnemonic.startswith('b') and i.op_str.startswith('0x'):
        try: t=int(i.op_str.split(',')[-1].strip(),16)
        except ValueError: continue
        if t in tg:
            rows.append((TAG,'DIRECT',tg[t],'0x%x'%p,i.mnemonic+' '+i.op_str,'tail/branch from inside self' if FUN[tg[t]]<=p<FUN[tg[t]]+0xa8 else 'EXTERNAL'))
            cnt['direct_'+i.mnemonic]+=1
# (B) data words
secs=[s for s in I.sects if s[0]!='__text']
for s in secs:
    for a in range(s[1],s[1]+s[2]-3,4):
        v=W(a)
        if v in tg: rows.append((TAG,'DATAWORD',tg[v],'0x%x'%a,s[0],'')); cnt['dataword_'+s[0]]+=1
# text-resident words equal to the address (jump tables / islands)
for p in range(lo,lo+sz,4):
    if p not in ins and W(p) in tg: rows.append((TAG,'TEXTWORD',tg[W(p)],'0x%x'%p,'undecoded text word','')); cnt['textword']+=1
dat={}
for r in rows:
    if r[1]=='DATAWORD': dat.setdefault(int(r[3],16),r[2])
# PIC loads of those data words: recompute pic base chains linearly
import re
R=re.compile(r'\br(\d+)\b')
C={}
for p in range(lo,lo+sz,4):
    i=ins.get(p)
    if i is None: C={}; continue
    mn=i.mnemonic; ops=[x.strip() for x in i.op_str.split(',')]
    if mn=='bcl' or (mn=='bl' and ops[0]=='0x%x'%(p+4)): C['LR']=p+4; continue
    if mn=='mflr' and 'LR' in C: C[ops[0]]=C['LR']; continue
    if mn in('addis','lis') and len(ops)>=2:
        rd=ops[0]
        try: imm=int(ops[-1],0)&0xffff
        except ValueError: C.pop(rd,None); continue
        base=0 if mn=='lis' else C.get(ops[1])
        if mn=='addis' and ops[1]=='0': base=0
        C[rd]=None if base is None else ((base+(imm<<16))&0xffffffff)
        continue
    if mn in('addi','lwz') and len(ops)>=2:
        mm=re.match(r'(-?0x[0-9a-f]+|-?\d+)\((r\d+)\)',ops[1]) if mn=='lwz' else None
        if mn=='lwz' and mm and C.get(mm.group(2)) is not None:
            a=(C[mm.group(2)]+int(mm.group(1),0))&0xffffffff
            if a in dat:
                use=[]; reg=ops[0]
                for q in range(p+4,p+4+48,4):
                    j=ins.get(q)
                    if j is None: break
                    if reg in R.findall(j.op_str.replace('r','r')) or reg in [x.strip() for x in j.op_str.replace('(',',').replace(')','').split(',')]:
                        use.append('0x%x %s %s'%(q,j.mnemonic,j.op_str))
                        if j.mnemonic in('stw','stwx','mtctr','mtlr','cmpw','cmplw','mr'): break
                    if j.mnemonic in('blr','bctr'): break
                rows.append((TAG,'PICLOAD',dat[a],'0x%x'%p,'slot 0x%x'%a,' ; '.join(use)[:200])); cnt['picload']+=1
            C[ops[0]]=a if a in dat else None
            continue
        if mn=='addi' and len(ops)==3 and ops[1] in C and C[ops[1]] is not None:
            try:
                a=(C[ops[1]]+int(ops[2],0))&0xffffffff
                if a in dat:
                    use=[]; reg=ops[0]
                    for q in range(p+4,p+4+48,4):
                        j=ins.get(q)
                        if j is None: break
                        if reg in [x.strip() for x in j.op_str.replace('(',',').replace(')','').split(',')]:
                            use.append('0x%x %s %s'%(q,j.mnemonic,j.op_str))
                            if j.mnemonic in('stw','stwx','mtctr','mtlr','cmpw','cmplw','mr'): break
                        if j.mnemonic in('blr','bctr'): break
                    rows.append((TAG,'PICADDR',dat[a],'0x%x'%p,'slot 0x%x'%a,' ; '.join(use)[:200])); cnt['picaddr']+=1
                C[ops[0]]=a
            except ValueError: C[ops[0]]=None
            continue
    # any other write to a tracked reg kills it (conservative)
    if ops and ops[0] in C and mn not in ('cmpw','cmpwi','cmplw','cmplwi','stw','stb','sth','mtctr','mtlr') : C.pop(ops[0],None)
for k in ('mtctr','bctrl','blrl'):
    cnt['site_'+k]=sum(1 for i in ins.values() if i.mnemonic==k)
for r in rows: print('\t'.join(r))
print('COUNTERS',TAG,dict(cnt),file=sys.stderr)
for k,v in sorted(cnt.items()): print('#COUNT\t%s\t%s\t%d'%(TAG,k,v))
