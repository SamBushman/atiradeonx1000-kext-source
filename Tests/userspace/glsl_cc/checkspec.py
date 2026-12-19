import sys,re
# checkspec.py SETNAME : compares spec_SET.txt renders with F's glsl120/manifest.tsv expected_rgba8 (+-tol) ; PX dir pxs_SET
S=sys.argv[1]; R='/tmp/aud/glsl/f120/Tests/userspace/glsl_corpus/'
man={}
for l in open(R+'glsl120/manifest.tsv'):
    if l.startswith('#'): continue
    c=l.rstrip('\n').split('\t'); man[c[0]]=c
res={};cur=None
for l in open('spec_%s.txt'%S):
    l=l.rstrip('\n')
    if l.startswith('## '): cur=l[3:].split(' uni=')[0]; res[cur]=[]
    elif cur: res[cur].append(l)
ok=bad=0
for f,c in man.items():
    r=res.get(f,[]); exp=[int(x) for x in c[3].split(',')]; tol=int(c[4]); b=f.split('/')[-1]
    line=[x for x in r if x.startswith('render')]
    if not line: print('NORENDER',f,r[:2]); bad+=1; continue
    px=open('pxs_%s/%s.rgba'%(S,b),'rb').read(); got=list(px[(16*32+16)*4:(16*32+16)*4+4])
    uni=all(px[i:i+4]==px[0:4] for i in range(0,len(px),4))
    err=max(abs(a-e) for a,e in zip(got,exp))
    st='OK' if err<=tol and uni else 'FAIL'
    if st=='OK': ok+=1
    else: bad+=1
    print(st,f,'got',got,'exp',exp,'maxerr',err,'uniform' if uni else 'NOT-UNIFORM')
print('spec tests: ok',ok,'fail',bad)
for f in sorted(res):
    if 'compile_only' in f or '_v120' in f: print(f.split('/')[-1], [x[:40] for x in res[f]][:1])
