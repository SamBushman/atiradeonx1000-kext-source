import subprocess,itertools
D='/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/gle_retype38_dec28/'
L=open(D+'ledger_retype38.tsv').read().splitlines(); hdr=L[0]; led={l.split('\t')[1]:l for l in L[1:]}
A=['_gleSetEnable_TEXTURE_RECTANGLE_EXT','_gleFogExp2']; B=['_gleFogExp2','_gleSetEnable_TEXTURE_RECTANGLE_EXT','_CheckInternalFormat','_gleImagingTexFormatToInternal','_CheckTypeFormat','_gleCheckCopyTexImageArgs','_CheckNVShaderOperation']
for a in A:
    for b in B:
        if a==b: continue
        tag='%s_%s'%(a[:12],b[:12]); lf=D+'p_%s.tsv'%tag; open(lf,'w').write(hdr+'\n'+led[a]+'\n'+led[b]+'\n')
        subprocess.run(['python3','specdev.py','--spec',D+'empty.spec','--ledger',lf,'--corpus','gleng','--trials','100','--jobs','2','--out','sd_out/p38_'+tag],capture_output=True)
        t=[l.rstrip('\n').split('\t') for l in open('sd_out/p38_'+tag+'/table.tsv')][1:]
        r=[x for x in t if x[0]==a][0]; print(a,b,r[1],r[7],flush=True)
