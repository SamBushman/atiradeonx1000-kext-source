#!/usr/bin/env python3
"""frame_extent_audit.py LINK_TREE... - in a LINKED tree (rewrites.mirror_frame applied) every constant-offset access of `ghidra_frame` must lie inside the declared
`unsigned long long ghidra_frame[N]` extent (N*8 bytes); an access past it is the #358 / #282 class again (it reaches a neighbouring compiler-placed local).
Checked forms:  *(T *)((char *)ghidra_frame + K) | ((T *)((char *)ghidra_frame + K))[i] | P = (T *)((char *)ghidra_frame + K) then P[i] / *(U *)((int)P + J) | P + i
Also counted: bare `(char *)ghidra_frame + K` pointers handed to calls (width unknown here; memcpy/memset sizes are frame_mem_fit_audit's job).
Output: OUT file:line function K width extent text ; summary line per tree.  Exit 1 when an outlier is found."""
import re, glob, sys
SZ={'unsigned int':4,'int':4,'float':4,'double':8,'longlong':8,'unsigned long long':8,'unsigned long':4,'long':4,'short':2,'unsigned short':2,'char':1,'unsigned char':1,'byte':1,'uint':4,'ushort':2,'undefined4':4,'undefined2':2,'undefined1':1,'undefined8':8,'ulonglong':8}
T='(' + '|'.join(sorted((re.escape(k) for k in SZ), key=len, reverse=True)) + ')'
FR=re.compile(r'unsigned long long ghidra_frame\[(\d+)\]')
A1=re.compile(r'\*\(\s*'+T+r'\s*\*\)\s*\(\(char \*\)ghidra_frame \+ (\d+)\)')
A2=re.compile(r'\(\(\s*'+T+r'\s*\*\)\s*\(\(char \*\)ghidra_frame \+ (\d+)\)\)\s*\[\s*(0x[0-9a-fA-F]+|\d+)\s*\]')
A3=re.compile(r'([A-Za-z_]\w*)\s*=\s*\(\(\s*'+T+r'\s*\*\)\s*\(\(char \*\)ghidra_frame \+ (\d+)\)\)\s*;')
HDR=re.compile(r'^/\* (\S+) @ 0x')
tot=0; out=0; chk=0; bare=0
for d in sys.argv[1:]:
  tchk=tout=tbare=0; nfn=0
  for f in sorted(glob.glob(d+'/part_*.c')):
    L=open(f,errors='replace').read().split('\n'); fn=None; N=None; alias={}
    for i,l in enumerate(L,1):
      m=HDR.match(l)
      if m: fn=m.group(1); N=None; alias={}; nfn+=1; continue
      m=FR.search(l)
      if m: N=int(m.group(1))*8; continue
      if 'ghidra_frame' not in l and not alias: continue
      if N is None:
        if 'ghidra_frame' in l: print('NOEXTENT',f,i,fn,l.strip()[:80])
        continue
      for u in A2.finditer(l):
        k=int(u.group(2))+int(u.group(3),0)*SZ[u.group(1)]; w=SZ[u.group(1)]; tchk+=1
        if k+w>N: tout+=1; print('OUT',f.split('/')[-1]+':%d'%i,fn,k,w,N,u.group(0)[:70])
      l2=A2.sub('',l)
      for u in A1.finditer(l2):
        k=int(u.group(2)); w=SZ[u.group(1)]; tchk+=1
        if k+w>N: tout+=1; print('OUT',f.split('/')[-1]+':%d'%i,fn,k,w,N,u.group(0)[:70])
      for u in A3.finditer(l):
        alias[u.group(1)]=(int(u.group(3)),SZ[u.group(2)])
      for p,(k0,w) in list(alias.items()):
        for u in re.finditer(r'\b'+p+r'\s*\[\s*(0x[0-9a-fA-F]+|\d+)\s*\]',l):
          k=k0+int(u.group(1),0)*w; tchk+=1
          if k+w>N: tout+=1; print('OUT',f.split('/')[-1]+':%d'%i,fn,k,w,N,u.group(0)[:70])
        for u in re.finditer(r'\*\(\s*'+T+r'\s*\*\)\s*\(\(int\)\s*'+p+r'\s*\+\s*(0x[0-9a-fA-F]+|\d+)\)',l):
          k=k0+int(u.group(2),0); ww=SZ[u.group(1)]; tchk+=1
          if k+ww>N: tout+=1; print('OUT',f.split('/')[-1]+':%d'%i,fn,k,ww,N,u.group(0)[:70])
      tbare+=len(re.findall(r'\(char \*\)ghidra_frame \+ \d+\)(?!\))',l))
  print('TREE',d,'functions',nfn,'checked-accesses',tchk,'outliers',tout,'bare-pointer-uses',tbare)
  out+=tout
sys.exit(1 if out else 0)
