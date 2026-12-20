import emurun as e, struct, sys
e.Cfg.floatargs=True; e.Cfg.listctx=False
e.init_worker('img/stock_gleng','img/h7_gleng')
an,cs=e.read_ledger(sys.argv[1]); nm=sys.argv[2]; trials=[int(x) for x in sys.argv[3].split(',')]
c=[x for x in cs if x[1]==nm][0]; S,R=e.MS,e.MR
for t in trials:
    seed=(0x9e3779b1*(t+1)+c[0]*7919)&0xffffffff
    a=e.run_one(S,e.SLIDE['S']+c[2],c,0,seed,0,0); b=e.run_one(R,e.SLIDE['R']+c[3],c,0,seed,0,0)
    na=lambda M: [0x1A6E0001 if M.in_image(v) else v for v in struct.unpack('>%dI'%(0x20000//4),bytes(M.uc.mem_read(e.ARENA_BASE,0x20000)))]
    A,B=na(S),na(R); d=[(i*4,A[i],B[i]) for i in range(len(A)) if A[i]!=B[i]]
    print(nm,'trial',t,'stock',a['status'],hex(a['r3']),hex(a['dg']),'head',b['status'],hex(b['r3']),hex(b['dg']),'args',[hex(x) for x in a['args'][:5]],'diffwords',len(d),[(hex(o),hex(x),hex(y)) for o,x,y in d[:8]])
