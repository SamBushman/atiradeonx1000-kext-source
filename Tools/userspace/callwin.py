import sys,subprocess,re
out=subprocess.run(['python3','dumpfn.py']+sys.argv[1:3],capture_output=True,text=True).stdout.split('\n')
hdr=out[0]; S=[];H=[]
for l in out[1:]:
    if ' | ' in l: a,b=l.split(' | ',1)
    else: a,b=l,''
    if a.strip(): S.append(a.rstrip())
    if b.strip(): H.append(b.rstrip())
def win(L,n=14):
    r=[]
    for i,l in enumerate(L):
        if re.search(r'\s(bl|bctrl|bla)\s',l) or l.split()[1:2]==['bl'] or l.split()[1:2]==['bctrl']:
            r.append('--- call @'+l.split()[0]+' '+' '.join(l.split()[1:]))
            r+=['   '+x[:70] for x in L[max(0,i-n):i]]
    return r
print(hdr); print('#### STOCK'); print('\n'.join(win(S))); print('#### HEAD'); print('\n'.join(win(H)))
