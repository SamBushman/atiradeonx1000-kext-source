import csv,re,collections,sys
rows=list(csv.reader(open('PROOF_LEDGER.tsv'),delimiter='\t'))[1:]
ne=[r for r in rows if r[5] in('NOT-ESTABLISHED','NO-EVIDENCE')]
def cls(r):
    t=(r[6]+' | '+r[8]+' | '+r[9]+' | '+r[14]).lower()
    if 'typed v but the stock audit' in t: return 'retype needed (typed v but r3/f1 defined)'
    if 'old glengine head' in t or 'was on the old' in t: return 'run on old head (rerun on current head)'
    if 'sigdecl.py gate' in t: return 'float/double param not typed (sigdecl gate)'
    if 'unreached-not-run' in t: return 'never entered by any test (unreached)'
    if 'unowned text hole' in t or 'unowned_text' in t: return 'unowned-text hole (no function owner)'
    if 'diff in a head-image run' in t or '=diff' in t: return 'DIFF in head run, unclassified (G)'
    if 'return-not-compared-pending' in t: return 'return-not-compared pending (RUC candidate/typed)'
    if 'entry-level evidence' in t: return 'entry-level only (no per-function test)'
    m=re.search(r'blocks hit (\d+)/(\d+)',t)
    if m and 'uncovered: -' not in t and 'uncovered:' in t: return 'coverage short (blocks uncovered)'
    if 'agreement only' in t or 'uninf' in t: return 'agreement only / uninformative (needs spec + controls)'
    if 'control pair' in t: return 'controls/ret audit pending'
    if not r[6] and not r[8]: return 'no ledger row / no run'
    return 'other'
C=collections.Counter(); S={}
for r in ne:
    k=cls(r); C[(k)]+=1; S.setdefault(k,collections.Counter())[r[0]+'/'+r[5][:2]]+=1
for k,n in C.most_common(): print(n,k,dict(S[k]))
print('total',len(ne))
if len(sys.argv)>1:
    for r in ne:
        if cls(r)=='other': print(r[0],r[1],r[8][:100],'|',r[6][:80])
