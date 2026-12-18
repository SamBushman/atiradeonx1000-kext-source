import os,re,sys,glob,collections
D=sys.argv[1]
res=[]
for sub,cv in (('out4','cov4'),('out6','cov6'),('out7','cov7'),('out8','cov8')):
    for idf in sorted(glob.glob(f'{D}/{sub}/*.id')):
        base=os.path.basename(idf)[:-3]; row,addr=base.rsplit('.',1); a=addr.rstrip('s')
        def cnt(m):
            f=f'{D}/{sub}/{base}.{m}.out'
            if not os.path.exists(f): return None
            t=open(f,errors='replace').read().splitlines()
            return sum(1 for l in t if l.startswith('DT')),sum(1 for l in t if l.startswith(('AT','DT')))
        scr=cnt('screen'); sc=cnt('sc'); rot=cnt('rot'); real=cnt('real')
        cf=f'{D}/{cv}/{base}.confirm.covout'; sf=f'{D}/{cv}/{base}.covout'
        hit_s=os.path.exists(sf) and any(l.split()[-1]==a for l in open(sf) if l.strip())
        hit_c=os.path.exists(cf) and any(l.split()[-1]==a for l in open(cf) if l.strip())
        idt=open(idf).read().splitlines(); b=idt[0].split()[3][:8]
        if real is None: v='SCREEN-HIT' if hit_s and scr and scr[0]==0 else ('SCREEN-DIFF' if scr and scr[0]>0 else 'FAILED-SPEC(not hit)')
        elif sc is None or rot is None or sc[1]<100 or rot[1]<100: v='CONTROL-INCOMPLETE'
        elif sc[0]>0: v='CONTROL-FAIL'
        elif real[1]<100: v='LOW-TRIALS(%d)'%real[1]
        elif not hit_c: v='CONFIRM-NOT-HIT'
        elif real[0]>0: v='DIFFERENCE(review)'
        elif rot[0]==0: v='NO-ROT-DISCRIMINATION'
        else: v='CLOSURE-QUALIFIED'
        res.append((sub,row,addr,sc,rot,real,hit_c or hit_s,b,v))
c=collections.Counter(r[-1] for r in res); print(c)
w=open(sys.argv[2],'w'); w.write('pass\tfunction\ttarget\tsc(DT,N)\trot(DT,N)\treal(DT,N)\ttarget_hit\tbinary\tverdict\n')
for r in res: w.write('\t'.join(map(str,r))+'\n')
