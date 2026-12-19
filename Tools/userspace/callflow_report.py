#!/usr/bin/env python3
"""callflow_report.py DIR OUT - per-binary rates and the exposure cross from callflow --all outputs (fork F, Dec 19).
Reads DIR/callflow_<corpus>.tsv (corpus,row,verdict,site,reg,stock_form,head_form,state); writes OUT/RATES.tsv (per binary x state group), OUT/FLAGGED.tsv (one line per flagged row: DIFFERENT / DIFFERENT-EXTRA / UNRESOLVED-with-phi-update, state, first detail) and OUT/DEMOTION_CANDIDATES.tsv (closed+credited rows with DIFFERENT*)."""
import sys, os, collections, glob
D, O = sys.argv[1:3]; os.makedirs(O, exist_ok=True)
CLOSED = {'PROVEN-STATIC', 'PROVEN-SEMANTIC', 'VERIFIED-DIFFERENTIAL', 'DOCUMENTED-DEVIATION', 'INTEGRATION-COVERED'}
CREDITED = {'TRACE-EQUIVALENT', 'DEVIATION-TESTED'}
def grp(s): return 'closed' if s in CLOSED else 'credited' if s in CREDITED else 'other'
rows = {}
for f in sorted(glob.glob(D + '/callflow_*.tsv')):
    tag = os.path.basename(f)[9:-4]
    for l in open(f):
        p = l.rstrip('\n').split('\t')
        if p[0] == 'corpus' or len(p) < 8: continue
        k = (tag, p[0], p[1], p[7])
        r = rows.setdefault(k, [p[2], []]); r[1].append(p[3:7])
rate = collections.defaultdict(collections.Counter)
for (tag, corp, name, st), (v, d) in rows.items():
    for g in (grp(st), 'closed+credited' if grp(st) != 'other' else None, 'ALL'):
        if g: rate[(tag, g)][v] += 1
with open(O + '/RATES.tsv', 'w') as o:
    o.write('binary\tgroup\trows\tUNPAIRED\tUNPAIRED%\tUNRESOLVED\tUNRESOLVED%\tSAME-FLOW\tSAME-LOOP\tSAME-LOOP-INIT\tDIFFERENT\tDIFFERENT-EXTRA\n')
    for (tag, g), c in sorted(rate.items()):
        n = sum(c.values()); o.write('%s\t%s\t%d\t%d\t%.1f\t%d\t%.1f\t%d\t%d\t%d\t%d\t%d\n' % (tag, g, n, c['UNPAIRED'], 100 * c['UNPAIRED'] / n, c['UNRESOLVED'], 100 * c['UNRESOLVED'] / n, c['SAME-FLOW'], c['SAME-LOOP'], c['SAME-LOOP-INIT'], c['DIFFERENT'], c['DIFFERENT-EXTRA']))
fl = open(O + '/FLAGGED.tsv', 'w'); dm = open(O + '/DEMOTION_CANDIDATES.tsv', 'w')
hdr = 'binary\tcorpus\trow\tverdict\tstate\tgroup\tfirst_site\tfirst_reg\tstock_form\thead_form\n'; fl.write(hdr); dm.write(hdr)
for (tag, corp, name, st), (v, d) in sorted(rows.items()):
    if v not in ('DIFFERENT', 'DIFFERENT-EXTRA'): continue
    d1 = next((x for x in d if x[1].split(':')[0] not in ('UNRESOLVED', 'LOOP-UPDATE-UNVERIFIED')), d[0] if d else ['', '', '', ''])
    line = '\t'.join([tag, corp, name, v, st, grp(st)] + d1[:4]) + '\n'
    fl.write(line)
    if grp(st) != 'other': dm.write(line)
