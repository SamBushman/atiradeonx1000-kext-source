import re,sys
sys.argv=['x','stock_gleng_GLEngine.dis','/dev/null','head3xx4_gleng_GLEngine.dis','/dev/null']
src=open('/home/sam/g5logs/g181/wt_fix/Tools/userspace/argreg_livein_diff.py').read().split("led = ledger")[0]
exec(src)
W='/home/sam/g5logs/g181/wt_fix/Userspace/GLEngine/ppc/'
led=ledger(W+'ledger.tsv',[])
S=Img('stock_gleng_GLEngine.dis'); R=Img('head3xx4_gleng_GLEngine.dis')
for n,(a,sz) in led.items(): S.funcs[a]=a+sz
syms=[]
for l in open('head3xx4_gleng_GLEngine.nm'):
    p=l.split()
    if len(p)==3 and p[1] in 'tT': syms.append((int(p[0],16),p[2]))
syms.sort(); saddr=[a for a,_ in syms]
for i,(a,_) in enumerate(syms): R.funcs.setdefault(a, syms[i+1][0] if i+1<len(syms) else a+4)
byname={}
for a,n in syms: byname.setdefault(n,a)
def nf(proto):
    ps=proto[proto.index('(')+1:proto.rindex(')')]
    return len([x for x in ps.split(',') if re.match(r'\s*(double|float)\b',x)])
lines=open('b82_part.diff').read().split('\n')
pairs={}
for i,l in enumerate(lines):
    if l.startswith('-') and re.match(r'-[A-Za-z_].*\(.*\)\s*$',l) and 'undefined' in l+'x' or (l.startswith('-') and re.match(r'-[A-Za-z_][^ ]* ?\**[A-Za-z_0-9]+\(.*\)$',l)):
        m=re.search(r'(\w+)\(',l)
        # next '+' line
        for j in range(i+1,min(i+4,len(lines))):
            if lines[j].startswith('+') and re.match(r'\+[A-Za-z_]',lines[j]) and m.group(1)+'(' in lines[j]:
                pairs[m.group(1)]=(nf(l),nf(lines[j])); break
print('functions',len(pairs),file=sys.stderr)
out=[]
for name,(no,nn) in sorted(pairs.items()):
    sa,ssz=led.get(name,(None,None))
    ra=byname.get(name)
    if sa is None or ra is None: out.append((name,no,nn,'NOMATCH','','')); continue
    i=bisect.bisect_right(saddr,ra); rsz=(saddr[i]-ra) if i<len(saddr) else 0
    sd=S.livein(sa,sa+ssz); sc=S.livein(sa,sa+ssz,3); rd=R.livein(ra,ra+rsz); rc=R.livein(ra,ra+rsz,3)
    dropped=[8+k-1 for k in range(nn+1,no+1) if 8+k-1<21]
    live=[b for b in dropped if (sc>>b)&1 and not (rc>>b)&1]
    direct=[b for b in live if (sd>>b)&1]
    verdict='OK-dead' if not live else ('FAIL-direct-read' if direct else 'FAIL-passed-to-reader')
    out.append((name,no,nn,verdict,','.join('f%d'%(b-7) for b in dropped),','.join('f%d'%(b-7) for b in live)))
open('verdict232.tsv','w').write('function\tfparams_before\tfparams_after\tverdict\tdropped_regs\tstock_live_dropped_regs\n'+'\n'.join('\t'.join(map(str,o)) for o in out)+'\n')
import collections
print(collections.Counter(o[3] for o in out))
