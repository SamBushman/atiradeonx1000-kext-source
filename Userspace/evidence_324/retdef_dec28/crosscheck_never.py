"""Independent cross-check: functions with r3 (f1) verdict 'never' must contain no r3 (f1) writing instruction on any decoded path; here: scan ALL decoded words (reachable or not) for a first-operand==reg write by a non-store, non-compare, non-branch mnemonic."""
import sys,re
import retdef as R
bad=0;tot=0;ex=[]
cache={}
for l in open('retdef_all.tsv'):
    q=l.rstrip('\n').split('\t')
    if l.startswith('#'): continue
    c,name,addr,size,r3,_,f1=q[:7]
    if r3!='never' and f1!='never': continue
    if c not in cache: cache[c]=R.Analyzer(c)
    A=cache[c]; a=int(addr,16)
    ins=A.decode(a,A.fns[a][1])
    for reg,v in (('r3',r3),('f1',f1)):
        if v!='never': continue
        tot+=1
        for pc,i in ins.items():
            if i is None: continue
            m=i.mnemonic.rstrip('.')
            if m.startswith(('st','cmp','fcmp','mt','b','tw','dcb','icb','sync')) : continue
            ops=[o.strip() for o in i.op_str.split(',')]
            if ops and ops[0]==reg and not (m in('mr','fmr') and len(ops)==2 and ops[1]==reg):
                bad+=1; ex.append((c,name,reg,hex(pc),i.mnemonic,i.op_str)); break
print('never checks',tot,'functions with a textual write of that reg:',bad)
for e in ex[:30]: print(e)
