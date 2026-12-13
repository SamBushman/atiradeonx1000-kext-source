#!/usr/bin/env python3
"""fix_identity_ret.py PARTS_DIR STOCK_BINARY [--dry] - make the corpus's 4-byte `blr`-only functions return their first argument, as the stock does (issue #181 criterion 4).

A stock function whose whole body is the single instruction `blr` (4 bytes) returns r3 unchanged, i.e. its first argument (`this` for the virtual getAs*() getters,
the allocator constructors, ...). Ghidra decompiles it as `int f() { return; }` (or with an unused parameter), which on a plain -O0 build returns r3 only by register
luck: nothing between the entry and the `blr` writes r3. An instrumented build (-finstrument-functions, the COVERAGE=1 image of link_corpus.py) puts the call to
__cyg_profile_func_enter first, and that call's first argument is the function's own address in r3 - so TIntermConstantUnion::getAsConstantUnion() returned its own code
address instead of `this`, and TParseContext::executeInitializer read garbage (the "executeInitializer crash on 3 of 141 shaders", #181 / #65). Same defect class as
fix_passthrough_ret.py (#25), for the functions it cannot see because they contain no call.

Rewrites, only for functions whose header comment says `(4 bytes)`, declared `int`, with the body exactly `return;`:
  - with a first parameter p:   `return (int)p;`
  - with no parameter:          gains a K&R parameter `arg0` (int) and `return arg0;`   (the prototype in decls.h is the unprototyped `int f();`, compatible)
Leaves the register save/restore millicode (_savefNN / _restfNN ...) alone. Prints one line per rewritten function. Edits the part_*.c files in place (use --dry to only list)."""
import sys, re, glob, os

parts_dir = sys.argv[1]
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import stock_words
SW = stock_words.StockWords(sys.argv[2])     # the STOCK words decide: a 4-byte function is an identity function only if the stock word at its address is `blr` (0x4e800020)
dry = '--dry' in sys.argv
pat = re.compile(r'(/\* (\S+) @ (0x[0-9a-f]+) \(4 bytes\) \*/\n)((?:int|void) [\w]+)\(([^)]*)\)\n((?:  [^\n]*;\n)*)\{\n  return;\n\}')
n = 0; voided = []
for p in sorted(glob.glob(os.path.join(parts_dir, 'part_*.c'))):
    txt = open(p, errors='replace').read()
    def rep(m):
        global n
        hdr, name, addr, decl, params, plines, = m.group(1), m.group(2), m.group(3), m.group(4), m.group(5).strip(), m.group(6)
        if not SW.is_blr(int(addr, 16)): return m.group(0)      # not a stock `blr` (millicode ladder entries, fragments): left alone
        if re.match(r'^_?(save|rest)[fgvr]\d+$', name): return m.group(0)   # register save/restore millicode ladder: not a C function, left alone
        first = params.split(',')[0].strip() if params else ''
        if decl.startswith('void '):      # stock blr: r3 is returned unchanged whatever Ghidra decided; the declaration becomes `int` (decls.h is updated below)
            voided.append(name); decl = 'int ' + decl[5:]
        n += 1
        print('%s\t%s\t%s\t%s' % (os.path.basename(p), name, addr, first or '(no parameter -> arg0)'))
        if first:
            return '%s%s(%s)\n%s{\n  return (int)%s;\n}' % (hdr, decl, params, plines, first)
        return '%s%s(arg0)\n  int arg0;\n{\n  return arg0;\n}' % (hdr, decl)
    new = pat.sub(rep, txt)
    if new != txt and not dry:
        open(p, 'w').write(new)
if voided and not dry:
    for dh in {os.path.join(parts_dir, 'decls.h'), os.path.join(parts_dir, '..', 'decls.h')}:
        if os.path.exists(dh):
            s = open(dh, errors='replace').read(); s0 = s
            for nm in voided: s = re.sub(r'\bextern void %s\(' % re.escape(nm), 'extern int %s(' % nm, s)
            if s != s0: open(dh, 'w').write(s)
# a prototype that changed void->int must not leave a `((void (*)())name)(...)` call-site cast behind: gcc (-O2) then sees a conflicting-type call
# and emits a trap instead of the call (found by the GLEngine image diff: _glSamplePass_ListExec/_CompExec, _gleReclaimContextResources, _gliGetVersion).
if voided and not dry:
    cpat = re.compile(r'\(\s*\(\s*void(\s*\(\s*\*\s*\)\s*\([^)]*\)\s*\)\s*)(\w+)\s*\)'); nrw = 0
    for p in sorted(glob.glob(os.path.join(parts_dir, 'part_*.c'))):
        t = open(p, errors='replace').read()
        def rw(m):
            global nrw
            if m.group(2) in voided: nrw += 1; return '((int' + m.group(1) + m.group(2) + ')'
            return m.group(0)
        t2 = cpat.sub(rw, t)
        if t2 != t: open(p, 'w').write(t2)
    print('void-typed call casts of converted functions rewritten to int: %d' % nrw, file=sys.stderr)
print('%d function(s) %s' % (n, 'would be rewritten' if dry else 'rewritten'), file=sys.stderr)
