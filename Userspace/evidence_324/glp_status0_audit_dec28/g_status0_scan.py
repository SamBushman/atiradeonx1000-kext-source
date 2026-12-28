#!/usr/bin/env python3
# fork G independent re-computation of status-0 gates from raw fnfuzz outs (Dec 28). Own parser (line regexp differs from H's glp_audit.py).
import os, re, sys, collections, time
rx = re.compile(r'^(AT|DT) (\S+)\s+trial (\d+) mode (\d+): stock st=(\d+) r3=(\S+) dg=(\S+) \| rebuilt st=(\d+) r3=(\S+) dg=(\S+)')
base = os.path.expanduser('~/rung3/fnf_F')
out = open(os.path.expanduser('~/rung3/g181_g1/audit_all.tsv'), 'w')
out.write('dir\trow\ttrials_real\treal_DT\treal_stock0\tsc_trials\tsc_DT\trot_trials\trot_DT\trot_both0\trot_stock0\tmtime_real\n')
for d in sorted(os.listdir(base)):
    for sub in ('out', '.'):
        p = os.path.join(base, d, sub) if sub != '.' else os.path.join(base, d)
        if not os.path.isdir(p): continue
        names = collections.defaultdict(dict)
        for f in os.listdir(p):
            m = re.match(r'(.+)\.(real|sc|rot)\.out$', f)
            if m: names[m.group(1)][m.group(2)] = os.path.join(p, f)
        for n, fs in names.items():
            if 'real' not in fs: continue
            def load(f):
                L = []
                for l in open(f, errors='replace'):
                    m = rx.match(l)
                    if m: L.append(m.groups())
                return L
            rl = load(fs['real']); sc = load(fs['sc']) if 'sc' in fs else []; ro = load(fs['rot']) if 'rot' in fs else []
            rd = sum(x[0] == 'DT' for x in rl); s0 = sum(x[4] == '0' for x in rl)
            sd = sum(x[0] == 'DT' for x in sc)
            rr = [x for x in ro if x[0] == 'DT']
            ob = sum(x[4] == '0' and x[7] == '0' for x in rr); rs0 = sum(x[4] == '0' for x in ro)
            out.write('\t'.join(map(str, [d + ('/out' if sub == 'out' else ''), n, len(rl), rd, s0, len(sc), sd, len(ro), len(rr), ob, rs0, time.strftime('%m%d_%H%M', time.localtime(os.path.getmtime(fs['real'])))])) + '\n')
out.close()
