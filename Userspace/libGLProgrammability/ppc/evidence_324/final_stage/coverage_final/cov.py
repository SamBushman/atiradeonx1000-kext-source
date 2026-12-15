import sys,struct
def cov(binf):
    d=open(binf,'rb').read(); return set(struct.unpack('>I',d[i:i+4])[0] for i in range(0,len(d)-3,4))
for tag,b,n in [('GLDriver','cov_gld.bin','nm_gld.txt'),('glprog','cov_gp.bin','nm_gp.txt'),('GA','cov_ga.bin','nm_ga.txt'),('VA','cov_va.bin','nm_va.txt')]:
    c=cov(b); syms={}
    for l in open(n):
        p=l.split()
        if len(p)==3 and p[1] in 'Tt': syms.setdefault(p[2],int(p[0],16))
    addrs=set(syms.values()); ent=len(c&addrs); extra=len(c-addrs)
    print(tag,'nm functions',len(addrs),'distinct entered addrs',len(c),'entered in nm',ent,'entered not in nm',extra)
