import emurun as e, struct, sys
e.Cfg.floatargs=True; e.Cfg.listctx=True
e.init_worker('img/stock_gleng','img/h7_gleng')
an,cs=e.read_ledger('plain27.tsv'); c=[x for x in cs if x[1]==sys.argv[1]][0]; S,R=e.MS,e.MR; B=e.ARENA_BASE
cid,_,sa,ra,size,pc,rc=c
for t in range(100):
    seed=(0x9e3779b1*(t+1)+cid*7919)&0xffffffff
    a=e.run_one(S,e.SLIDE['S']+sa,c,t,seed,0,0); b=e.run_one(R,e.SLIDE['R']+ra,c,t,seed,0,0)
    if a['unc'] or b['unc'] or a['status']==99: continue
    v=B<=a['args'][1]<B+0x20000
    if v and a['status']==0 and b['status']==0 and not e.same(a,b,rc):
        NA=lambda M:[0x1A6E0001 if M.in_image(x) else x for x in struct.unpack('>%dI'%(0x20000//4),bytes(M.uc.mem_read(B,0x20000)))]
        A,Bb=NA(S),NA(R); d=[(i*4,A[i],Bb[i]) for i in range(len(A)) if A[i]!=Bb[i]]
        print(t,'args1=%x'%a['args'][1],'r3',hex(a['r3']),hex(b['r3']),'dg',hex(a['dg']),hex(b['dg']),'ndiff',len(d),[('%x'%o,'%x'%x,'%x'%y) for o,x,y in d[:4]]); 
