#!/usr/bin/env python3
"""proof_unreached_lists.py - (1) every block/function anywhere declared dead/unreachable/artifact/unreached-by-random -> unreached_not_run.tsv
(2) class-b triage rows -> class_b_fault_injection.tsv (which call must fail, and how).  Neither makes a row closed: the state stays what the ledger says;
UNREACHED-NOT-RUN is a note wording the generator appends (user directive Dec 18: nothing is 'dead' until it has been run)."""
import os, sys, re, collections, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import machoutil
from proof_guard_triage import stub_name
R = sys.argv[1]; STOCK = sys.argv[2]
PI = os.path.join(R, 'Userspace', 'proof_inputs')
img = machoutil.load(STOCK)
names = {}
for l in open(os.path.join(PI, 'extent_all.tsv')):
    q = l.rstrip('\n').split('\t')
    if not l.startswith('#') and q[0] == 'libGLProgrammability': names[int(q[1], 16)] = q[2]
ev = {}
for l in open(os.path.join(PI, 'continuation_trial_evidence.tsv')):
    q = l.rstrip('\n').split('\t')
    if not l.startswith('#'): ev[q[0]] = q[5]
out = open(os.path.join(PI, 'unreached_not_run.tsv'), 'w')
out.write('#source\tcorpus\tfunction\tblock\tclaimed\treason_given\tnext_step\n')
fb = open(os.path.join(PI, 'class_b_fault_injection.tsv'), 'w')
fb.write('#function\tblock\tcallee\tcallee_kind\tfault_required\tguard\n')
cnt = collections.Counter()
for l in open(os.path.join(PI, 'uncovered_guard_triage.tsv')):
    if l.startswith('#'): continue
    f, b, c, t, ch, _ = l.rstrip('\n').split('\t')[:6]
    if c == 'a': continue
    claimed = {'c': 'dead', 'd': 'unclear', 'b': 'error/callee-result path', 'a2': 'unreached by random args (valid-object precondition)'}[c]
    nxt = {'c': 'RUN with the unwinder/noreturn callee simulated', 'd': 'RUN: find the guard, build a spec', 'b': 'RUN with the listed call faulted (class_b_fault_injection.tsv)', 'a2': 'RUN a targeted trial with the stated objects; trial log: ' + ev.get(f, 'n/a')}[c]
    out.write('triage\tlibGLProgrammability\t%s\t%s\t%s\t%s\t%s\n' % (f, b, claimed, t, nxt)); cnt['triage-' + c] += 1
    if c == 'b':
        callee = '-'; kind = '-'; need = t
        m = re.search(r'sub_([0-9a-f]{8})', t) or re.search(r'call to (\S+?):', t)
        if m:
            callee = m.group(1)
            if re.fullmatch(r'[0-9a-f]{8}', callee): callee = stub_name(img, int(callee, 16), names)
            kind = 'import' if callee.startswith('import:') else 'internal'
        mm = re.match(r'(.*?) (==|!=|<=u|>u|<u|<=|>=|<|>) (.*)$', t)
        if 'ret(' in t and mm:
            need = 'make %s return a value with: %s' % (callee, t.replace('ret(sub_%s)' % (m.group(1) if m else ''), 'ret'))
        elif t.startswith('straight-line'): need = 'make %s fail/return abnormally (error/throw path) or let it return normally if the preceding code is the fault' % callee
        fb.write('%s\t%s\t%s\t%s\t%s\t%s\n' % (f, b, callee, kind, need, ch[:160]))
for l in open(os.path.join(R, 'Userspace', 'libGLProgrammability', 'ppc', 'coverage_unreached.tsv')):
    if l.startswith('#'): continue
    q = l.rstrip('\n').split('\t')
    if len(q) < 5: continue
    out.write('coverage_unreached.tsv\tlibGLProgrammability\t%s\t(whole function)\t%s\t%s\tRUN: enter the function under a unit test (mock its environment)\n' % (q[1], q[3], q[4][:200])); cnt['function-level'] += 1
for l in open(os.path.join(PI, 'notes_extra.tsv')):
    q = l.rstrip('\n').split('\t')
    if len(q) >= 3 and re.search(r'artifact|harness effect', q[2], re.I):
        out.write('notes_extra.tsv\t%s\t%s\t(row)\tharness-artifact/harness-effect claim\t%s\tre-run the differential with a harness that removes the effect\n' % (q[0], q[1], q[2][:200])); cnt['note-artifact'] += 1
print(dict(cnt))
