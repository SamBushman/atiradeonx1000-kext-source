#!/usr/bin/env python3
"""derive_invalid.py TEMPLATE ENTRY LEADERFILE KNOWNUNHIT_HEXLIST OUT.json : search pname values (0..0x3000, 0x8000..0x8b00, a few high) that reach the still-unhit leaders (error/default arms of the dispatch tree)."""
import os,sys,json
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import emu_cov as E
tpl=open(sys.argv[1]).read(); entry=int(sys.argv[2],16); L=set(int(x,16) for x in open(sys.argv[3]).read().split(','))
want=set(int(x,16) for x in sys.argv[4].split(',')); h=lambda v:'0x%x'%v
dom=list(range(0,0x3000))+list(range(0x8000,0x8b00))+[0x10000,0x7fffffff,0x80000000,0xffffffff,0x1234567]
first={}
for N in dom:
    t=tpl
    for k,v in dict(B='0xffff0000',E='0',T='0xde1',N=h(N),P0='0x2601',P1='0',P2='0',P3='0').items(): t=t.replace('{%s}'%k,v)
    r,ret,cov=E.run(t,entry,'iv')
    for a in cov&want:
        first.setdefault(a,N)
print({ '%x'%a:h(v) for a,v in first.items()}); print('still unhit',' '.join('%x'%a for a in want-set(first)))
json.dump(sorted(set(first.values())),open(sys.argv[5],'w'))
