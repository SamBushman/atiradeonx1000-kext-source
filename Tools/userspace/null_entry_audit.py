#!/usr/bin/env python3
"""fork H: closed (VERIFIED-DIFFERENTIAL) rows whose STOCK function tests r3 (this/arg0) against 0 near its entry and branches on it (null-entry test). Block coverage cannot show whether a trial ran with r3==0; the NULL edge is unknown unless a run passed NULL."""
import sys,re,collections
sys.argv=[sys.argv[0],'/dev/null','/dev/null']+sys.argv[1:]
src=open('edge_audit.py').read().split("md=Cs")[0]
exec(src)
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
rows=[l.rstrip('\n').split('\t') for l in open('../wt/Userspace/PROOF_LEDGER.tsv') if not l.startswith('#')]
cache={}; out=[]; t=collections.Counter()
for r in rows:
    c,fn,addr,size,state=r[0],r[1],r[2],r[3],r[5]
    if state!='VERIFIED-DIFFERENTIAL': continue
    if c not in cache: cache[c]=segs(B[c])
    d,sg=cache[c]; a=int(addr,16); sz=int(size); code=None
    for vm,vs,fo,fs,nm in sg:
        if vm<=a<vm+vs and a+sz<=vm+vs: code=d[fo+(a-vm):fo+(a-vm)+min(sz,96)]; break
    if code is None: continue
    al={'r3'}; testcr=None; hit=False; why=''
    ins=list(md.disasm(code,a))
    for k,i in enumerate(ins[:16]):
        m,o=i.mnemonic,i.op_str.replace(' ','')
        if m in('bl','bla','blrl','bctrl'): break
        if (not m.startswith(('cmp','st','b','mt','mf'))) and o.split(',')[0]=='r3' and m not in('mr','or'): al.discard('r3')
        if m in('mr','or') and o.split(',')[0]=='r3': al.discard('r3')
        if m in('mr','or') and re.match(r'(r\d+),(r3|r3,r3)$',o.replace('r3,r3','r3')) : al.add(o.split(',')[0])
        if m in('cmpwi','cmplwi'):
            p=o.split(',')
            if len(p)==3 and p[1] in al and p[2]=='0': testcr=p[0]
            elif len(p)==2 and p[0] in al and p[1]=='0': testcr='cr0'
        if m in('mr.','or.') and (o.split(',')[1] in al): testcr='cr0'
        if testcr and m.startswith('b') and 'bdnz' not in m and 'bdz' not in m and m not in('b','bl','blr','blrl','bctr','bctrl') and not m.endswith('ctr') and not m.endswith('ctrl'):
            if testcr in o or testcr=='cr0' and not re.search(r'cr[1-7]',o): hit=True; why='%s %s @%s'%(m,o,hex(i.address)); break
    out.append((c,fn,addr,hit,why)); t[(c,hit)]+=1
open('null_entry_audit.tsv','w').write('#corpus\tfunction\tstock_addr\tentry_null_test\tinsn\n'+''.join('\t'.join(map(str,x))+'\n' for x in out))
for k in sorted(t): print(k,t[k])
