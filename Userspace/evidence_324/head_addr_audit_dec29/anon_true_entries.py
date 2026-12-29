#!/usr/bin/env python3
"""anon_true_entries.py (G Dec 29): true head entries for the run_anon_rows (+ 4 head_addr 0x0 GLDriver strict rows): run-ledger head address, entry-plausibility, size of head function by retdef-style CFG extent (to last reachable blr/tail branch), and a branch-masked word comparison stock vs head over the stock size (identical / differs at word k)."""
import sys,csv,struct
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
sys.argv=['x','/home/sam/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv','/home/sam/g5logs/proof_ledger/wt/Userspace/proof_inputs/head_pairing.tsv','/dev/null']
exec(open('head_addr_audit.py').read().split("out=open(sys.argv[3]")[0])
ST=e.Img('/home/sam/g5logs/proof_ledger/stock_dir/gld_ATIRadeonX1000GLDriver',0)
def mask(w):
    op=w>>26
    if op==18: return w&0xfc000003
    if op==16: return w&0xffff0003
    return w
def words(I,a,n): return struct.unpack('>%dI'%(n//4),bytes(I.mem[a:a+n]))
L={r['function']:r for r in csv.DictReader(open(sys.argv[1]),delimiter='\t') if r['#corpus']=='GLDriver'}
out=open('anon_true_entries.tsv','w'); out.write('name\tstock_addr\tstock_size\tledger_head_addr\ttrue_head_entry\tentry_ok\tmasked_words_compare_over_stock_size\tsource\n')
rows=[l.rstrip('\n').split('\t') for l in open('run_anon_rows.tsv')][1:]
for r in rows:
    run,c,n,ha=r[0],r[1],r[2],int(r[3],16); l=L[n]; sa=int(l['stock_addr'],16); sz=int(l['size'])
    sw=[mask(w) for w in words(ST,sa,sz)]; hw=[mask(w) for w in words(IM['GLDriver'],ha,sz)]
    k=next((i for i,(a,b) in enumerate(zip(sw,hw)) if a!=b),None)
    ok,why=entry_ok('GLDriver',ha)
    out.write('\t'.join([n,'0x%x'%sa,str(sz),l['head_addr'],'0x%x'%ha,str(ok),'IDENTICAL(masked) all %d words'%len(sw) if k is None else 'differs at word %d (stock %08x head %08x)'%(k,sw[k],hw[k]),run])+'\n')
