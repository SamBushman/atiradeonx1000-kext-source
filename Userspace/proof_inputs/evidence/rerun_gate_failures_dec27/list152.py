import glob,os,collections,re,sys
W=os.path.expanduser('~/g5logs/proof_ledger/wt/Userspace')
st={};notes={}
for l in open(W+'/PROOF_LEDGER.tsv'):
    p=l.rstrip('\n').split('\t')
    if len(p)>8 and not l.startswith('#'): st[(p[0],p[1])]=p[5]; notes[(p[0],p[1])]=p[8]
corp={'xrr':'GLEngine','xg':'GLDriver','xsmp_gld':'GLDriver','xsmp_gle':'GLEngine','xsmp_va':'VA','xsmp_ga':'GA','xga':'GA','xva':'VA','xop':'GLDriver','xrz':'GLDriver','x26':'GLDriver','x25':'GLDriver','x24':'GLDriver'}
pt={}
for l in open(W+'/proof_inputs/gleng_per_trial_credit.tsv'):
    p=l.rstrip('\n').split('\t')
    if len(p)>2 and not l.startswith('#'): pt[(p[0],p[1])]=p[2]
res=collections.defaultdict(list)
for f in sorted(glob.glob('x*/eval.tsv')):
    d=f.split('/')[0]; c=next((v for k,v in corp.items() if d.startswith(k)),None)
    if not c: continue
    for l in open(f):
        p=l.rstrip('\n').split('\t')
        if l.startswith('#') or len(p)<10: continue
        res[(c,p[0])].append((d,p[1:10]))
rows=[]
for k,v in res.items():
    if st.get(k)!='VERIFIED-DIFFERENTIAL': continue
    if any(x[1][8].strip()=='PASS' for x in v): continue
    d,q=v[-1]
    trials,rdt,s0,sdt,rot,rb,blk,unc,_=q
    ft=[]
    if int(rdt)>0: ft.append('realDT')
    if int(sdt)>0: ft.append('sameDT')
    if int(s0)<20: ft.append('stock0<20')
    if int(rb)<20: ft.append('rotboth<20')
    h,t=blk.split('/')
    if h!=t: ft.append('blocks')
    m=re.search(r'runs: ([^|]*)',notes[k]); runs=m.group(1).strip() if m else ''
    rows.append((k[0],k[1],runs[:120],pt.get(k,'')[:140],d,trials,rdt,s0,sdt,rot,rb,blk,'+'.join(ft)))
rows.sort()
hdr='corpus\tfunction\toriginal_credit_runs\toriginal_per_trial_credit_note\trerun_dir\trerun_trials\trerun_realDT\trerun_stock0\trerun_sameDT\trerun_rotDT\trerun_rotboth\trerun_blocks\trerun_failure'
out=sys.argv[1]
open(out,'w').write(hdr+'\n'+''.join('\t'.join(r)+'\n' for r in rows))
print(len(rows),collections.Counter(r[0] for r in rows),'realDT>0:',sum(1 for r in rows if int(r[6])>0),'with per-trial note:',sum(1 for r in rows if r[3]))
