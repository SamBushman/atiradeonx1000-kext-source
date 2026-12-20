#!/usr/bin/env python3
"""gld_gap.py (fork F, Dec 20): GLDriver COVERAGE-GAP guards for G's batch 2 (ba0b3a4e). For each COVERAGE-GAP row: every unreached true-extent leader -> its guarding conditional branch in a REACHED block (taken/fall side needed, the compare), and the compare register traced to an arg or a base+field (as gap_trace.py). Output gld_gap_sources.tsv.
usage: gld_gap.py B2DIR(with b2_*.txt, batch2_verdicts.tsv, lead_s.tsv)"""
import sys,os,re,collections
sys.path.insert(0,os.path.expanduser('~/wt_perf_p2/Tools/userspace/emu')); import solve_reach as sr
D=sys.argv[1]
img=sr.Image(os.path.expanduser('~/g5logs/proof_ledger/ca/img/'+os.environ.get('GAPIMG','stock_gld_ATIRadeonX1000GLDriver')))
led={}
for l in open(os.path.expanduser('~/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv')):
    c=l.rstrip('\n').split('\t')
    if c[0]==os.environ.get('GAPCORP','GLDriver'): led[c[1]]=int(c[2],16)
leaders={}
if os.environ.get('GAPB'):
    idn={l.split('\t')[0]:l.split('\t')[1] for l in open(os.environ['GAPL'])}
    for l in open(os.environ['GAPB']):
        c=l.rstrip('\n').split('\t')
        if c[0] in idn: leaders[idn[c[0]]]=sorted(int(x,16) for x in c[1].split(',') if x)
for l in ([] if os.environ.get('GAPB') else open(D+'/lead_s.tsv')):
    c=l.rstrip('\n').split('\t')
    if len(c)>=5: leaders[c[1]]=sorted(int(x,16) for x in c[4].split(',') if x)
uncov={}
if len(sys.argv)>2:
    for l in open(sys.argv[2]):
        c=l.rstrip('\n').split('\t')
        if len(c)>9 and c[8] not in('-','uncov','uncovered','') : uncov[c[0]]=[int(x,16) for x in c[8].split(',') if x]
for fam in (() if len(sys.argv)>2 else ('Inst','ValueKey','IRInst')):
    for l in open('%s/b2_%s.txt'%(D,fam),errors='replace'):
        if l.startswith('ROW') and 'COVERAGE-GAP' in l:
            m=re.match(r'ROW (\S+) .*? uncov (\S*)',l.strip())
            if m: uncov[m.group(1)]=[int(x,16) for x in m.group(2).split(',') if x]
exec(open(os.path.dirname(os.path.abspath(__file__))+'/gap_trace.py').read().split('def func_ins')[1].split('for r in rows:')[0].join(['def func_ins','']) if False else '')
src=open(os.path.dirname(os.path.abspath(__file__))+'/gap_trace.py').read()
body=src[src.index('ARGS='):src.index('for r in rows:')]
cache={}
exec(body)
CB={'beq','bne','blt','bge','bgt','ble','bnl','bng','bdnz','bdz','bso','bns'}
out=[]
for row,unc in sorted(uncov.items()):
    if row not in led or row not in leaders: out.append((row,'','','','','no-ledger/lead','','')); continue
    entry,ins=func_ins(row); lead=leaders[row]; uset=set(unc)
    def bstart(a):
        b=[x for x in lead if x<=a]; return b[-1] if b else entry
    for L in unc:
        for a,i in ins.items():
            if i.mnemonic in CB or i.mnemonic=='b':
                try: t=int(i.op_str.split(',')[-1].strip(),0)
                except: continue
                taken=(t==L)
                fall=(a+4==L and i.mnemonic!='b')
                if not (taken or fall): continue
                if i.mnemonic=='b': continue
                if bstart(a) in uset: continue
                # compare feeding the branch
                ca=None
                for k in range(1,10):
                    q=a-4*k; j=ins.get(q)
                    if j is None: break
                    if j.mnemonic.startswith(('cmp','fcmp')) or j.mnemonic.endswith('.'): ca=q;break
                    if j.mnemonic in('bl','blr','b') or j.mnemonic in CB: break
                if ca is None: out.append((row,'%x'%L,'%x: %s %s'%(a,i.mnemonic,i.op_str),'taken' if taken else 'fall','','no-compare','','')); continue
                cj=ins[ca]; ops=[x.strip() for x in cj.op_str.split(',')]
                if not cj.mnemonic.startswith('cmp'): out.append((row,'%x'%L,'%x: %s %s'%(a,i.mnemonic,i.op_str),'taken' if taken else 'fall',cj.op_str,'other:'+cj.mnemonic,'','')); continue
                reg=ops[1]; imm=ops[-1]
                s,w=trace(ins,entry,ca,reg)
                out.append((row,'%x'%L,'%x: %s %s'%(a,i.mnemonic,i.op_str),'taken' if taken else 'fall',imm,s,w,cj.mnemonic))
open(sys.argv[3] if len(sys.argv)>3 else 'gld_gap_sources.tsv','w').write('#row\tunreached_leader\tbranch\tside_needed\tcompare_imm_or_reg\tsource\tload_width\tcmp_op\n'+'\n'.join('\t'.join(x) for x in out)+'\n')
c=collections.Counter(('arg' if x[5].startswith('arg') else 'field' if re.match(r'(arg\d+|\w+)\+0x',x[5]) else 'other') for x in out)
print(len(uncov),'rows',len(out),'guards',dict(c))
