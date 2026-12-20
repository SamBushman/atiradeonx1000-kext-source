import runpy,sys,io,contextlib,collections
corp=sys.argv[1]
sys.argv=['x',corp]
with contextlib.redirect_stdout(io.StringIO()):
    g=runpy.run_path('/home/sam/g5logs/g181/h7/ledgerdiff/ledger_diff.py')
nmo=g['nmo'];nmn=g['nmn'];nxt=g['nxt'];cmp=g['cmp_extent'];Io=g['Io'];In=g['In'];t=g['t']
no={};
rows=[l.rstrip('\n').split('\t') for l in open(f'/home/sam/g5logs/g181/h7/ledgerdiff/ledgerdiff_{t}.tsv')][1:]
chrows=[r for r in rows if r[1]=='changed']
# pair nm symbols old/new by name
dn={x[1]:x[0] for x in nmn}
bad=[];tot=0;ident=0
seen=set()
for a,n,*_ in nmo:
    pass
for x in nmo:
    a,n=x[0],x[1]
    if n not in dn: bad.append((n,'symbol missing in h7'));continue
    an=dn[n];eo=nxt(nmo,a);en=nxt(nmn,an)
    c,why=cmp(a,eo,an,en);tot+=1
    if c in('identical','displacement-normalised-identical'): ident+=1
    else: bad.append((n,hex(a),eo-a,c,why[:80]))
print(corp,'nm text extents',tot,'identical/disp-norm',ident,'not',len(bad))
# attribute
chn=set(r[0] for r in chrows)
ownrows=collections.defaultdict(list)
for r in rows:
    if r[2]:
        try: ownrows[int(r[2],16)].append(r[0])
        except: pass
for b in bad:
    if len(b)<4: print(b);continue
    n,a,sz,c,w=b
    ra=[r for r in chrows if r[2] and int(a,16)<=int(r[2],16)<int(a,16)+sz]
    allr=[r for r in rows if r[2] and int(a,16)<=int(r[2],16)<int(a,16)+sz]
    print(n,a,sz,'rows-in-extent',len(allr),'changed',len(ra),'|',','.join(r[0] for r in allr if r[1]!='changed')[:90])
print('--- room check: function-start candidates in changed extents vs located rows')
bd=g['boundaries']
for b in bad:
    if len(b)<4 or b[0].startswith('__mh_'): continue
    n,a,sz,c,w=b
    ao=int(a,16);an_=dn[n]
    allr=[r for r in rows if r[2] and ao<=int(r[2],16)<ao+sz]
    co=len(bd(Io,ao,ao+sz));cn=len(bd(In,an_,nxt(nmn,an_)))
    flag='' if (co<=len(allr)-1 and cn<=len(allr)-1) else '  <-- room for unlocated function(s): cand h6 %d h7 %d vs rows %d'%(co,cn,len(allr))
    if flag: print(n,a,sz,flag)
print('ROOMCHECK DONE')
