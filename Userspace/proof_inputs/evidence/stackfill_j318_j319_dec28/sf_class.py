import sys,subprocess,collections
rows=[]
for d in sys.argv[1:]:
    o=subprocess.run(['python3','covaudit/sf_table.py',d],capture_output=True,text=True).stdout.split('\n')
    for l in o[1:]:
        q=l.split('\t')
        if len(q)<16 or q[0]=='' : continue
        v=[q[0]]+[int(x) for x in q[1:]]
        rows.append((d.split('/')[-2]+'/'+d.split('/')[-1],v))
C=collections.Counter(); out=[]
for d,v in rows:
    n,tr,hp1,hp2,hc1,hc2,sp1,sp2,sc1,sc2,d12,d1c,d2c,ssp,n1,n2=v
    realdt=max(hp1,hp2,hc1,hc2); sdt=max(sp1,sp2,sc1,sc2)
    if sdt>0: c='SAMECOPY-DT>0 (control invalid)'
    elif realdt>0: c='REAL-DT>0 (to G)'
    elif min(n1,n2)<20: c='STOCK-NORMAL<20 (pending)'
    elif d12==0 and d1c==0 and d2c==0: c='STRICT-ELIGIBLE (stock insensitive, normal>=20 both fills, DT 0)'
    else: c='STOCK-SENSITIVE (status differs by fill/leg; DT candidate stock-uninit-read; needs D-entry)'
    C[c]+=1; out.append((d,n,c,v))
for d,n,c,v in out: print('\t'.join([d,n,c,'real_dt=%d'%max(v[2:6]),'normal=%d/%d'%(v[14],v[15]),'Hp1!=Hp2=%d Hp1!=Hc1=%d Hp2!=Hc2=%d'%(v[10],v[11],v[12])]))
print('SUMMARY',dict(C),'rows',len(out))
