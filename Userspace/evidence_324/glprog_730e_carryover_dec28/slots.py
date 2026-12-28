import re,bisect,struct,sys
src=open('/home/sam/g5logs/g181/gli/mo.py').read()
def load(p):
    g={}; exec(src.replace('libGLImage.dylib',p),g)
    s=sorted((v,k) for k,v in g['syms'].items() if v>0); g['sa']=[v for v,k in s]; g['sn']=[k for v,k in s]; return g
def sym(g,a):
    i=bisect.bisect_right(g['sa'],a)-1
    return (g['sn'][i],a-g['sa'][i]) if i>=0 else ('?',a)
def funcs(g):
    s=sorted((v,k) for k,v in g['syms'].items() if 0<v<0xe8000)
    return {k:(v,(s[i+1][0] if i+1<len(s) else 0xe8000)-v) for i,(v,k) in enumerate(s)}
def word(g,a):
    o=g['v2o'](a); return struct.unpack('>I',g['d'][o:o+4])[0]
def slots(g,f,n):
    v,sz=f[n]; base=None; hi={}; out=[]
    for i in g['md'].disasm(g['d'][g['v2o'](v):g['v2o'](v)+sz],v):
        if i.mnemonic in('bcl','bdnzl') : base=i.address+4
        if i.mnemonic=='mflr' : pass
        m=re.match(r'(r\d+), r31, (-?(?:0x)?[0-9a-f]+)$',i.op_str)
        if i.mnemonic=='addis' and m:
            x=int(m.group(2),0) if m.group(2).startswith(('0x','-0x')) or m.group(2).lstrip('-').isdigit() else int(m.group(2),16)
            hi[m.group(1)]=(x<<16)
        m=re.match(r'(r\d+), (-?(?:0x)?[0-9a-f]+)\((r\d+)\)$',i.op_str)
        if i.mnemonic in('lwz','lbz','stw','lfs','lfd','stb') and m and m.group(3) in hi and base is not None:
            off=int(m.group(2),0); a=base+hi[m.group(3)]+off
            slot=sym(g,a); tgt=None
            if i.mnemonic=='lwz' and 0xe8000<=a<0xf2000:
                t=word(g,a); tgt=(t,sym(g,t))
            out.append((hex(i.address),i.mnemonic,hex(a),slot,tgt))
    return out
