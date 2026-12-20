#!/usr/bin/env python3
"""pickcov.py SPEC STOCK_ENTRY_HEX SIZE_HEX N [seed]: emulator coverage of the spec's first `func` (stock image), sampling every `pick`/`arg N pick` by hand N times; prints union leader coverage vs the PROOF_LEDGER unhit list."""
import sys,re,random,os,csv
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import emu_cov_va as E
def samples(t,R):
    def f(m):
        vs=m.group(3).split(); return '%sset %s %s'%(m.group(1),m.group(2),R.choice(vs))
    t=re.sub(r'(?m)^(\s*)pick (\S+) (.*)$',f,t)
    def g(m): return '%sarg %s pick %s'%(m.group(1),m.group(2),R.choice(m.group(3).split()))
    t=re.sub(r'(?m)^(\s*)arg (\S+) pick (.*)$',g,t)
    def h(m):
        vs=m.group(4).split(); v=R.choice(vs); return '%sfnq %s %s %s'%(m.group(1),m.group(2),m.group(3),v)
    return re.sub(r'(?m)^(\s*)fnq (\S+) (\S+) (.*)$',h,t)
def ledger_unhit(name):
    for l in open(os.path.expanduser('~/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv')):
        c=l.rstrip('\n').split('\t')
        if len(c)>9 and c[0]=='VA' and c[1]==name:
            m=re.search(r'uncovered: ([0-9a-f,]+)',c[8]); return set(int(x,16) for x in m.group(1).split(',')) if m else set(),c[8][:80]
    return set(),''
if __name__=='__main__':
    t=open(sys.argv[1]).read(); lo=int(sys.argv[2],16); n=int(sys.argv[3],16); N=int(sys.argv[4]); R=random.Random(int(sys.argv[5]) if len(sys.argv)>5 else 1)
    name=re.search(r'(?m)^func (\S+)',t).group(1); unh,_=ledger_unhit(name)
    allc=set(); bad=0
    parts=re.split(r'(?m)^(?=func )',t); hdr=parts[0]; alts=parts[1:]
    for i in range(N*len(alts)):
        try: r,ret,c=E.run(samples(hdr+alts[i%len(alts)],R),lo,'pc')
        except Exception as e: bad+=1; continue
        c={a for a in c if lo<=a<lo+n}; allc|=c
    print(name,'union instrs',len(allc),'unhit-from-ledger',len(unh),'now hit',len(unh&allc),'still',sorted('%x'%a for a in unh-allc),'errors',bad)
