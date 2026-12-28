#!/usr/bin/env python3
"""G Dec 28: auto-generate per-function graph specs for leaf (call-free) GLEngine internal rows from a linear dataflow scan of the stock disassembly.
usage: gen_auto.py ROWS_LEDGER OUT_SPEC OUT_LEDGER [ROWREGEX]
Rows: tab ledger lines (id name stockaddr rebuiltaddr size pc ret). Output ledger has pointer GPR args retyped p."""
import sys,re
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
I=e.Img('/home/sam/g5logs/g181/emu/j137/GLEngine_stockcopy',0)
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
MEM=re.compile(r'^(-?0x[0-9a-f]+|-?\d+)\((r\d+)\)$')
LD={'lwz':4,'lwzu':4,'lbz':1,'lbzu':1,'lhz':2,'lha':2,'lhzu':2,'lfs':4,'lfd':8,'lfsu':4,'lfdu':8}
ST={'stw':4,'stwu':4,'stb':1,'stbu':1,'sth':2,'stfs':4,'stfd':8,'stfsu':4,'stfdu':8}
def num(s): return int(s,16) if 'x' in s else int(s)
def scan(a,sz):
    st={('r%d'%(3+i)):(('a',i),0) for i in range(8)}
    nodes={}  # path -> dict(off->set(kinds)), maxend, idx, ptrfields
    def node(P):
        return nodes.setdefault(P,{'f':{},'end':0,'idx':False,'ptr':set()})
    def touch(P,off,w,kind):
        n=node(P); n['f'].setdefault(off,set()).add(kind); n['end']=max(n['end'],off+w)
        if len(P)>2: node(P[:-1])['ptr'].add(P[-1])
    for p in range(a,a+sz,4):
        for i in md.disasm(bytes(I.mem[p:p+4]),p):
            m=i.mnemonic; toks=[t.strip() for t in i.op_str.split(',')]
            if m in LD or m in ST:
                mm=MEM.match(toks[1]); 
                if not mm: continue
                off=num(mm.group(1)); rs=mm.group(2); v=st.get(rs)
                w=(LD.get(m) or ST.get(m)); fl=m[2]=='f' or m[3:4]=='f' and False
                isf = m in('lfs','lfd','lfsu','lfdu','stfs','stfd','stfsu','stfdu')
                kind='f' if isf else ('w' if w==4 else 'b' if w==1 else 'h')
                if m in ST: kind='s'
                if v is not None:
                    P,d=v; touch(P,d+off,w,kind)
                if m in LD and not isf:
                    rd=toks[0]
                    st[rd]=((v[0]+(v[1]+off,),0)) if (v is not None and w==4) else None
                    if v is not None and w==4: st[rd]=(v[0]+(v[1]+off,),0)
                if m.endswith('u') and v is not None: st[rs]=(v[0],v[1]+off)
                continue
            if re.match(r'^(l|st)\w*x$',m) and len(toks)==3:
                v=st.get(toks[1]) or st.get(toks[2])
                if v is not None:
                    node(v[0])['idx']=True; node(v[0])['end']=max(node(v[0])['end'],v[1]+0x100)
                    if len(v[0])>2: node(v[0][:-1])['ptr'].add(v[0][-1])
                if m[0]=='l' and m[1]!='f': st[toks[0]]=None
                continue
            if m=='add' and len(toks)==3:
                v=st.get(toks[1]) or st.get(toks[2])
                if v is not None: node(v[0])['idx']=True
                st[toks[0]]=v; continue
            if m=='addi' and len(toks)==3:
                v=st.get(toks[1]); st[toks[0]]=(v[0],v[1]+num(toks[2])) if v else None; continue
            if m=='mr':
                st[toks[0]]=st.get(toks[1]); continue
            if m in('bl','bla','bctrl'):
                for r in ['r%d'%k for k in range(0,13)]: st[r]=None
                continue
            if toks and re.match(r'^r\d+$',toks[0]) and not m.startswith(('st','cmp','mt','b','tw')):
                st[toks[0]]=None
    return nodes
def main():
    rows=[l.rstrip('\n').split('\t') for l in open(sys.argv[1]) if not l.startswith('#')]
    rx=re.compile(sys.argv[4]) if len(sys.argv)>4 else None
    spec=['# AUTO spec (fork G, Dec 28 gen_auto.py): types derived from a linear dataflow scan of the stock disassembly of call-free GLEngine internal functions. RUN WITH FNFUZZ_FLOATARGS=1. Floats via randfill (<2.0), int/byte/half fields loaded by the function get small flag-like values, pointer fields point to child types.']
    led=['#anchor\t_gliAttachDrawable\t107ad8\t12b470']
    for n,r in enumerate(rows):
        id_,name,sa,ra,sz,pc,ret=r[:7]
        if rx and not rx.search(name): continue
        nodes=scan(int(sa,16),int(sz))
        tn={}
        for k,P in enumerate(sorted(nodes,key=lambda x:(len(x),x))): tn[P]='A%d_%d'%(n,k)
        for P in sorted(nodes,key=lambda x:(-len(x),x)):
            nd=nodes[P]; size=max(0x40,(nd['end']+0x1f)&~0xf)
            if nd['idx']: size=max(size,0x400)
            lines=['type %s 0x%x'%(tn[P],size),'  randfill 0 0x%x 0x40000000'%size]
            for off in sorted(nd['f']):
                k=nd['f'][off]
                if off in nd['ptr']:
                    child=tuple(P)+(off,)
                    if child in tn: lines.append('  ptr 0x%x %s'%(off,tn[child]))
                    continue
                if 'f' in k or k=={'s'}: continue
                if 'w' in k: lines.append('  pick 0x%x 0 1 2 3 4 8 0x10 0x1701'%off)
                elif 'b' in k and off<size: lines.append('  u8 0x%x 0 3'%off)
                elif 'h' in k: lines.append('  u16 0x%x 0 3'%off)
            spec+=lines
        # func block
        letters=list(pc); gp=[k for k,c in enumerate(letters) if c in 'ip']
        newpc=letters[:]
        spec.append('func '+name)
        for gi,pos in enumerate(gp):
            P=('a',gi)
            if P in nodes and (nodes[P]['f'] or nodes[P]['idx']):
                spec.append('  arg %d ptr %s'%(pos,tn[P])); newpc[pos]='p'
            else:
                spec.append('  arg %d pick 0 1 2 3 4 8 0x1700 0x1701'%pos)
                if newpc[pos]=='p' and P not in nodes: pass
        led.append('\t'.join([id_,name,sa,ra,sz,''.join(newpc),ret]))
    open(sys.argv[2],'w').write('\n'.join(spec)+'\n'); open(sys.argv[3],'w').write('\n'.join(led)+'\n')
main()
