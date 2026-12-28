import re,sys,glob,os
R=re.compile(r'^(AT|DT) (\S+)\s+trial (\d+) mode (\d+): stock st=(\d+) r3=([0-9a-f]+)(?: dg=(\S+))? \| rebuilt st=(\d+) r3=([0-9a-f]+)(?: dg=(\S+))?')
def load(p):
    d={}
    try:
        for l in open(p,errors='replace'):
            m=R.match(l)
            if m: d[(m.group(2),int(m.group(3)))]=(m.group(1),(int(m.group(5)),m.group(6),m.group(7)),(int(m.group(8)),m.group(9),m.group(10)))
    except IOError: pass
    return d
D=sys.argv[1]
L={k:load('%s/%s.out'%(D,k)) for k in ('Hc1','Hp1','Hc2','Hp2','Sc1','Sp1','Sc2','Sp2')}
rows=sorted({k[0] for k in L['Hp1']})
print('row\ttrials\tHp1_realDT\tHp2_realDT\tHc1_realDT\tHc2_realDT\tSp1_DT\tSp2_DT\tSc1_DT\tSc2_DT\tstock_Hp1!=Hp2\tstock_Hp1!=Hc1\tstock_Hp2!=Hc2\tstock_Sp1!=Hp1\tstock_normal_Hp1\tstock_normal_Hp2')
for r in rows:
    T=sorted(t for (n,t) in L['Hp1'] if n==r)
    f=lambda k:{t:L[k].get((r,t)) for t in T}
    X={k:f(k) for k in L}
    dt=lambda k:sum(1 for t in T if X[k][t] and X[k][t][0]=='DT')
    sd=lambda a,b:sum(1 for t in T if X[a][t] and X[b][t] and X[a][t][1]!=X[b][t][1])
    sn=lambda k:sum(1 for t in T if X[k][t] and X[k][t][1][0]==0)
    print('\t'.join(map(str,[r,len(T),dt('Hp1'),dt('Hp2'),dt('Hc1'),dt('Hc2'),dt('Sp1'),dt('Sp2'),dt('Sc1'),dt('Sc2'),sd('Hp1','Hp2'),sd('Hp1','Hc1'),sd('Hp2','Hc2'),sd('Sp1','Hp1'),sn('Hp1'),sn('Hp2')])))
