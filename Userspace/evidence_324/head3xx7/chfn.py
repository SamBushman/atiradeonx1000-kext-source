import subprocess,re,sys
tree,base,corp=sys.argv[1:4]
d=subprocess.run(['git','-C',tree,'diff','-U0',base,'HEAD','--',corp],capture_output=True,text=True).stdout
names=set();f=None
for l in d.split('\n'):
    if l.startswith('+++ b/'): f=l[6:]; src=open(tree+'/'+f,errors='replace').read().split('\n') if f.endswith('.c') else None
    m=re.match(r'@@ -\S+ \+(\d+)(?:,(\d+))? @@',l)
    if m and src:
        s=int(m.group(1)); n=int(m.group(2) or 1)
        for ln in range(s,s+max(n,1)):
            i=min(ln-1,len(src)-1)
            while i>=0:
                mm=re.match(r'/\* (\S+) @ 0x',src[i])
                if mm: names.add(mm.group(1)); break
                i-=1
print('\n'.join(sorted(names)))
