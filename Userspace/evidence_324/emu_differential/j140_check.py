import emurun as e, sys, struct
e.Cfg.floatargs=True; e.Cfg.nancanon=True; e.Cfg.listctx=True
e._init_worker(sys.argv[1], sys.argv[2], None)
an,cs=e.read_ledger('j140/ledger.tsv')
for c in cs:
    cid,name,saddr,roff,size,pc,rc=c
    for t in range(int(sys.argv[3])):
        seed=(0x9e3779b1*(t+1)+cid*7919)&0xffffffff
        out=[]
        for lab,m,fn in (('S',e.MS,e.SLIDE['S']+saddr),('R',e.MR,e.SLIDE['R']+roff)):
            r=e.run_one(m,fn,c,t,seed,0,0)
            w=struct.unpack('>I',bytes(m.uc.mem_read(e.ARENA_BASE+0x8574,4)))[0]
            out.append('%s st=%d w=%x args=%s'%(lab,r['status'],w,[hex(x) for x in r['args'][:3]]))
        print(name,t,' | '.join(out))
