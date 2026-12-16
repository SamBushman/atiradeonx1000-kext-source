import re,sys
pat=re.compile(r'^(?:AT|DT) (\S+)\s+trial (\d+) mode (\d+)\S*: stock st=(\d+) r3=([0-9a-f]+) dg=([0-9a-f]+) \| rebuilt st=(\d+) r3=([0-9a-f]+) dg=([0-9a-f]+)')
names=set(l.strip() for l in open(sys.argv[1]))
for fn in sys.argv[2:]:
    for l in open(fn,errors='replace'):
        if l[0]!='A' and l[0]!='D': continue
        m=pat.match(l)
        if not m or m.group(1) not in names: continue
        g=m.groups()
        if g[3]=='14' or g[6]=='14': continue
        if (g[3],g[5])!=(g[6],g[8]) or g[4]!=g[7]: sys.stdout.write(fn.split('/')[-2]+' '+l)
