import re,sys,glob
out=[]
for d in sys.argv[1:]:
  for f in sorted(glob.glob(d+'/**/*.c',recursive=True)):
    if '/x86' in f or '/i386' in f: continue
    txt=open(f,errors='replace').read()
    for fn in re.split(r'(?m)^(?=/\* [A-Za-z_0-9.$]+ @ 0x)',txt):
        m=re.match(r'/\* (\S+) @',fn)
        if not m or '{' not in fn: continue
        hdr,body=fn.split('{',1)
        # declarations: lines before first blank line / statement
        decls=re.findall(r'(?m)^  (?!return|if|while|for|do|else|switch|case|goto)(?:[A-Za-z_][\w ]*?[ \*]+)(\w+)\s*(?:\[[^\]]*\])?\s*;\s*$',body)
        for v in set(decls):
            if re.search(r'\b'+v+r'\b',hdr): continue
            uses=len(re.findall(r'\b'+v+r'\b',body))
            if uses<=1: continue
            w=len(re.findall(r'(?<![=!<>])\b'+v+r'\b\s*(?:\[[^\]]*\]\s*)?(?:=|\+=|-=|\|=|&=|\^=|<<=|>>=|\+\+|--)(?!=)',body))+len(re.findall(r'(?:\+\+|--)\s*'+v+r'\b',body))+len(re.findall(r'&\s*\(?\s*'+v+r'\b',body))+len(re.findall(r'\b'+v+r'\b\s*\[',body))
            if w==0: out.append((d,f.split('/')[-1],m.group(1),v,uses))
for o in out: print('\t'.join(map(str,o)))
print(len(out),file=sys.stderr)
