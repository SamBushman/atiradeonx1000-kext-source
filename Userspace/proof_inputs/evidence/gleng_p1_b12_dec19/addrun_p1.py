import sys
tag=sys.argv[1]; n=int(sys.argv[2]); R='../wt/Userspace/proof_inputs'; run='gleng_'+tag
ok=[l.strip() for l in open('p1_%s_credited.txt'%tag) if l.strip()]
row=[run,'GLEngine','%s/%s_ledger.tsv'%(run,run),'0','0','solo',str(n),'0',run,'%s/%s_diffs.tsv'%(run,run),'yes','0:%d'%n,'%s/%s_coverage.tsv'%(run,run),'fork H Dec 19 P1 (real) on GLEngine b12a5097 md5 3e00644a9c24ee17bd2b94c38f72f0c8, fuzz ~/rung3/gleng_b12a5097/gleng_link/GLEngine_rebuilt; ~/rung3/gleng_pt/%s_b12 (gleng_pt.sh): head 100 trials (fnfuzz_cov, LISTDIFFS=2, COVBLOCKS/COVOUT) + same-copy + rot control; PER-TRIAL block credit by an_gleng.py (stock st=0 trials credit the whole trial, otherwise all but the last block); qualifying rule: real DT 0, sc DT 0, stock-normal>=20, rot DT>=20 and rot both-normal>=20; rows failing the rule carry blocks_hit 0'%tag,'GLEngine b12a5097 per-trial run']
open(R+'/runs.tsv','a').write('\t'.join(row)+'\n')
open(R+'/run_heads.tsv','a').write('%s\t3e00644a9c24ee17bd2b94c38f72f0c8\n'%run)
f=open(R+'/gleng_per_trial_credit.tsv','a')
for nm in ok: f.write('GLEngine\t%s\tper-trial block credit verified (%s on head 3e00644a): stock st=0 trials counted per trial, all blocks entered, same-copy 0 differ, rot informative\n'%(nm,run))
print(len(ok),'PTC rows')
