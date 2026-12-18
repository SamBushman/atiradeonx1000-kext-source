exec(open('head_entry.py').read())
import re
H={'libGLProgrammability':'heads/glprog_sbs.dylib','GLEngine':'heads/gleng_GLEngine','GLDriver':'heads/gld_ATIRadeonX1000GLDriver','VA':'heads/va_ATIRadeonX1000VADriver'}
cache={}
def detect(ins):
    al={'r3'}; testcr=None
    for i in ins[:16]:
        m,o=i.mnemonic,i.op_str.replace(' ','')
        if m in('bl','bla','blrl','bctrl'): break
        if (not m.startswith(('cmp','st','b','mt','mf'))) and o.split(',')[0]=='r3' and m not in('mr','or'): al.discard('r3')
        if m in('mr','or') and o.split(',')[0]=='r3': al.discard('r3')
        if m in('mr','or') and re.match(r'(r\d+),(r3|r3,r3)$',o.replace('r3,r3','r3')): al.add(o.split(',')[0])
        if m in('cmpwi','cmplwi'):
            p=o.split(',')
            if len(p)==3 and p[1] in al and p[2]=='0': testcr=p[0]
            elif len(p)==2 and p[0] in al and p[1]=='0': testcr='cr0'
        if m in('mr.','or.') and (o.split(',')[1] in al): testcr='cr0'
        if testcr and m.startswith('b') and 'bdnz' not in m and 'bdz' not in m and m not in('b','bl','blr','blrl','bctr','bctrl') and not m.endswith('ctr'):
            if testcr in o or testcr=='cr0' and not re.search(r'cr[1-7]',o): return '%s %s @%s'%(m,o,hex(i.address))
    return None
rows=[l.rstrip('\n').split('\t') for l in open('n14.txt')]
out=[]
for c,fn in rows:
    if c not in cache: cache[c]=symtab(H[c])
    d,sy=cache[c]
    if fn not in sy: out.append((c,fn,'NO-HEAD-SYMBOL','')); continue
    a=sy[fn]; d2,sg=segs(H[c])
    ins=first(d2,sg,a,16); r=detect(ins)
    out.append((c,fn,'HEAD-KEEPS-TEST' if r else 'HEAD-LACKS-TEST',hex(a)+' '+(r or ' ; '.join('%s %s'%(i.mnemonic,i.op_str) for i in ins[:6]))))
open('head_null_static.tsv','w').write('#corpus\tfunction\tresult\thead_addr+detail\n'+''.join('\t'.join(x)+'\n' for x in out))
for x in out: print('\t'.join(x)[:170])
