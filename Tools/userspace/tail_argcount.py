#!/usr/bin/env python3
"""For stock functions that end in a tail call with entry-valued argument registers, compare the declared parameter count with the number of
arguments the corpus passes at the function's LAST call statement. usage: tail_argcount.py tail_pass.tsv PARTS_DIR"""
import sys,re,glob
rows=[l.rstrip('\n').split('\t') for l in open(sys.argv[1])]
want={}
for r in rows:
    if r[3].startswith('TAIL'): want.setdefault(int(r[1],16),[]).append(r)
src={}
for p in glob.glob(sys.argv[2]+'/part_*.c'):
    t=open(p,errors='replace').read()
    ms=list(re.finditer(r'^/\* (\S+) @ (0x[0-9a-f]+) \((\d+) bytes\) \*/\n',t,re.M))
    for i,m in enumerate(ms):
        end=ms[i+1].start() if i+1<len(ms) else len(t)
        src[int(m.group(2),16)]=(m.group(1),t[m.end():end])
def nargs(call):
    # call = text starting at '(' of the last argument list
    d=0;n=0;seen=False
    for c in call:
        if c=='(': d+=1
        elif c==')':
            d-=1
            if d==0: return n+1 if seen else 0
        elif c==',' and d==1: n+=1
        elif d>=1 and not c.isspace(): seen=True
    return None
for a,rs in sorted(want.items()):
    if a not in src: continue
    nm,body=src[a]
    hdr=body.split('{',1)[0]
    ps=[x for x in re.sub(r'^[^(]*\(','',hdr.split('\n',1)[0]).rstrip(')').split(',') if x.strip()]
    decl=len(ps)
    b=body.split('{',1)[1]
    # last call statement: find the last ');' before the final 'return' or '}'
    stmts=[m.start() for m in re.finditer(r'\)\s*;',b)]
    if not stmts: continue
    e=stmts[-1]
    # walk back to the matching '(' of that argument list
    d=0;i=e
    while i>=0:
        if b[i]==')': d+=1
        elif b[i]=='(':
            d-=1
            if d==0: break
        i-=1
    n=nargs(b[i:e+1])
    pre=min(int(r[4]) for r in rs)
    if n is not None and decl>=1 and n<min(decl,pre):
        print('%s\t%s\tdeclared=%d\tentry-valued regs at tail=%d\tC last call passes %d\t%s' % (nm,hex(a),decl,pre,n,re.sub(r'\s+',' ',b[max(0,i-60):e+2])[-110:]))
