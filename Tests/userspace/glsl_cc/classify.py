import sys,re,csv,collections
def parse(p):
    d={};cur=None
    for l in open(p):
        l=l.rstrip('\n')
        if l.startswith('== '): cur=l.split()[1]; d[cur]=[]
        elif cur: d[cur].append(l)
    return d
S=parse('stock.txt'); H=parse('head355b.txt'); G=parse('gl2_installed.txt')
man={}
for r in csv.reader(open('../Tests/userspace/glsl_corpus/manifest.tsv'),delimiter='\t'):
    if r[0].startswith('#'): continue
    man[r[0]]=r
def summ(b):
    c=[x for x in b if x.startswith('compile ')]; l=[x for x in b if x.startswith('link ')]
    u=[x for x in b if x.startswith(('uniform','attrib','active','validate','glerror'))]
    logs=[x for x in b if x.startswith(('c|','l|'))]
    return (c[0][8:] if c else '-', l[0][5:] if l else '-', u, logs)
rows=[];cnt=collections.Counter()
for f in sorted(S):
    s=summ(S[f]);h=summ(H[f]);m=man[f];e110,e120=m[2],m[3]
    if S[f]==H[f]: cnt['identical']+=1;continue
    kind=[]
    if s[0]!=h[0]: kind.append('compile %s->%s'%(s[0],h[0]))
    if s[1]!=h[1]: kind.append('link %s->%s'%(s[1],h[1]))
    if s[2]!=h[2]: kind.append('uniform/attrib/validate list differs')
    if s[3]!=h[3] and s[0]==h[0]=='ERROR': kind.append('error text differs')
    if s[3]!=h[3] and s[0]==h[0]=='OK': kind.append('log text differs')
    # classification vs expectations
    sok=(s[0]=='OK'); hok=(h[0]=='OK')
    if s[0]!=h[0]:
        cl = ('expected GLSL 1.20 feature: stock(1.10) %s matches expect=%s, head(1.20) %s matches expect120=%s'%(s[0],e110,h[0],e120)) if (('OK' if sok else 'ERROR')==e110 and ('OK' if hok else 'ERROR')==e120) else 'MISMATCH vs manifest: expect=%s expect120=%s'%(e110,e120)
    elif s[2]!=h[2]: cl='uniform list differs (compile same)'
    else: cl='info-log wording only (both %s)'%s[0]
    cnt[cl.split(':')[0]]+=1
    rows.append((f,m[4],'; '.join(kind),cl))
for r in rows: print('\t'.join(r))
print(cnt,file=sys.stderr)
# stock/head vs manifest overall
for name,D,col in (('stock',S,2),('head',H,3)):
    bad=[f for f in D if summ(D[f])[0]!=man[f][col]]
    print(name,'vs manifest',('expect' if col==2 else 'expect120'),': mismatches',len(bad),bad[:60],file=sys.stderr)
