import os,sys
# unlist.py CORPUS evalfile... : remove PASS rows from return_unverified_list.tsv and log them
W=os.path.expanduser('~/g5logs/proof_ledger/wt/Userspace/proof_inputs')
C=sys.argv[1]; P=set()
for f in sys.argv[2:]:
    for l in open(f):
        p=l.rstrip('\n').split('\t')
        if not l.startswith('#') and len(p)>9 and p[9].strip()=='PASS': P.add(p[0])
L=open(W+'/return_unverified_list.tsv').read().split('\n')
rm=[l for l in L if l.split('\t')[0]==C and len(l.split('\t'))>1 and l.split('\t')[1] in P]
open(W+'/return_unverified_list.tsv','w').write('\n'.join(l for l in L if l not in rm))
open(W+'/evidence/return_unverified_sample_dec27/removed_after_typed_i_pass.tsv','a').write(''.join(l+'\n' for l in rm))
print(C,'removed',len(rm))
