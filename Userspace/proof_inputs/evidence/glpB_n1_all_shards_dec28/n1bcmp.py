import re,sys,os,glob
base=sys.argv[1]
def norm(l): return re.sub(r' r3=[0-9a-f]+','',re.sub(r'st=(6|10|11|14|31)\b','st=X',l))
def key(l): return re.match(r'(AT \S+\s+trial \d+ mode \d+):',l)
tot={}
for sh in sorted(os.listdir(base)):
    d=os.path.join(base,sh)
    if not os.path.exists(d+'/head_F0.out'): continue
    for side in ('head','stock'):
        f0=open(f'{d}/{side}_F0.out').read().split('\n')
        for fill in ('F5','Ff','X05','X5f'):
            p=f'{d}/{side}_{fill}.out'
            if not os.path.exists(p): print(sh,side,fill,'MISSING'); continue
            fx=open(p).read().split('\n')
            rows=set(); rawrows=set()
            if len(f0)!=len(fx): print(sh,side,fill,'LINECOUNT',len(f0),len(fx))
            for a,b in zip(f0,fx):
                if a!=b:
                    m=key(a); r=m.group(1).split()[1] if m else '?'
                    rawrows.add(r)
                    if norm(a)!=norm(b): rows.add(r)
            print(sh,side,fill,'lines',len(f0),len(fx),'raw-diff rows',len(rawrows),'n1-diff rows',sorted(rows))
