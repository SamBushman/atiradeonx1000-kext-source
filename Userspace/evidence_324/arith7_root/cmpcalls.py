import sys,re,bisect,collections,pickle
sys.path.insert(0,'/tmp')
from calls import headcalls
img,hfn,sname,tag=sys.argv[1:5]
sz,H=headcalls(img,hfn)
lst=sorted((int(l.strip().split(':')[1],16),l.split(':')[0]) for l in open('/tmp/glp_list.txt')); lk=[a for a,_ in lst]
sa=[a for a,n in lst if n==sname][0]; sb=min(a for a,n in lst if a>sa)
SC=[]
for l in open('/home/sam/g5logs/g181/audit_dis/stock_libGLProgrammability.dylib.dis',errors='replace'):
    mm=re.match(r'^([0-9a-f]{8})\t(bl|bctrl)\b[^\n]*',l)
    if not mm: continue
    a=int(mm.group(1),16)
    if not (sa<=a<sb): continue
    if mm.group(2)=='bctrl': SC.append((a-sa,'bctrl')); continue
    if 'stub for:' in l: n=l.split('stub for:')[1].strip()
    else:
        m2=re.search(r'0x([0-9a-f]{8})',l); t=int(m2.group(1),16); i=bisect.bisect_right(lk,t)-1; n=lst[i][1]+('' if t==lst[i][0] else '+%x'%(t-lst[i][0]))
    SC.append((a-sa,n))
def nrm(n):
    b=n.lstrip('_') if not n.startswith('__Z') else n
    if b.startswith(('restFP','restGP','saveFP','saveGP','raw_entry')) or b=='Znwm' or n=='__Znwm': return 'LIBCSTUB'
    if b in('malloc','free','strlen','memcmp','memcpy','memmove','calloc','realloc','strcmp','strcpy','sprintf','strncmp','strcat'): return 'LIBCSTUB'
    return b if n.startswith('__Z') else b
cs=collections.Counter(nrm(n) for _,n in SC); ch=collections.Counter(nrm(n) for _,n in H)
print(tag,'stock extent',sb-sa,'head extent',sz,'calls',len(SC),len(H))
rows=[]
for k in sorted(set(cs)|set(ch)):
    v='SAME' if cs[k]==ch[k] else 'DIFF'
    rows.append((k,cs[k],ch[k],v))
    if v=='DIFF': print('%-72s stock %3d head %3d'%(k[:72],cs[k],ch[k]))
open('/tmp/cmp_%s.tsv'%tag,'w').write('callee\tstock\thead\tstatus\n'+''.join('%s\t%d\t%d\t%s\n'%r for r in rows))
