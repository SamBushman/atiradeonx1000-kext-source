import re,sys,json
exec(open('/home/sam/g5logs/g181/gli/slots.py').read())
def norm(g,f,n,inv):
    a,sz=f[n]; out=[]; base=None; hi={}; br={}; pend=None
    for i in g['md'].disasm(g['d'][g['v2o'](a):g['v2o'](a)+sz],a):
        op=i.op_str; m=i.mnemonic
        if m in('bcl','bdnzl') or (m=='bl' and op.endswith(str(hex(i.address+4)))): pend=i.address+4
        if m=='mflr' and pend is not None: br[op]=pend; base=pend; pend=None
        mm=re.match(r'(r\d+), (r\d+), (-?(?:0x)?[0-9a-f]+)$',op)
        if m=='addis' and mm and mm.group(2) in br:
            base=br[mm.group(2)]
            v=mm.group(3); x=int(v,0) if v.lstrip('-').startswith('0x') or v.lstrip('-').isdigit() else int(v,16)
            hi[mm.group(1)]=x<<16
        mm=re.match(r'(r\d+), (-?(?:0x)?[0-9a-f]+)\((r\d+)\)$',op)
        if mm and mm.group(3) in hi and base is not None and m in('lwz','lbz','lhz','lfs','lfd','stw','stb','sth','stfs','stfd','addi'):
            t=base+hi[mm.group(3)]+int(mm.group(2),0); s=sym(g,t)
            try: w=word(g,t)
            except Exception: w=None
            if m=='lwz' and w and 0x1000<=w<0x200000 and 0xe8000<=t<0xf2000: s=sym(g,w); op='%s, PTR(%s+%d)'%(mm.group(1),s[0],s[1])
            else: op='%s, SLOT(%s+%d)(%s)'%(mm.group(1),s[0],s[1],mm.group(3))
            if m=='lwz': hi.pop(mm.group(1),None)
        mm=re.match(r'(r\d+), (r\d+), (-?(?:0x)?[0-9a-f]+)$',op)
        if m=='addi' and mm and mm.group(2) in hi and base is not None:
            t=base+hi[mm.group(2)]+int(mm.group(3),0); s=sym(g,t); op='%s, SLOT(%s+%d)'%(mm.group(1),s[0],s[1])
        if m.startswith('b'):
            t=re.findall(r'0x[0-9a-f]+',op)
            if t:
                x=int(t[-1],16); op=op.replace(t[-1],inv.get(x,'L%d'%(x-a) if a<=x<a+sz else 'X'))
        out.append((m,op))
    return out
if __name__=='__main__':
    A=load(sys.argv[1]); B=load(sys.argv[2]); fa,fb=funcs(A),funcs(B)
    ia={};ib={}
    for k,v in A['syms'].items(): ia.setdefault(v,k)
    for k,v in B['syms'].items(): ib.setdefault(v,k)
    same=[];diff=[];missing=[]
    for n in fa:
        if n not in fb: missing.append(n); continue
        (same if norm(A,fa,n,ia)==norm(B,fb,n,ib) else diff).append(n)
    print(sys.argv[1],'vs',sys.argv[2],'funcs',len(fa),'same',len(same),'diff',len(diff),'missing',len(missing))
    json.dump({'diff':diff,'missing':missing},open(sys.argv[3],'w'))
