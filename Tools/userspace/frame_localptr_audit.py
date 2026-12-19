#!/usr/bin/env python3
"""frame_localptr_audit.py ROOT - address arithmetic that walks OFF a local's address (defect class #282 / issue #358).

frame_adjacency_audit.py only sees `(int)ARR + idx + -N` and memcpy/memset sizes; frame_ptrarg_audit.py only sees `callee(&scalar)` reach inside the callee.
Neither sees the idiom that broke fragmentInstructionToIL (#358):
    dstOutPair = &dstToken;  ...  dstOutPair[0xd] = ..;  *(short *)((int)dstOutPair + 0x36) = r;       (reaches tempWord[] and ilInstB_blk[] by FRAME OFFSET)
i.e. a pointer that is initialised with the address of ONE local and then indexed / offset beyond that local's declared extent, so the access is only right if the
compiler places the neighbouring locals exactly where the stock frame had them.

For every function of ROOT/*/ppc/part_*.c (source corpora; run on the linked trees too) it collects the declared locals (scalar size, or array extent) and reports
  ALIAS   P = &LOCAL / &LOCAL[k] / (T*)&LOCAL / LOCAL (array), then P[const] / *(T*)((int)P + K) / *(T*)(P + K) / P + n whose byte end exceeds the local's extent
  DIRECT  (int)&LOCAL + K, *(T*)((int)&LOCAL + K), &LOCAL[k], LOCAL[const k] (array index >= extent, or any index on a scalar) beyond the extent
Output (tab separated): KIND file:line function local extent_bytes reach_bytes text.  Exit status 1 when anything is found.
"""
import re, glob, sys
SZ = {'undefined1': 1, 'undefined2': 2, 'undefined4': 4, 'undefined8': 8, 'undefined': 1, 'byte': 1, 'char': 1, 'uchar': 1, 'bool': 1, 'ushort': 2, 'short': 2, 'int': 4, 'uint': 4,
      'long': 4, 'ulong': 4, 'float': 4, 'double': 8, 'longlong': 8, 'ulonglong': 8, 'dword': 4, 'word': 2, 'unsigned': 4}
TY = '(?:' + '|'.join(sorted(SZ, key=len, reverse=True)) + ')'
DECL = re.compile(r'^\s+(' + TY + r')\s+(\*?)\s*([A-Za-z_]\w*)\s*(?:\[\s*(\d+)\s*\])?\s*;')
HDR = re.compile(r'^/\* (\S+) @ 0x')
NUM = r'(0x[0-9a-fA-F]+|\d+)'
def num(s): return int(s, 0)

def scan(path):
    out = []
    L = open(path, errors='replace').read().split('\n')
    fn = None; loc = {}; alias = {}
    for i, l in enumerate(L, 1):
        m = HDR.match(l)
        if m: fn = m.group(1); loc = {}; alias = {}; continue
        if fn is None: continue
        d = DECL.match(l)
        if d and not l.startswith('  /*'):
            t, ptr, nm, n = d.groups()
            if ptr: loc[nm] = ('ptr', SZ[t], 4)       # pointer variable: elem size, extent of the pointer itself
            else: loc[nm] = ('arr' if n else 'sc', SZ[t], SZ[t] * (int(n) if n else 1))
            continue
        # alias creation  P = &LOCAL ; P = &LOCAL[k] ; P = (T *)&LOCAL ; P = LOCAL (array)
        for a in re.finditer(r'\b([A-Za-z_]\w*)\s*=\s*(?:\([^()]*\*\)\s*)?&\s*([A-Za-z_]\w*)\s*(?:\[\s*' + NUM + r'\s*\])?\s*;', l):
            p, base, k = a.group(1), a.group(2), a.group(3)
            if base in loc and loc[base][0] in ('sc', 'arr') and p in loc and loc[p][0] == 'ptr':
                off = (num(k) * loc[base][1]) if k else 0
                alias[p] = (base, off)
        for a in re.finditer(r'\b([A-Za-z_]\w*)\s*=\s*([A-Za-z_]\w*)\s*;', l):
            p, base = a.group(1), a.group(2)
            if base in loc and loc[base][0] == 'arr' and p in loc and loc[p][0] == 'ptr': alias[p] = (base, 0)
        # alias uses
        for p, (base, off) in alias.items():
            ext = loc[base][2]; es = loc[p][1]
            for u in re.finditer(r'\b' + p + r'\s*\[\s*' + NUM + r'\s*\]', l):
                end = off + (num(u.group(1)) + 1) * es
                if end > ext: out.append(('ALIAS', i, fn, base, ext, end, u.group(0)))
            for u in re.finditer(r'\*\(\s*(' + TY + r')\s*\*\s*\)\s*\(\s*\(int\)\s*' + p + r'\s*\+\s*' + NUM + r'\s*\)', l):
                end = off + num(u.group(2)) + SZ[u.group(1)]
                if end > ext: out.append(('ALIAS', i, fn, base, ext, end, u.group(0)))
            for u in re.finditer(r'\(int\)\s*' + p + r'\s*\+\s*' + NUM + r'\)', l):
                if u.group(0).startswith('(int)' + p) and num(u.group(1)) + off >= ext:
                    out.append(('ALIAS', i, fn, base, ext, off + num(u.group(1)), u.group(0)))
            for u in re.finditer(r'\b' + p + r'\s*\+\s*' + NUM + r'\b', l):
                end = off + (num(u.group(1)) + 1) * es
                if end > ext + 0 and not re.search(r'\(int\)\s*' + p + r'\s*\+', l[max(0, u.start() - 8):u.end()]): out.append(('ALIAS', i, fn, base, ext, end, u.group(0)))
        # direct
        for u in re.finditer(r'\(int\)\s*&\s*([A-Za-z_]\w*)\s*(?:\[\s*' + NUM + r'\s*\])?\s*\+\s*' + NUM, l):
            b = u.group(1)
            if b in loc and loc[b][0] in ('sc', 'arr'):
                off = num(u.group(2)) * loc[b][1] if u.group(2) else 0
                if off + num(u.group(3)) >= loc[b][2]: out.append(('DIRECT', i, fn, b, loc[b][2], off + num(u.group(3)), u.group(0)))
        for u in re.finditer(r'(&?)\b([A-Za-z_]\w*)\s*\[\s*' + NUM + r'\s*\]', l):
            b = u.group(2)
            if b in loc and loc[b][0] in ('sc', 'arr'):
                end = (num(u.group(3)) + (0 if u.group(1) else 1)) * loc[b][1]
                if end > loc[b][2]: out.append(('DIRECT', i, fn, b, loc[b][2], end, u.group(0)))
    return out

def main():
    root = sys.argv[1]; n = 0
    files = sorted(glob.glob(root + '/*/ppc/part_*.c')) if glob.glob(root + '/*/ppc') else sorted(glob.glob(root + '/part_*.c'))
    for f in files:
        for k, i, fn, b, ext, end, t in scan(f):
            n += 1; print('\t'.join([k, '%s:%d' % (f.split('Userspace/')[-1], i), fn, b, str(ext), str(end), t[:80]]))
    print('# hits', n, file=sys.stderr); sys.exit(1 if n else 0)
main()
