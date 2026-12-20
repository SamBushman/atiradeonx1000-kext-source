import sys,re,random,os,collections
sys.path.insert(0,os.path.expanduser('~/wt_perf_p2/Userspace/proof_inputs/gld_h7_dec19')); sys.path.insert(0,os.environ.get('SCR','/tmp/claude-1000/-var-home-sam/825cd26b-b335-442f-b091-5a5b21db0d9c/scratchpad'))
import emu_cov_gld as E, pickcov
spec=open(sys.argv[1]).read(); N=int(sys.argv[2]); R=random.Random(1)
parts=re.split(r'(?m)^(?=func )',spec); hdr=parts[0]; alts={p.split()[1]:p for p in parts[1:]}
addr={l.split('\t')[0]:int(l.split('\t')[1],16) for l in open(sys.argv[1].replace('.spec','.rows.tsv')) if not l.startswith('#')}
out=[]
for n,a in addr.items():
    c=collections.Counter()
    for i in range(N):
        r,ret,_=E.run(pickcov.samples(hdr+alts[n],R),a,'m')
        c['normal' if ret and ret[0]=='True' else r[:28]]+=1
    out.append('%s\t%d\t%s'%(n,c['normal'],dict(c.most_common(3))))
open(sys.argv[1].replace('.spec','.measure.tsv'),'w').write('\n'.join(out)+'\n')
print(sum(1 for l in out if int(l.split('\t')[1])>=N//2),'of',len(out),'members with >=half normal')
