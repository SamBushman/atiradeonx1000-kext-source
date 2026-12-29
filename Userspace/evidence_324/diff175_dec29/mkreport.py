import re,collections,os
rows=[l.rstrip('\n').split('\t') for l in open('comp_all.tsv')]
bat={}
if os.path.exists('battery47.tsv'):
    for l in open('battery47.tsv'):
        p=l.rstrip('\n').split('\t')
        if len(p)>7 and not l.startswith('#'): bat[p[1]]=(p[2],p[7])
out=open('result175.tsv','w'); out.write('#function\tsmt_verdict\tbattery\tcallees\tcallee_conditions\tdetail\tclass\n')
cnt=collections.Counter()
for p in rows:
    n,v,callees,cond,det=p[1],p[2],p[4],p[5],p[6]
    b=bat.get(n,('',''))
    bv=b[0] if b[0] else ('pending' if v=='EQUIVALENT' else '-')
    vb=v.split('(')[0]
    if v=='EQUIVALENT':
        cl='EQUIVALENT-now-closable' if (not callees or all('PROVEN' in c or 'VERIFIED' in c for c in cond.replace(';','\n').splitlines() and [x.split('=')[-1] for x in cond.split(';') if x.strip()] or [])) else 'EQUIVALENT-conditional-on-callees'
        if not callees: cl='EQUIVALENT-now-closable'
    elif vb=='EQUIVALENT-BOUNDED': cl='BOUNDED-loop(K=3)-not-closable'
    elif v=='DIFFERENT': cl='DIFFERENT-triage'
    else:
        d=det
        if 'loop structure' in d: cl='UNKNOWN-loop-structure'
        elif 'ABI non-aliasing' in d: cl='UNKNOWN-abi-nonaliasing-infeasible'
        elif 'symbol-identity' in d or 'lis/addis' in d: cl='UNKNOWN-data-address-difference'
        elif 'bctr' in d: cl='UNKNOWN-jump-table'
        elif 'solver unknown' in d or 'row timeout' in d or 'path explosion' in d: cl='UNKNOWN-solver-limit'
        elif 'induction' in d: cl='UNKNOWN-induction'
        else: cl='UNKNOWN-other'
    cnt[cl]+=1
    out.write('\t'.join([n,v,bv,callees,cond.replace('\t',' '),det[:200].replace('\t',' '),cl])+'\n')
print(cnt)
