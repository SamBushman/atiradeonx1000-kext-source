import sys,re,random,runpy
corp=sys.argv[1]
sys.argv=['x',corp]
g=runpy.run_path('/home/sam/g5logs/g181/h7/ledgerdiff/ledger_diff.py')
M=g['M'];cmp=g['cmp_extent'];imgn=g['imgn'];imgo=g['imgo']
rows=[l.rstrip('\n').split('\t') for l in open(f"/home/sam/g5logs/g181/h7/ledgerdiff/ledgerdiff_{g['t']}.tsv")][1:]
dn=[r for r in rows if r[1]=='displacement-normalised-identical' and 'LUMPED' not in r[5] and r[2]]
random.seed(7);random.shuffle(dn)
In=g['In'];ok=bad=0;miss=[];orig=M.rd
def bump(o):
    # change last numeric operand / displacement by +4
    m=re.search(r'(0x[0-9a-f]+)(\(r\d+\))?$',o)
    if not m: return o+'+4'
    v=int(m.group(1),16)+4
    return o[:m.start(1)]+hex(v)+(m.group(2) or '')
for r in dn[:150]:
    ao=int(r[2],16);an=int(r[3],16);n=int(r[4])
    diffs=[k for k in range(0,n,4) if orig(imgo,ao+k,4)!=orig(imgn,an+k,4) and (an+k) in In]
    if not diffs: continue
    k=diffs[len(diffs)//2];a=an+k;sv=In[a]
    In[a]=(sv[0],bump(sv[1]))
    c,_=cmp(ao,ao+n,an,an+n)
    In[a]=sv
    if c=='changed': ok+=1
    else: bad+=1;miss.append((r[0],hex(a),sv))
print(corp,'perturbed',ok+bad,'detected-as-changed',ok,'MISSED',bad,miss[:5])
