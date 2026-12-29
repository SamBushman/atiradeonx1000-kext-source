import sys,subprocess,os,itertools,concurrent.futures as cf
D='/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/gld_leaf_dec28/'
rows=open(D+'ledger_gld_leaf_nofrag.tsv').read().splitlines(); hdr=rows[0]; led={l.split('\t')[1]:l for l in rows[1:]}
names=list(led); W=['gldFormatAlphaBits','recordSetSourceSelect','gld_convertDestOperand','ExprRecordTable__hashByExpr']
def run(pq):
    a,b=pq; tag='%d_%d'%(names.index(a),names.index(b)); lf=D+'pairs_nf/l_%s.tsv'%tag; out='sd_out/pair_%s'%tag
    open(lf,'w').write(hdr+'\n'+led[a]+'\n'+led[b]+'\n')
    ids={led[a].split('\t')[0],led[b].split('\t')[0]}
    bf=D+'pairs_nf/b_%s.tsv'%tag; open(bf,'w').write(''.join(l for l in open(D+'blocks_gld_leaf_nofrag.tsv') if l.split('\t')[0] in ids))
    subprocess.run(['python3','specdev.py','--spec',D+'auto_gld_leaf.spec','--ledger',lf,'--corpus','gld','--trials','60','--jobs','1','--out',out,'--blocks-s',bf],capture_output=True)
    t=[l.rstrip('\n').split('\t') for l in open(out+'/table.tsv')][1:]
    r=[x for x in t if x[0]==a][0]   # row a with partner b (next row)
    return a,b,r[1],r[6],r[7]
os.makedirs(D+'pairs',exist_ok=True)
with cf.ThreadPoolExecutor(5) as ex:
    for res in ex.map(run,[(a,b) for a in W for b in names if a!=b]): print('\t'.join(res),flush=True)
