import sys,re,random,os,collections
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import emu_cov_va as E, pickcov_va as pickcov
spec=open(sys.argv[1]).read(); N=int(sys.argv[2]); R=random.Random(3)
parts=re.split(r'(?m)^(?=func )',spec); hdr=parts[0]; alts=parts[1:]
for cand in sys.argv[3:]:
    nm,a=cand.split('='); a=int(a,16); c=collections.Counter()
    for i in range(N):
        alt=alts[i%len(alts)]; t=re.sub(r'(?m)^\s*out .*\n','',pickcov.samples(hdr+alt,R)); r,ret,_=E.run(t,a,'rot')
        c['normal' if ret and ret[0]=='True' else 'fault:'+r[:40]]+=1
    print(nm,dict(c))
