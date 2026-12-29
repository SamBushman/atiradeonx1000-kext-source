import re,sys
import re as _re
def common(sp):
    sp=_re.sub(r"  pick 0x50ac [^\n]*\n","  pick 0x50ac 0 0 0 0 0 0 0 1\n",sp)
    sp=_re.sub(r"  pick 0x505c [^\n]*\n","  pick 0x505c 0 1 0 2 0 0 0 0\n",sp)
    sp=_re.sub(r"  pick 0x50b0 [^\n]*\n","  pick 0x50b0 0 4 0 8 0 0 0 0\n",sp)
    sp=_re.sub(r"  pick 0xec [^\n]*\n","  pick 0xec 0 0 0 0 0 0 0 1\n",sp)
    sp=_re.sub(r"  pick 0x4788 [^\n]*\n","  fnq 0x4788 0 0 1 2 3 4 8 0xc\n",sp)
    sp=_re.sub(r"  pick 0x46a4 [^\n]*\n","  fnq 0x46a4 1 0 1\n",sp)
    sp=_re.sub(r"  pick 0x46ac [^\n]*\n","  fnq 0x46ac 1 0 1\n",sp)
    z="".join("  pick 0x%x 0 0 0 1 2\n"%o for o in range(0x328,0x348,4))
    sp=_re.sub(r"  pick 0x324 [^\n]*\n","  pick 0x324 0 0 0 1 2\n"+z,sp)
    return sp

n=sys.argv[1]; s=open('base_spec_%s.spec'%n).read()
# 0x4a10 lha sign: native u16 range 0..3 never negative
s=s.replace("  u16 0x4a10 0 3\n","  pick 0x4a10 0xffff0000 0x80000000 0xffff0000 0xffff0000 0x00010000\n")
# 0x4e1c mode: include 0x1c00..0x1c02
s=re.sub(r"  pick 0x4e1c [^\n]*\n","  pick 0x4e1c 0x1c00 0x1c00 0x1c01 0x1c02 0 0x1701 0x1c00 0x1c01\n",s)
# native pick takes at most 8 values: keep first 8 of any field pick
def cut(m):
    t=m.group(0).split(); return '  '+' '.join(t[:10])+'\n'
s=re.sub(r"(?m)^  pick 0x[0-9a-f]+ [^\n]*\n",cut,s)
s=common(s)
open('spec_%s_g2.spec'%n,'w').write(s)

# per-row arg1 record fields
if n=='glDrawPixels':
    s=open('spec_%s_g2.spec'%n).read()
    s=s.replace("  pick 0x0 0 1 2 4 8 0x10","  pick 0x0 0 1 2 4 8 0x10") 
    import re
    s=re.sub(r"  pick 0x0 [^\n]*\n","  pick 0x0 1 2 4 8 0x10 0 0xffffffff\n",s)
    s=re.sub(r"  pick 0x4 [^\n]*\n","  pick 0x4 1 2 4 8 0x10 0 0xffffffff\n",s)
    s=re.sub(r"  pick 0x8 [^\n]*\n","  pick 0x8 0x1907 0x1908 0x1900 0x1902 0x80e0 0x80e1 0x8000 0x1906\n",s)
    s=re.sub(r"  pick 0xc [^\n]*\n","  pick 0xc 0x1401 0x1406 0x140b 0x1a00 0x8032 0x8033 0x8362 0x8035\n",s)
    s=common(s)
    open('spec_%s_g2.spec'%n,'w').write(s)
