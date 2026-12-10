#!/usr/bin/env python3
"""frame_ptrarg_audit.py ROOT - find calls that hand the ADDRESS OF A SCALAR LOCAL to a corpus function that reads or writes more bytes through it than the local has (defect class #282 across a call
boundary, issue #322).

frame_adjacency_audit.py sees a memcpy/memset of a constant size over a too-small local and the `(int)ARR + idx + -4` idiom.  It cannot see
    _PPStreamInsertOperationBeforeChunk(stream, &op2Header, 0, 0, chunk);          op2Header is a 4-byte local; the callee does memcpy(copy, opRecord, 0x38)
because the size lives in the callee.  The decompiler split one 0x38-byte stack object into 14 four-byte locals; whether the compiler keeps them adjacent and in order is not defined, so the callee reads
uninitialised stack (or a neighbour) when it does not.

For every call `callee(.., &LOCAL, ..)` in a function of ROOT/*/ppc/part_*.c where LOCAL is declared as a scalar (not an array) and callee is itself a function of the same corpus, the callee body is scanned for the
reach of the parameter (offset + width of every `*(T *)(P + K)` / `*(T *)((int)P + K)` / `P[K]` access, the constant size of a memcpy/memmove/memset/bcopy with P as a pointer argument, and one level of
forwarding to another corpus function).  A reach larger than the local's declared size is a HIT.
Output (tab separated): PTR file:line caller local localsize callee param reach     Exit status 1 when anything is found.
Run it on the SOURCE corpus (Userspace) and on the LINKED trees (the build's glprog_link / ga_link / ... directories, where rewrites.mirror_frame has put every local with a Ghidra stack name at its stock
offset in ONE `ghidra_frame[N]` array: those are no longer `&scalar` arguments, so a hit in a linked tree is a local that lives in the image as a separate scalar).
A local that is ONE frame object declared as an array (`uint opFrame [42]`) is not a scalar: `&opFrame[12]` is not reported."""
import re, glob, sys

SZ = {'undefined1': 1, 'undefined2': 2, 'undefined4': 4, 'undefined8': 8, 'undefined': 1, 'byte': 1, 'char': 1, 'uchar': 1, 'bool': 1, 'ushort': 2, 'short': 2,
      'int': 4, 'uint': 4, 'long': 4, 'ulong': 4, 'float': 4, 'double': 8, 'longlong': 8, 'ulonglong': 8, 'dword': 4, 'word': 2, 'unsigned': 4}
TY = '(?:' + '|'.join(sorted(SZ, key=len, reverse=True)) + ')'
DECL = re.compile(r'^\s+(' + TY + r')\s+(\*?)\s*([A-Za-z_]\w*)\s*(?:\[\s*(\d+)\s*\])?\s*;')
HDR = re.compile(r'^/\* (\S+) @ 0x')
SIG = re.compile(r'^\w[\w\s\*]*?\b([A-Za-z_]\w*)\s*\(([^)]*)\)\s*$')
ACC = re.compile(r'\*\(\s*(' + TY + r')\s*\*\s*\)\s*\(\s*(?:\(int\)\s*)?%s\s*\+\s*(0x[0-9a-fA-F]+|\d+)\s*\)')
CPY = re.compile(r'\b_?(memcpy|memmove|memset|bcopy)\s*\(([^;]*?)\)\s*;')


def functions(lines):
    starts = [i for i, l in enumerate(lines) if HDR.match(l)] + [len(lines)]
    for k in range(len(starts) - 1):
        yield starts[k], starts[k + 1], HDR.match(lines[starts[k]]).group(1)


