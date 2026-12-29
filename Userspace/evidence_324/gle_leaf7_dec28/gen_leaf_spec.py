#!/usr/bin/env python3
"""gen_leaf_spec.py ID...  -> auto_gle_leaf7.spec (base_types + per-row alternatives from cover_<ID>.json + one broad alternative)"""
import sys,json,random,re
random.seed(11)
led={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open('../gle_retype38_dec28/ledger_retype38.tsv') if not l.startswith('#')}
body=open('ctxA_body.txt').read()+'\n  ptr 0x5420 SE_V2\n  ptr 0x5430 SE_O'
out=[open('base_types.spec').read()+'\ntype NVOBJ 0x100\n  randfill 0 0x100 0x40000000\n  u16 0xb4 0 9\ntype SE_Z 0x80\n  randfill 0 0x80 0x40000000\ntype SE_V2 0x500\n  randfill 0 0x500 0x40000000\n  ptr 0x4cc SE_Z\ntype SE_OB 0x520\n  randfill 0 0x520 0x40000000\n  ptr 0x508 SE_Z\ntype SE_O 0x40\n  randfill 0 0x40 0x40000000\n  ptr 0x20 SE_OB\n']
CTXROWS={'46038','46009','46015','46001'}
for ID in sys.argv[1:]:
    name=led[ID][1]; cov=json.load(open('cover_%s.json'%ID)); nargs=len(led[ID][5]); isctx=ID in CTXROWS
    alts=[]
    for k,(args,cv) in enumerate(cov): alts.append((args,cv))
    # broad alternative: random constants per arg (from the union of cover args)
    pool=sorted({a for args,cv in cov for a in args})[:60]
    L=[]
    for k,(args,cv) in enumerate(alts):
        t='LC%s_%d'%(ID,k)
        if isctx:
            L.append('type %s 0x18700\n%s'%(t,body))
            for f,v in cv.items():
                if int(f)==0x4a10: continue
                if int(f)==0x468c: L.append('  ptr 0x468c NVOBJ'); continue
                L.append('  pick %#x %#x'%(int(f),v))
        L.append('func %s'%name)
        for i in range(nargs):
            if i==0 and isctx: L.append('  arg 0 ptr %s'%t)
            else: L.append('  arg %d pick %#x'%(i,args[i]))
    if isctx:
        L.append('type LC%s_B 0x18700\n%s\n  pick 0x53d4 0 1 2 3 4 5 6 7\n  ptr 0x468c NVOBJ\n  pick 0x7574 0 0 0x501 0x502'%(ID,body))
    L.append('func %s'%name)
    for i in range(nargs):
        if i==0 and isctx: L.append('  arg 0 ptr LC%s_B'%ID)
        else: L.append('  arg %d pick %s'%(i,' '.join('%#x'%x for x in random.sample(pool,min(len(pool),12)))))
    out.append('\n'.join(L))
open('auto_gle_leaf7.spec','w').write('\n'.join(out)+'\n')
