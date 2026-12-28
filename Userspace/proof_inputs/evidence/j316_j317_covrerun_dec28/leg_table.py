import re,sys,collections
R=re.compile(r'^(AT|DT) (\S+)\s+trial (\d+) mode (\d+): stock st=(\d+) r3=([0-9a-f]+)(?: dg=(\S+))? \| rebuilt st=(\d+) r3=([0-9a-f]+)(?: dg=(\S+))?')
def load(p):
    d={}
    for l in open(p,errors='replace'):
        m=R.match(l)
        if m: d[(m.group(2),int(m.group(3)))]=(m.group(1),int(m.group(5)),m.group(6),m.group(7),int(m.group(8)),m.group(9),m.group(10))
    return d
D=sys.argv[1]
L={k:load('%s/%s.out'%(D,k)) for k in 'ABCD'}
rows=sorted({k[0] for k in L['A']})
print('row\ttrials\tA_real_DT\tB_real_DT\tC_same_DT\tD_same_DT\tstock_st_A!=B\tstock_r3_A!=B\tstock_A!=C\tstock_A!=D\tstock_B!=D\tstock_normal_A\tstock_normal_B')
for r in rows:
    T=sorted(t for (n,t) in L['A'] if n==r)
    f=lambda k:{t:L[k].get((r,t)) for t in T}
    A,B,C,Dd=f('A'),f('B'),f('C'),f('D')
    dt=lambda X:sum(1 for t in T if X[t] and X[t][0]=='DT')
    cmp=lambda X,Y,i:sum(1 for t in T if X[t] and Y[t] and X[t][i]!=Y[t][i])
    cmps=lambda X,Y:sum(1 for t in T if X[t] and Y[t] and X[t][1:3]!=Y[t][1:3])
    sn=lambda X:sum(1 for t in T if X[t] and X[t][1]==0)
    print('\t'.join(map(str,[r,len(T),dt(A),dt(B),dt(C),dt(Dd),cmp(A,B,1),cmp(A,B,2),cmps(A,C),cmps(A,Dd),cmps(B,Dd),sn(A),sn(B)])))
