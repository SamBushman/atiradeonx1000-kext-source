import sys,glob,csv,re
bl,hd=sys.argv[1],sys.argv[2]
names=dict(l.rstrip('\n').split('\t')[:2] for l in open(sys.argv[3]) if not l.startswith('#')) if len(sys.argv)>3 else {}
rows={}
for l in open(bl):
    i,a=l.rstrip('\n').split('\t'); rows[i]=set(a.split(','))
hit={l.split()[3] for f in glob.glob(hd+'/*_hits.txt') for l in open(f) if len(l.split())==4}
led={r[1]:r for r in csv.reader(open('wt/Userspace/PROOF_LEDGER.tsv'),delimiter='\t') if r and r[0]=='libGLProgrammability'}
for i,s in rows.items():
    n=names.get(i,i)
    r=led.get(n); m=re.search(r'blocks hit (\d+)/(\d+); uncovered: ([0-9a-f,]+)',r[8]) if r else None
    unc=set(m.group(3).split(',')) if m else set()
    print('%-44s directed %4d/%-4d  default-uncovered %3d -> after %3d  state=%s'%(n,len(s&hit),len(s),len(unc),len(unc-hit),r[5] if r else '?'))
