"""fmtargs_audit.py PPCDIR FUNC:FIXEDARGS... : for each call of FUNC with a string-literal format, count conversions vs values passed (args after the format)."""
import re,glob,sys
def split_args(s,i):
    d=1;a=[];cur='';j=i
    while d and j<len(s):
        c=s[j]
        if c=='"':
            k=j+1
            while s[k]!='"': k+= 2 if s[k]=='\\' else 1
            cur+=s[j:k+1]; j=k+1; continue
        if c in '([{': d+=1
        elif c in ')]}': d-=1
        if d==0: break
        if c==',' and d==1: a.append(cur.strip()); cur=''
        else: cur+=c
        j+=1
    a.append(cur.strip()); return a,j
def nconv(fmt):
    return len(re.findall(r'%(?!%)[-+ #0]*[0-9*]*(?:\.[0-9*]+)?[hlL]*[a-zA-Z]',fmt.replace('%%','')))
D=sys.argv[1]; bad=0; tot=0
for spec in sys.argv[2:]:
    fn,fixed=spec.split(':'); fixed=int(fixed)   # number of args before the format
    for p in sorted(glob.glob(D+'/part_*.c')):
        s=open(p,errors='replace').read()
        for m in re.finditer(r'\b'+fn+r'\)?\(',s):
            line=s.count('\n',0,m.start())+1
            # skip definitions
            head=s[max(0,m.start()-3):m.start()]
            args,_=split_args(s,m.end())
            if len(args)<=fixed or not args[fixed].lstrip().startswith('"'): continue
            lit=''.join(re.findall(r'"((?:[^"\\]|\\.)*)"',args[fixed]))
            n=nconv(lit); given=len(args)-fixed-1; tot+=1
            if n>given: bad+=1; print('SHORT %s:%d %s format needs %d values, call passes %d : %r'%(p.split('/')[-1],line,fn,n,given,lit[:70]))
print('checked',tot,'calls;',bad,'short')
