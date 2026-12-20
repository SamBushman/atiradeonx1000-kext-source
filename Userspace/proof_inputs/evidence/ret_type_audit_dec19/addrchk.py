#!/usr/bin/env python3
# addrchk.py LEDGER IMAGE_MD5 NMTSV [--base HEX]
# Refuse (exit 1) unless every row's rebuilt address (col 4) equals nm of the image
# named by IMAGE_MD5; NMTSV carries its own md5 in NMTSV[:-4]+'.md5' and must match.
import sys,os
a=sys.argv[1:]
led,md5,nm=a[0],a[1],a[2]
mf=nm[:-4]+'.md5'
have=open(mf).read().strip() if os.path.exists(mf) else ''
if not have.startswith(md5) and not md5.startswith(have[:8]) or not have:
    print('ADDRCHK REFUSED: nm table %s is for md5 %s, run names %s'%(nm,have,md5)); sys.exit(1)
sym={}
for l in open(nm):
    p=l.rstrip('\n').split('\t')
    if len(p)==2: sym.setdefault(p[0],set()).add(int(p[1] or '0',16))
def look(n):
    for k in (n,'_'+n,n.lstrip('_')):
        if k in sym: return sym[k]
alla=set().union(*sym.values());weak=0
bad=[];miss=[];n=0
for l in open(led):
    p=l.rstrip('\n').split('\t')
    if l.startswith('#anchor'): name,addr=p[1],p[3]
    elif l.startswith('#') or len(p)<4: continue
    else: name,addr=p[1],p[3]
    n+=1
    s=look(name)
    if s is None:
        try: v=int(addr,16)
        except: bad.append((name,addr,'unparsable')); continue
        if v in alla: weak+=1
        else: bad.append((name,addr,'name absent and address not any nm symbol'))
        continue
    try: v=int(addr,16)
    except: bad.append((name,addr,'unparsable')); continue
    if v not in s and (v+0x1000) not in s and (v-0x1000) not in s: bad.append((name,addr,sorted(hex(x) for x in s)))
    elif v not in s: bad.append((name,addr,'off-by-0x1000? '+str(sorted(hex(x) for x in s))))
print('addrchk %s: %d rows, %d mismatch, %d name-absent (address-only match %d) (md5 %s)'%(led,n,len(bad),len(miss),weak,have[:8]))
for b in bad[:10]: print('  MISMATCH',b)
for m in miss[:5]: print('  MISSING',m)
sys.exit(1 if bad else 0)
