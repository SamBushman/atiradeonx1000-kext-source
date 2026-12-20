#!/usr/bin/env python3
"""rotpartners.py (fork F, Dec 20): tolerant rot partners for G's ROT-WEAK rows (batch2_verdicts.tsv). A partner P for target T: P's arg kinds (ptr/non-ptr, by spec position) are a prefix-compatible match of T's, P is >= 60 bytes, and the emulator runs P NORMAL on >= 5 of 6 trials drawn from T's own spec alternative (so the head-vs-stock rot control has both sides normal). DT (digest difference) is not emulator-visible; partners are different functions of the same family, which differ by construction. Output rotpartners.tsv: row, partner, partner_addr, size, normal_trials."""
import sys,re,random,os,glob
sys.path.insert(0,os.path.expanduser('~/wt_perf_p2/Userspace/proof_inputs/gld_h7_dec19')); sys.path.insert(0,os.environ.get('SCR','/tmp/claude-1000/-var-home-sam/825cd26b-b335-442f-b091-5a5b21db0d9c/scratchpad'))
import emu_cov_gld as E, pickcov
S=sys.argv[1]  # b2 dir
weak=[l.split('\t')[0] for l in open(S+'/batch2_verdicts.tsv') if l.split('\t')[3]=='ROT-WEAK']
alts={};hdrs={};addr={};size={}
for f in glob.glob('fam_gld_*.spec'):
    fam=f[8:-5]; s=open(f).read(); parts=re.split(r'(?m)^(?=func )',s); hdrs[fam]=parts[0]
    for p in parts[1:]: alts.setdefault(p.split()[1],(fam,p))
    for l in open(f.replace('.spec','.rows.tsv')):
        if l.startswith('#'): continue
        c=l.rstrip('\n').split('\t'); addr[c[0]]=int(c[1],16); size[c[0]]=int(c[2])
def kinds(p): return ['p' if ' ptr ' in l else 'i' for l in p.split('\n') if l.startswith('  arg ')]
out=[]
for t in weak:
    if t not in alts: out.append((t,'-','','','no-spec')); continue
    fam,tp=alts[t]; tk=kinds(tp); cands=[]
    for n,(f2,pp) in alts.items():
        if n==t or n not in addr or size[n]<60: continue
        pk=kinds(pp)
        if len(pk)<=len(tk) and pk==tk[:len(pk)] and 'initStaticLocals' not in n: cands.append(n)
    random.Random(7).shuffle(cands); good=[]
    for n in cands:
        ok=0; R=random.Random(3)
        for i in range(6):
            r,ret,_=E.run(pickcov.samples(hdrs[fam]+tp,R),addr[n],'rp')
            ok+= bool(ret and ret[0]=='True')
        if ok>=5: good.append((n,ok))
        if len(good)>=3: break
    for n,ok in good: out.append((t,n,hex(addr[n]),str(size[n]),'%d/6'%ok))
    if not good: out.append((t,'-','','','none-found(%d cands)'%len(cands)))
    print(t,[g[0] for g in good],flush=True)
open('rotpartners.tsv','w').write('#row\tpartner\tpartner_stock_addr\tpartner_size\tnormal_trials_on_row_spec\n'+'\n'.join('\t'.join(x) for x in out)+'\n')