def parse(root):
    funcs = {}
    for f in sorted(glob.glob(root + '/*/ppc/part_*.c')) + sorted(glob.glob(root + '/ppc/part_*.c')) + sorted(glob.glob(root + '/part_*.c')):
        L = open(f, errors='replace').read().split('\n')
        tag = '/'.join(f.split('/')[-3:])
        for a, b, fn in functions(L):
            sig = None
            for i in range(a + 1, min(b, a + 4)):
                m = SIG.match(L[i])
                if m:
                    sig = m; break
            params = [p.strip() for p in sig.group(2).split(',')] if sig and sig.group(2).strip() else []
            ptypes = {}
            decls = {}
            for i in range(a + 1, b):
                m = DECL.match(L[i])
                if m:
                    t, star, nm, cnt = m.groups()
                    if nm in params and nm not in ptypes: ptypes[nm] = (t, bool(star))
                    elif nm not in decls: decls[nm] = (SZ[t] * (int(cnt) if cnt else 1), cnt is not None, bool(star))
            funcs[fn] = dict(file=f, tag=tag, a=a, b=b, L=L, params=params, ptypes=ptypes, decls=decls)
    return funcs


def reach_of(funcs, fn, pi, depth=0):
    F = funcs.get(fn)
    if not F or pi >= len(F['params']) or depth > 2: return 0
    P = F['params'][pi]; body = F['L'][F['a']:F['b']]; r = 0
    acc = re.compile(ACC.pattern % re.escape(P))
    esc = re.escape(P)
    idx = re.compile(r'\b' + esc + r'\s*\[\s*(0x[0-9a-fA-F]+|\d+)\s*\]')
    t = F['ptypes'].get(P, ('undefined1', False))
    for l in body:
        for m in acc.finditer(l): r = max(r, int(m.group(2), 0) + SZ[m.group(1)])
        if t[1]:
            for m in idx.finditer(l): r = max(r, (int(m.group(1), 0) + 1) * SZ[t[0]])
        for m in CPY.finditer(l):
            args = [x.strip() for x in re.split(r',(?![^()]*\))', m.group(2))]
            if len(args) >= 3 and re.fullmatch(r'(0x[0-9a-fA-F]+|\d+)', args[2]) and (re.fullmatch(r'(\(\w+\s*\*?\)\s*)?' + esc, args[0]) or re.fullmatch(r'(\(\w+\s*\*?\)\s*)?' + esc, args[1])):
                r = max(r, int(args[2], 0))
        for m in re.finditer(r'\b(_?\w+)\s*\(([^;]*)\)\s*;', l):                      # one level of forwarding to a corpus function
            callee = m.group(1)
            if callee in funcs and callee != fn:
                args = [x.strip() for x in re.split(r',(?![^()]*\))', m.group(2))]
                for j, ar in enumerate(args):
                    if re.fullmatch(r'(\(\w+\s*\*?\)\s*)?' + esc, ar): r = max(r, reach_of(funcs, callee, j, depth + 1))
    return r


def main(root):
    funcs = parse(root); found = 0
    callre = re.compile(r'\b(_?\w+)\s*\(([^;]*)\)')
    for fn, F in funcs.items():
        for ln in range(F['a'], F['b']):
            l = F['L'][ln]
            for m in callre.finditer(l):
                callee = m.group(1)
                if callee not in funcs or callee == fn: continue
                args = [x.strip() for x in re.split(r',(?![^()]*\))', m.group(2))]
                for j, ar in enumerate(args):
                    mm = re.fullmatch(r'(?:\(\w+\s*\*?\)\s*)?&\s*([A-Za-z_]\w*)', ar)
                    if not mm or mm.group(1) not in F['decls']: continue
                    size, isarr, isptr = F['decls'][mm.group(1)]
                    if isarr: continue
                    r = reach_of(funcs, callee, j)
                    if r > size:
                        print('PTR\t%s:%d\t%s\t%s\t%d\t%s\t%s\t%d' % (F['tag'], ln + 1, fn, mm.group(1), size, callee, funcs[callee]['params'][j] if j < len(funcs[callee]['params']) else '?', r))
                        found += 1
    return 1 if found else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1] if len(sys.argv) > 1 else 'Userspace'))
