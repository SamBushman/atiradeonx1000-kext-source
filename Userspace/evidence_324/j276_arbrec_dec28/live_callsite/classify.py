import re,collections,sys
t=open('gdb.out',errors='replace').read().split('\nHIT ')
seen={}
for blk in t[1:]:
    lines=blk.split('\n'); h=lines[0].split(); fn,lr=h[0],h[1]
    ins=[l for l in lines[1:] if l.startswith('0x')]
    seen.setdefault((fn,lr),ins)
WR=('li','lis','lwz','lbz','lhz','lha','mr','addi','addis','lwzx','lbzx','rlwinm','clrlwi','extsb','extsh','slwi','srwi','or','and','add','subf','neg','xor','ori','andi.','cntlzw','mfcr','mflr','la','lfs')
def toks(s): return re.findall(r'\br\d+\b',s)
out=[]
for (fn,lr),ins in sorted(seen.items()):
    L=int(lr[3:],16); after=[]
    for l in ins:
        m=re.match(r'(0x[0-9a-f]+) <([^>]*)>:\s+(\S+)\s*(.*)',l)
        if m and int(m.group(1),16)>=L: after.append((int(m.group(1),16),m.group(3),m.group(4).strip()))
    verdict='window ends with r3 neither read nor written'; where=''
    for a,op,args in after:
        o=op.rstrip('+-'); regs=toks(args)
        if o in('bl','bctrl','blrl'):
            verdict='CALL before any r3 redefinition (r3 possibly an argument)'; where='%x %s %s'%(a,op,args); break
        if o in('blr','b','bctr') :
            verdict='branch/return before any r3 write or read'; where='%x %s %s'%(a,op,args); break
        if o.startswith('b'): continue
        if o.startswith(('st','cmp','mtctr','mtlr','mtcrf')):
            if 'r3' in regs: verdict='USE (read)'; where='%x %s %s'%(a,op,args); break
            continue
        if o in WR or o.startswith(('lf','rlwi','sl','sr')):
            d=regs[0] if regs else ''
            srcs=regs[1:]
            if 'r3' in srcs: verdict='USE (read)'; where='%x %s %s'%(a,op,args); break
            if d=='r3': verdict='REDEFINED before any read'; where='%x %s %s'%(a,op,args); break
            continue
        if 'r3' in regs: verdict='USE? (%s)'%o; where='%x %s %s'%(a,op,args); break
    out.append((fn,lr,verdict,where))
c=collections.Counter((f,v.split(' (')[0]) for f,l,v,w in out)
for f,l,v,w in out: print(f,l,v,'|',w)
print(c)
