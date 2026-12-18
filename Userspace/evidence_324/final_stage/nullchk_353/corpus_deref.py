import re,glob,sys
names=[l.split('\t')[0] for l in open('/tmp/aud/screen2_nl.txt') if l.strip()]
funcs={}
for f in sorted(glob.glob('part_*.c')):
    t=open(f,errors='replace').read()
    for m in re.finditer(r'/\* (\S+) @ 0x[0-9a-f]+ \((\d+) bytes\) \*/\n(.*?)(?=\n/\* \S+ @ 0x|\Z)',t,re.S):
        funcs[m.group(1)]=m.group(3)
res=[]
for n in names:
    b=funcs.get(n)
    if b is None: res.append((n,'NOSRC',[],[])); continue
    head=b.split('{',1)[0]; body=b.split('{',1)[1] if '{' in b else ''
    pm=re.search(r'\(([^)]*)\)',head); params=set(x.strip() for x in pm.group(1).split(',')) if pm else set()
    tests=[]
    for m in re.finditer(r'if \((?:\(?\w+\)?\s*)?(!?)\(?(\w+)\)?\s*(==|!=)?\s*(?:\([^)]*\)\s*)?(?:0x0|0)?\)',body):
        pass
    hits=[]
    for m in re.finditer(r'if \(\s*(!?)\s*(\w+)\s*(?:(==|!=)\s*(?:\([^)]*\)\s*)?(?:0x0|0)\b)?\s*\)',body):
        v=m.group(2)
        if not re.match(r'(param_\d+|this|[a-z]\w*|iVar\d+|puVar\d+|pcVar\d+|ppuVar\d+|plVar\d+|pp\w+|p\w+)$',v): continue
        pre=body[:m.start()]
        if re.search(r'(\*\s*\(?\s*\w*\s*\*?\)?\s*\(?\s*%s\b|\b%s\s*\[|\*%s\b|\*\(\w+ \*\)\(%s\s*[+-])'%(v,v,v,v),pre):
            hits.append((v,v in params))
    res.append((n,'OK',sorted(params),hits))
tot=0;arg=0;fn_with=0;fn_arg=0
for n,st,pr,h in res:
    if h: fn_with+=1; tot+=len(h); a=[x for x in h if x[1]]; arg+=len(a); fn_arg+= 1 if a else 0
print('functions',len(res),'NOSRC',sum(1 for r in res if r[1]=='NOSRC'),'functions with a post-deref test in corpus C',fn_with,'tests',tot,'on a parameter/this',arg,'functions with such arg test',fn_arg)
open('/tmp/aud/corpus_deref.tsv','w').write('\n'.join('%s\t%s\t%s'%(n,st,';'.join('%s%s'%(v,'(arg)' if a else '') for v,a in h)) for n,st,pr,h in res))
