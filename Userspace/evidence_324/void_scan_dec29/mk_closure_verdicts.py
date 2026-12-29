#!/usr/bin/env python3
"""mk_closure_verdicts.py (G Dec 29): callee-closure verdicts for the 14 CALLS + 3 BOTH-WRITE + 8 unscanned need '-' rows of wr_strict_typed_v_table.tsv.
Verdict from retdef.py exact analysis on BOTH images (stock: retdef_dec28/retdef_all.tsv; head: retdef_head.py output / retdef_addr.py): VOID-BOTH = r3 and f1 'never' (value untouched on every return path, callees resolved, tail calls included) in stock and head; NORETURN = no return path (exit/abort/terminate); HEAD-DEFINES = head r3/f1 not 'never'."""
import csv,subprocess,sys
sys.path.insert(0,'/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/void_scan_dec29')
H={}
for f in ('rd_head_GLEngine.tsv','rd_head_GLDriver.tsv','rd_head_glprog.tsv'):
    for l in open(f):
        q=l.rstrip('\n').split('\t')
        if not l.startswith('#'): H[(q[0],q[1])]=q
S={}
for l in open('/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/retdef_dec28/retdef_all.tsv'):
    q=l.rstrip('\n').split('\t')
    if not l.startswith('#'): S[(q[0],q[1])]=q
T=list(csv.DictReader(open('wr_strict_typed_v_table.tsv'),delimiter='\t'))
U={(r['corpus'],r['name']):r for r in csv.DictReader(open('wr_unscanned8.tsv'),delimiter='\t')}
for r in T:
    u=U.get((r['corpus'],r['name']))
    if u: r['head_addr']=u['head_addr']; r['head_size']=u['head_size']
NORET={'yy_fatal_error':'stock fprintf+_exit(2); head fprintf+tail b _exit: no return','___cxa_pure_virtual':'stock write+std::terminate(); head write+bl std::terminate (0x2898): no return','___eprintf':'stock fprintf,fflush,abort; head fprintf,fflush,tail b abort: no return'}
out=open('wr_closure_verdicts.tsv','w'); out.write('corpus\tname\tprev_verdict\tstock_r3\tstock_f1\thead_r3\thead_f1\tverdict\tnote\n')
for r in T:
    if r['need']!='-' or r['verdict']=='VOID-BOTH': continue
    k=(r['corpus'],r['name']); s=S.get(k); h=H.get(k); n=r['name']
    if n in NORET: out.write('\t'.join([k[0],n,r['verdict'],'none','-','-','-','NORETURN',NORET[n]])+'\n'); continue
    if r['verdict'] in('NO-IMAGE-SYMBOL','NO-HEAD-FUNCTION') or h is None:
        a=r['head_addr']; sz=r['head_size']
        if a and a not in('-','') and sz not in('','0','-'):
            o=subprocess.run(['python3','retdef_addr.py',k[0],a,sz,'head'],capture_output=True,text=True).stdout.strip().split()
            h=['','','','',o[o.index('r3')+1],'', o[o.index('f1')+1],'','']; note='head by pairing-proposed address %s size %s (retdef_addr.py)'%(a,sz)
        else: out.write('\t'.join([k[0],n,r['verdict'],s[4] if s else '?',s[6] if s else '?','-','-','NO-HEAD-FUNCTION','no head function paired'])+'\n'); continue
    else: note='retdef head flags '+h[8]
    ok=(s and s[4]=='never' and s[6]=='never' and h[4]=='never' and h[6]=='never')
    v='VOID-BOTH' if ok else 'HEAD-DEFINES' if (h[4]!='never' or h[6]!='never') else 'STOCK-DEFINES'
    out.write('\t'.join([k[0],n,r['verdict'],s[4] if s else '?',s[6] if s else '?',h[4],h[6],v,note])+'\n')
