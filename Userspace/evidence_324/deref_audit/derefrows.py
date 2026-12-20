import emurun as e, re, sys, collections
e.Cfg.floatargs=True; e.Cfg.listctx=True; e.Cfg.listuninf=True if hasattr(e.Cfg,'listuninf') else None
e.init_worker('img/stock_gleng','img/h7_gleng')
an,cs=e.read_ledger('plain27.tsv'); byname={c[1]:c for c in cs}
rows=[]
for l in open('deref_audit.txt'):
    m=re.match(r'GLEngine (\S+) (\S+) .*?deref-at-pos\[([\d, ]+)\]',l)
    if m: rows.append((m.group(1),m.group(2),[int(x) for x in m.group(3).split(',')]))
S,R=e.MS,e.MR; B=e.ARENA_BASE; out=[]
N=int(sys.argv[1]) if len(sys.argv)>1 else 200
for name,state,pos in rows:
    c=byname.get(name)
    if not c: out.append((name,'NOT-IN-LEDGER')); continue
    cid,_,sa,ra,size,pc,rc=c
    st=collections.Counter(); 
    for t in range(N):
        seed=(0x9e3779b1*(t+1)+cid*7919)&0xffffffff
        for mode in range(2 if rc=='d' else 1):
            a=e.run_one(S,e.SLIDE['S']+sa,c,t,seed,mode,0); b=e.run_one(R,e.SLIDE['R']+ra,c,t,seed,mode,0)
            if a['status']==99 or b['status']==99 or a['unc'] or b['unc']: st['uncertain']+=1; continue
            rcm='v' if (rc=='d' and mode==0) else ('d' if mode else rc)
            valid=all(B<=a['args'][p]<B+0x20000 for p in pos)
            ok=a['status']==0 and b['status']==0
            same=e.same(a,b,rcm)
            if valid and ok: st['valid_both_ok']+=1; st['valid_both_ok_DT']+= (not same)
            elif valid: st['valid_fault']+=1
            elif ok: st['invalid_ok_both']+=1; st['invalid_ok_DT']+= (not same)
            elif a['status'] and b['status']: st['invalid_both_fault']+=1
            else: st['invalid_fault_mismatch']+=1
    v=st['valid_both_ok']
    out.append((name,state,pc,pos,dict(st)))
    print(name,state,pc,pos,dict(st),flush=True)
