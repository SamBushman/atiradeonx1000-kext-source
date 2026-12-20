import fpexact, collections
bad=collections.Counter(); n=collections.Counter(); ex=[]
def chk(op,inb,res,src,RM=0):
    f=fpexact.fres_est if op=='fres' else fpexact.frsqrte_est
    m=f(inb, RM) if op=='fres' else f(inb); n[(op,src)]+=1
    ok = m==res or (fpexact.isnan(m) and fpexact.isnan(res))
    if not ok:
        bad[(op,src)]+=1
        if len(ex)<6: ex.append((op,hex(inb),hex(res),hex(m)))
for l in open('fpsweep/fpsweep.out'):
    p=l.split(); chk(p[0],int(p[2],16),int(p[4],16),'sweep(rm%s)'%p[1],int(p[1]))
for l in open('native_fp.txt'):
    p=l.split()
    if p[0] in ('fres','frsqrte'): chk(p[0],int(p[3],16),int(p[6],16),'native_fp(held-out rm%s)'%p[1],int(p[1]))
for k in sorted(n): print(k,n[k],'bad',bad[k])
print(ex)
