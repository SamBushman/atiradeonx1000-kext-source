import random,subprocess,sys,os
D='/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/gld_leaf_dec28/'
hdr=open(D+'ledger_gld_leaf_nofrag.tsv').readline()
led={l.split('\t')[1]:l for l in open(D+'ledger_gld_leaf_nofrag.tsv') if not l.startswith('#')}
blk={l.split('\t')[0]:l for l in open(D+'blocks_gld_leaf_nofrag.tsv')}
names=list(led)
def score(order,tag):
    lf=D+'ord_%s.tsv'%tag; bf=D+'ordb_%s.tsv'%tag
    open(lf,'w').write(hdr+''.join(led[n] for n in order)); open(bf,'w').write(''.join(blk[led[n].split('\t')[0]] for n in order))
    out='sd_out/ord_'+tag
    subprocess.run(['python3','specdev.py','--spec',D+'auto_gld_leaf.spec','--ledger',lf,'--corpus','gld','--trials','200','--jobs','2','--out',out,'--blocks-s',bf],capture_output=True)
    t=[l.rstrip('\n').split('\t') for l in open(out+'/table.tsv')][1:]
    return sum(1 for x in t if x[1]=='EMU-CREDITABLE'),{x[0]:x[1] for x in t}
random.seed(3); best=(0,None,None)
cur=names[:]
for i in range(14):
    o=cur[:]; 
    if i: a,b=random.sample(range(len(o)),2); o[a],o[b]=o[b],o[a]
    s,v=score(o,str(i))
    print(i,s,flush=True)
    if s>=best[0]: best=(s,o,v); cur=o
print('BEST',best[0]); print('\n'.join(best[1])); print(best[2])
