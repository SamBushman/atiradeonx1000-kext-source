import re,os,collections
R=re.compile(r'^(?:AT|DT)\s+(\S+)\s+trial (\d+) mode (\d+): stock st=(\S+) r3=(\S+) dg=(\S+) \| rebuilt st=(\S+) r3=(\S+) dg=(\S+) \| args (.*)$')
def ld(p):
    d={}
    for l in open(p,errors='replace'):
        m=R.match(l)
        if m: d[(m.group(1),int(m.group(2)),int(m.group(3)))]=(m.group(5),m.group(6),m.group(10))
    return d
pairs=[('x412b/h7_f412_fix9','x414/h7_f414_fix9rep'),('x413/h7_f413_cf00','x416/h7_f416_cf00rep'),('x417/h7_f417_cfc01','x418/h7_f418_cfc01rep'),('x417/h7_f417_cfc02','x420/h7_f420_cfc02rep'),('x419/h7_f419_cf4d','x420/h7_f423_cf4drep'),('x424/h7_f424_abgr','x424/h7_f424_abgrrep'),('x425/h7_f425_cf3ei','x425/h7_f425_cf3eirep'),('x428/h7_f428_mp07','x428/h7_f428_mp07rep'),('x428/h7_f428_mp08','x428/h7_f428_mp08rep'),('x429/h7_f429_mp09','x429/h7_f429_mp09rep'),('x431/h7_f431_g00','x431/h7_f431_g00rep'),('x431/h7_f431_g05','x431/h7_f431_g05rep')]
def heap(v):
    try: n=int(v,16)
    except: return False
    return 0x01000000<=n<=0x04ffffff
for a,b in pairs:
    for leg in ('head.out',):
        pa,pb=a+'/'+leg,b+'/'+leg
        if not (os.path.exists(pa) and os.path.exists(pb)): print(a,'MISSING'); continue
        A,B=ld(pa),ld(pb)
        dl=len(os.path.basename(b))-len(os.path.basename(a))
        rows=collections.defaultdict(lambda:[0,0,0,0])  # trials, heap-r3 trials, r3 differ, dg differ
        for k in A:
            if k not in B: continue
            r=rows[k[0]]; r[0]+=1
            if heap(A[k][0]) or heap(B[k][0]): r[1]+=1
            if A[k][0]!=B[k][0]: r[2]+=1
            if A[k][1]!=B[k][1]: r[3]+=1
        hp=[(n,v) for n,v in rows.items() if v[1]>0]
        df=[(n,v) for n,v in rows.items() if v[2] or v[3]]
        print('%s vs %s tagdelta %+d rows %d heap-like-r3 rows %d differing rows %d'%(a,os.path.basename(b),dl,len(rows),len(hp),len(df)))
        for n,v in hp: print('   heap-r3', n, 'trials',v[0],'heap',v[1],'r3diff',v[2],'dgdiff',v[3])
        for n,v in df:
            if (n,v) not in hp: print('   diff', n, v)
