import re,glob,sys,os
root=sys.argv[1]
print('file\tfunction\tfloat_local\tcontext\tcount\texample')
for f in sorted(glob.glob(os.path.join(root,'part_*.c'))):
    txt=open(f).read()
    parts=re.split(r'(?m)^/\* (\w+) @ 0x[0-9a-f]+ ',txt)
    for i in range(1,len(parts),2):
        fn=parts[i]; body=parts[i+1]
        flt=set()
        for m in re.finditer(r'(?m)^\s*(?:float|double)\s+([^;(]*);',body):
            for n in m.group(1).split(','):
                n=n.strip().lstrip('*')
                if re.fullmatch(r'\w+',n): flt.add(n)
        for v in sorted(flt):
            ctx={}
            for l in body.split('\n'):
                for m in re.finditer(r'GH_F2U\(\s*%s\s*\)'%v,l):
                    a=l[:m.start()]; b=l[m.end():]
                    if re.search(r'\*\s*\(\s*(?:u?int|undefined4|uint|float|code)\s*\*\)\s*\([^=;]*\)\s*=\s*(?:\(\w+\))?\s*$',a) or re.search(r'\]\s*=\s*(?:\(\w+\))?\s*$',a): k='store-word-copy'
                    elif re.match(r'\s*[+\-]\s*(?:0x)?\w',b) : k='address-arith'
                    elif re.match(r'\s*(?:==|!=|<|>|&|\||\^|<<|>>)',b) or re.search(r'(?:==|!=|&|\||<<|>>)\s*(?:\(\w+\))?\s*$',a): k='int-compare/bitop'
                    elif re.search(r'\(\s*\w+\s*\*\s*\)\s*(?:\(\s*\w+\s*\))?\s*$',a): k='pointer-cast'
                    else: k='other-copy'
                    ctx.setdefault(k,[]).append(l.strip())
            for k,ls in ctx.items():
                if k in('address-arith','int-compare/bitop','pointer-cast'):
                    print('\t'.join([os.path.basename(f),fn,v,k,str(len(ls)),ls[0][:90]]))
