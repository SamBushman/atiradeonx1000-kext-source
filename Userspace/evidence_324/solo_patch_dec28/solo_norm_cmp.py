#!/usr/bin/env python3
"""solo_norm_cmp.py (fork G, Dec 28): exact acceptance rules for the FNFUZZ_STACKFILL_SOLO controls C1..C5 (PROOF_PLAN_CRITERIA.md).
usage: solo_norm_cmp.py DIR   (DIR holds c1x_17 c1x_18 c1s_17 c1s_18 c2_18 c3_18 c3ref_17 c4_17 c4_18 c5_1..c5_4 with .out/.err/.rc as written by j443_solo_proof.sh)
Normalisation N(line) applied to BOTH sides before the byte comparison, and nothing else:
  (n1) a trial line (AT/DT/ND/UD/UNINF...) whose st= value is 6 (SIGABRT after a malloc failure) or 14 (SIGALRM, FNFUZZ_ALARM_US) in stock or rebuilt has every 'st=6'/'st=14' replaced by 'st=X': the ONLY allowed timing noise (a trial that races the 3 s alarm against an abort from a failed allocation). r3/dg/args on such a line are NOT masked;
  (n2) r3= values that are heap addresses (0x00100000..0x0fffffff) on a line with st=0 on both sides AND equal r3 on stock and rebuilt are replaced by r3=HEAP (malloc/sbrk layout differs between processes; stock==rebuilt on the same line is still required, and dg/args are not masked).
Everything else (line count, order, every other field, summary lines, RESULT) must be byte-identical. Every counter is printed; a failed control prints the first 5 differing normalised lines."""
import sys,re,os
D=sys.argv[1]
def N(l):
    l=l.rstrip('\n')
    if re.match(r'\S+ \S+\s+trial \d+ mode \d+:',l):
        if re.search(r'st=(6|14)\b',l): l=re.sub(r'st=(6|14)\b','st=X',l)
        m=re.search(r'stock st=0 r3=([0-9a-f]{8}) dg=\w+ \| rebuilt st=0 r3=([0-9a-f]{8})',l)
        if m and m.group(1)==m.group(2) and 0x00100000<=int(m.group(1),16)<=0x0fffffff: l=l.replace('r3=%s'%m.group(1),'r3=HEAP')
    return l
def load(f): return [N(l) for l in open(os.path.join(D,f),errors='replace')]
def rc(f): return int(open(os.path.join(D,f)).read().split()[0])
def cmp(a,b,name):
    A,B=load(a+'.out'),load(b+'.out')
    raw=sum(1 for x,y in zip(open(os.path.join(D,a+'.out'),errors='replace'),open(os.path.join(D,b+'.out'),errors='replace')) if x!=y)
    d=[(i,x,y) for i,(x,y) in enumerate(zip(A,B)) if x!=y]
    ok=(len(A)==len(B)) and not d and rc(a+'.rc')==rc(b+'.rc')
    print('%s: %s vs %s lines %d/%d raw-diff %d normalised-diff %d rc %d/%d -> %s'%(name,a,b,len(A),len(B),raw,len(d),rc(a+'.rc'),rc(b+'.rc'),'PASS' if ok else 'FAIL'))
    for i,x,y in d[:5]: print('   <',x[:200]); print('   >',y[:200])
    return ok
def flags(f): return sum(1 for l in open(os.path.join(D,f+'.out'),errors='replace') if 'RUNINIT' in l or l.startswith('ND ') )
res=[]
res.append(cmp('c1x_17','c1x_18','C1x')); res.append(cmp('c1s_17','c1s_18','C1s'))
res.append(cmp('c1x_17','c2_18','C2'))
r3=cmp('c3ref_17','c3_18','C3'); f3=flags('c3_18'); print('C3 flag lines in c3_18: %d (must be 0)'%f3); res.append(r3 and f3==0)
r4=cmp('c4_17','c4_18','C4'); f4=(flags('c4_17'),flags('c4_18')); dts=sum(1 for l in open(os.path.join(D,'c4_18.out'),errors='replace') if l.startswith('DT ')); print('C4 flag lines old/solo %d/%d (must be equal), DT lines in c4_18 %d (must be 0)'%(f4[0],f4[1],dts)); res.append(r4 and f4[0]==f4[1] and dts==0)
ok5=True
for i in range(1,5):
    e=open(os.path.join(D,'c5_%d.err'%i),errors='replace').read(); o=os.path.getsize(os.path.join(D,'c5_%d.out'%i)); c=rc('c5_%d.rc'%i)
    g=(c==3 and o==0 and 'FNFUZZ_STACKFILL_SOLO' in e); ok5&=g; print('C5.%d rc %d out-bytes %d message %s -> %s'%(i,c,o,'FNFUZZ_STACKFILL_SOLO' in e,'PASS' if g else 'FAIL'))
res.append(ok5)
print('NON-DISCRIMINATING WARNING: flag lines in c1x_17 = %d, c2_18 = %d (if both 0, C2/C3 prove only that the SOLO path changes nothing when no row is flagged; add a ledger row that flags under STACKFILL=0/STACKFILL2=5a5a5a5a in cov17)'%(flags('c1x_17'),flags('c2_18')))
print('OVERALL',all(res))
