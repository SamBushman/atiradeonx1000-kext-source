#!/usr/bin/env python3
"""Lint a fnfuzz graph spec against the native parser's fixed limits
(Tests/userspace/fnfuzz.c load_graphspec, proof-ledger HEAD).  Exit 1 on any finding.
Limits mirrored: type/tname/ field type refs <=31 chars; ret/out/g* names <=47; func name <=95;
line <=8191 bytes; <=80 tokens per line (extra silently dropped); type fields <=512; <=16 args per
func (no check in C: overflow); pick values <=64; fnq/retpick/out values <=8; types<=160; funcs<=1100;
ret+retpick<=160; out<=160; g-directives<=64; spec string <=4095; every referenced type is defined."""
import sys,re
TN=('ptr','list','hash','parr','dptr','daddr','dval')
G=('gcopy','gptr','gset','gwatch','env','scandirout','retcfstr')
def lint(path):
    out=[];ct=None;cf=None;types={};refs=[];nf=0;nfunc=0;nret=0;nout=0;nglob=0;na=0
    for ln,raw in enumerate(open(path,errors='replace').read().split('\n'),1):
        if len(raw.encode())>8191: out.append((ln,'line longer than 8191 bytes'))
        line=raw.split('#',1)[0];tok=line.split()
        if not tok: continue
        if len(tok)>80: out.append((ln,'%d tokens (>80 silently dropped)'%len(tok)))
        k=tok[0]
        def chk(s,lim,what):
            if len(s)>lim: out.append((ln,'%s of %d chars > %d: %s'%(what,len(s),lim,s[:50])))
        if k=='type' and len(tok)>=3:
            chk(tok[1],31,'type name');ct=tok[1];types[ct]=ln;nf=0;cf=None;continue
        if k=='func' and len(tok)>=2:
            chk(tok[1],95,'func name');nfunc+=1;cf=tok[1];ct=None;na=0;continue
        if cf and k=='arg' and len(tok)>=3:
            na+=1
            if na>16: out.append((ln,'func %s has >16 args (overflow)'%cf))
            if tok[2]=='ptr' and len(tok)>=4: chk(tok[3],31,'arg tname');refs.append((ln,tok[3]))
            if tok[2]=='pick' and len(tok)-3>64: out.append((ln,'pick has %d values >64'%(len(tok)-3)))
            for s in tok[3:]:
                if len(s)>4095: out.append((ln,'string >4095'))
            continue
        if k=='ret' and len(tok)>=3:
            nret+=1;chk(tok[1],47,'ret name');chk(tok[2],31,'ret tname');refs.append((ln,tok[2]));ct=None;continue
        if k=='retpick' and len(tok)>=3:
            nret+=1;chk(tok[1],47,'retpick name')
            if len(tok)-2>8: out.append((ln,'retpick >8 values'))
            ct=None;continue
        if k=='out' and len(tok)>=4:
            nout+=1;chk(tok[1],47,'out name')
            if len(tok)-3>8: out.append((ln,'out >8 values'))
            ct=None;continue
        if k in G and len(tok)>=2:
            nglob+=1;chk(tok[1],47,k+' name')
            if k=='gcopy' and len(tok)>=3: chk(tok[2],31,'gcopy tname');refs.append((ln,tok[2]))
            if k=='gptr' and len(tok)>=3: chk(tok[2],31,'gptr tname');refs.append((ln,tok[2]))
            ct=None;continue
        if ct and len(tok)>=2:
            nf+=1
            if nf>512: out.append((ln,'type %s >512 fields'%ct))
            if k in TN and len(tok)>=3:
                chk(tok[2],31,k+' tname')
                if k in ('ptr','list','hash','parr'): refs.append((ln,tok[2]))
            if k=='fnqp' and len(tok)>=4: chk(tok[3],31,'fnqp tname');refs.append((ln,tok[3]))
            if k=='fnq' and len(tok)-3>8: out.append((ln,'fnq >8 values'))
    if len(types)>160: out.append((0,'%d types >160'%len(types)))
    if nfunc>1100: out.append((0,'%d funcs >1100'%nfunc))
    if nret>160: out.append((0,'ret >160'))
    if nout>160: out.append((0,'out >160'))
    if nglob>64: out.append((0,'%d g-directives >64'%nglob))
    for ln,t in refs:
        if t not in types: out.append((ln,'type %s referenced but not defined (gfind_type exit 2)'%t))
    return out
if __name__=='__main__':
    bad=0
    for p in sys.argv[1:]:
        r=lint(p)
        print('%s %s'%('FAIL' if r else 'ok  ',p))
        for ln,m in r[:12]: print('    line %d: %s'%(ln,m))
        bad+=bool(r)
    sys.exit(1 if bad else 0)
