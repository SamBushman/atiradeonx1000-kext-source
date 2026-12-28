import sys,re
R='/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/glprog_head076_specs_dec28/rz_listing_h076.tsv'
S='/home/sam/g5logs/proof_ledger/wt/Userspace/proof_inputs/static/libGLProgrammability.tsv'
rz={}
for l in open(R):
    if l.startswith('#'): continue
    p=l.split('\t'); rz[int(p[2],16)]=p[3]
H=[l.split('\t') for l in open('headsyms.tsv')]
def cand(n):
    out=[]
    if n.startswith('_'): 
        return [h for h,a in H if h==n or h=='_'+n]
    m=re.match(r'^(\w+?)__(\w+)$',n)
    pats=[]
    if m and m.group(1)[0]=='T' or (m and m.group(1)[0:2]=='Ad'):
        c,me=m.groups(); pats.append(r'^__ZN?K?%d%s%d%sE'%(len(c),c,len(me),me))
    pats.append(r'^__Z%d%s[A-Za-z0-9_]'%(len(n),n))
    pats.append(r'^_%s$'%n)
    for pt in pats:
        r=[(h,a) for h,a in H if re.match(pt,h)]
        if r: return r
    return []
byn={}
for l in open(S):
    if l.startswith('#'): continue
    p=l.rstrip('\n').split('\t'); h=p[4].replace('0x','')
    if h not in('0',''): byn[p[1]]=h
inp,outp=sys.argv[1:3]; o=open(outp,'w'); k={'rz':0,'static':0,'sym':0}; bad=0
# validate method on rz rows first
for l in open(inp):
    p=l.rstrip('\n').split('\t')
    if l.startswith('#anchor'): p[3]='db40'; o.write('\t'.join(p)+'\n'); continue
    if l.startswith('#'): o.write(l); continue
    a=int(p[2],16)
    if a in rz: p[3]=rz[a]; k['rz']+=1
    elif p[1] in byn: p[3]=byn[p[1]]; k['static']+=1
    else:
        c=cand(p[1])
        if len(c)!=1: bad+=1; print('NOMAP',p[1],p[2],[x[0] for x in c][:3],file=sys.stderr); continue
        p[3]=c[0][1].strip(); k['sym']+=1
    o.write('\t'.join(p)+'\n')
print(k,bad,'unmapped')
