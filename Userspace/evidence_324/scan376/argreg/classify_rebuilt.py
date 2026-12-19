import sys,re,collections
dis,tsv=sys.argv[1:3]
ins={}
for l in open(dis,errors='replace'):
    m=re.match(r'([0-9a-f]{8})\t(\S+)\s*(.*)',l.rstrip())
    if m: ins[int(m.group(1),16)]=(m.group(2),m.group(3))
c=collections.Counter(); rows=[]
for l in open(tsv):
    p=l.rstrip('\n').split('\t')
    if len(p)<6 or p[3]!='REBUILTONLY': continue
    kinds=set()
    for tok in p[5].replace('first-read','').split():
        r,a=tok.split('@'); op,ar=ins.get(int(a,16),('?',''))
        if op.startswith(('st','stmw')) : k='spill-store'
        elif op in('fmr','or','mr') and re.match(r'[fr]\d+,'+r+r'\b',ar.replace(' ','')+'') : k='copy'
        elif op=='or' : k='copy'
        else: k='USE:'+op
        kinds.add(k)
    key='/'.join(sorted(kinds)); c[key]+=1
    if any(k.startswith('USE') for k in kinds): rows.append((p[0],p[4],key,p[5][:80]))
print(c)
for r in rows: print('\t'.join(r))
