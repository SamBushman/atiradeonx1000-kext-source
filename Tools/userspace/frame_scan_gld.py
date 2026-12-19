import sys,csv,re
sys.path.insert(0,'wt/Tools/userspace')
import machoutil
from capstone import *
img=machoutil.load('stock_dir/gld_ATIRadeonX1000GLDriver')
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
CL={'PROVEN-STATIC','PROVEN-SEMANTIC','VERIFIED-DIFFERENTIAL','DOCUMENTED-DEVIATION','INTEGRATION-COVERED','DEVIATION-TESTED'}
rows=[r for r in csv.reader(open('wt/Userspace/PROOF_LEDGER.tsv'),delimiter='\t')][1:]
rows=[r for r in rows if r[0]=='GLDriver']
ST=('stw','stb','sth','stwu','stwx','stbx','sthx','stfs','stfd','stwux','stfsx','stfdx','stmw','stswi','stwbrx','sthbrx','stvx','stvewx')
out=[];res={}
for r in rows:
    nm,addr,size,state=r[1],int(r[2],16),int(r[3]),r[5]
    try: raw=img.read(addr,size)
    except Exception: continue
    taint={}  # reg -> True
    addrtaken=0; storethru=0; callpass=0; ptrarith=0
    for i in md.disasm(raw,addr):
        m=i.mnemonic; ops=[o.strip() for o in i.op_str.split(',')]
        def reg(s):
            q=re.fullmatch(r'r?(\d+)',s); return int(q.group(1)) if q else None
        if m in('addi','la') and len(ops)>=3 and reg(ops[1])==1 and reg(ops[0]) not in(1,None):
            try: imm=int(ops[2],0)
            except: imm=0
            if imm>0: taint[reg(ops[0])]=1; addrtaken+=1; continue
        if m in('mr','or') and len(ops)>=2:
            d=reg(ops[0]); s=reg(ops[1])
            if s in taint and d: taint[d]=1; continue
        if m in('addi','add','addis','subf','sub','rlwinm','extsw') and ops and reg(ops[0]) is not None:
            d=reg(ops[0]); srcs=[reg(o) for o in ops[1:3]]
            if any(s in taint for s in srcs if s is not None) and m in('addi','add'): taint[d]=1; ptrarith+=1; continue
            taint.pop(d,None); continue
        if m in ST:
            mm=re.search(r'\((?:r)?(\d+)\)',i.op_str)
            if mm and int(mm.group(1)) in taint: storethru+=1
            elif m.endswith('x') and len(ops)>=3 and (reg(ops[1]) in taint or reg(ops[2]) in taint): storethru+=1
            continue
        if m in('bl','bctrl','bla'):
            if any(t in taint for t in (3,4,5,6,7,8,9,10)): callpass+=1
            for t in (3,4,5,6,7,8,9,10,0,11,12): taint.pop(t,None)
            continue
        if ops and reg(ops[0]) is not None and m.startswith(('l','mf','li','cmp')) and not m.startswith(('cmp','st')):
            taint.pop(reg(ops[0]),None)
    out.append((nm,hex(addr),size,state,addrtaken,storethru,callpass))
cl=[o for o in out if o[3] in CL]
print('closed-or-deviation-tested GLDriver rows scanned',len(cl),'of',len(out))
print('  take a frame-local address (addi rX,r1,imm>0):',sum(1 for o in cl if o[4]))
print('  store through a frame-derived pointer:',sum(1 for o in cl if o[5]))
print('  pass a frame-derived pointer to a call:',sum(1 for o in cl if o[6]))
print('  frame-address AND (store-through OR call-pass):',sum(1 for o in cl if o[4] and (o[5] or o[6])))
import collections
for st in CL:
    c=[o for o in cl if o[3]==st]
    print(' ',st,len(c),'addr-taken',sum(1 for o in c if o[4]),'store-through',sum(1 for o in c if o[5]))
open('frame_scan_gld.tsv','w').write(''.join('\t'.join(map(str,o))+'\n' for o in out))
