#!/usr/bin/env python3
"""frame_ptrarg_classify.py AUDIT.txt LINKDIR_BY_CORPUS... - classify the hits of frame_ptrarg_audit.py (#323) against the STOCK frame layout.

The linked trees carry, per function, the comment `frame slots (real name = Ghidra name): NAME = local_30, ...`; Ghidra's NN is the distance below the caller's r1, so the stock address
of a slot is -NN.  For a hit (caller, LOCAL of size S handed to callee, callee reaches R bytes through the parameter) the window [-NN, -NN+R) is checked against the other named slots of
the same function:
  SPLIT   one or more other named locals lie inside the window: the decompiler split ONE stock object into several scalars (the callee reaches over all of them);
          `layout` lists them in address order and says whether they tile the window with no gap (CONTIGUOUS) or not.
  TAIL    no other named local in the window: the callee reaches unnamed frame bytes above LOCAL (an out/in buffer Ghidra only saw the first word of; mirror_frame reserves the tail)
  NOOFF   the Ghidra name carries no frame offset (cannot be placed)
Output: CLASS<TAB>corpus<TAB>caller<TAB>local<TAB>size<TAB>callee<TAB>reach<TAB>stock offset<TAB>layout
usage: frame_ptrarg_classify.py AUDIT.txt gld=DIR gleng=DIR glprog=DIR ...   (corpus = first path component of the audit's file column, as printed: ATIRadeonX1000GLDriver -> gld)"""
import re, sys, glob, os

CORP = {'ATIRadeonX1000GLDriver': 'gld', 'GLEngine': 'gleng', 'libGLProgrammability': 'glprog', 'libGL': 'libgl', 'ATIRadeonX1000GA': 'ga', 'ATIRadeonX1000VADriver': 'va'}
SZ = {'undefined1': 1, 'undefined2': 2, 'undefined4': 4, 'undefined8': 8, 'byte': 1, 'char': 1, 'uchar': 1, 'bool': 1, 'ushort': 2, 'short': 2, 'int': 4, 'uint': 4, 'long': 4, 'ulong': 4,
      'float': 4, 'double': 8, 'longlong': 8, 'ulonglong': 8}


def slots(linkdir):
    """caller -> {real name: (ghidra name, frame distance NN or None)}"""
    out = {}
    for f in sorted(glob.glob(linkdir + '/part_*.c')):
        cur = None
        for l in open(f, errors='replace'):
            m = re.match(r'^/\* (\S+) @ 0x', l)
            if m: cur = m.group(1); out.setdefault(cur, {})
            m = re.search(r'frame slots \(real name = Ghidra name\): (.*?)\s*\*/', l)
            if m and cur:
                for it in m.group(1).split(','):
                    mm = re.match(r'\s*(\w+) = (\w+)', it)
                    if mm:
                        g = mm.group(2); n = re.search(r'_([0-9a-fA-F]+)$', g)
                        out[cur][mm.group(1)] = (g, int(n.group(1), 16) if n else None)
    return out


def source_sizes(root, corpus_dir):
    """caller -> {name: size} from the source corpus declarations"""
    DECL = re.compile(r'^\s+(' + '|'.join(sorted(SZ, key=len, reverse=True)) + r')\s+(\*?)\s*([A-Za-z_]\w*)\s*(?:\[\s*(\d+)\s*\])?\s*;')
    out = {}
    for f in sorted(glob.glob(os.path.join(root, corpus_dir, 'ppc', 'part_*.c'))):
        cur = None
        for l in open(f, errors='replace'):
            m = re.match(r'^/\* (\S+) @ 0x', l)
            if m: cur = m.group(1); out.setdefault(cur, {})
            m = DECL.match(l)
            if m and cur:
                t, star, nm, cnt = m.groups()
                out[cur][nm] = (4 if star else SZ[t]) * (int(cnt) if cnt else 1)
            m = re.match(r'^\s+undefined1\s+(\w+)\s*\[(\d+)\]\s*;', l)
    return out


def main():
    audit = sys.argv[1]; links = dict(a.split('=') for a in sys.argv[2:])
    root = os.environ.get('SRC_ROOT', 'Userspace')
    SL = {c: slots(d) for c, d in links.items()}; SS = {}
    seen = set()
    for l in open(audit):
        p = l.rstrip('\n').split('\t')
        if p[0] != 'PTR': continue
        _, loc, caller, local, size, callee, param, reach = p
        cdir = loc.split('/')[0]; corpus = CORP[cdir]
        key = (corpus, caller, local, callee, param)
        if key in seen: continue
        seen.add(key)
        sl = SL[corpus].get(caller, {}); sizes = SS.setdefault(corpus, source_sizes(root, cdir)).get(caller, {})
        size = int(size); reach = int(reach)
        if local not in sl or sl[local][1] is None:
            print('\t'.join(['NOOFF', corpus, caller, local, str(size), callee, str(reach), '-', sl.get(local, ('?',))[0]])); continue
        a = -sl[local][1]
        inside = []
        for nm, (g, nn) in sl.items():
            if nm == local or nn is None: continue
            b = -nn; sz = sizes.get(nm, 4)
            if b < a + reach and b + sz > a + size: inside.append((b - a, nm, sz, g))
        inside.sort()
        if not inside:
            cls = 'TAIL'; lay = ''
        else:
            cur = size; ok = True
            for off, nm, sz, g in inside:
                if off != cur: ok = False
                cur = off + sz
            cls = 'SPLIT' if ok and cur >= reach else 'SPLITGAP'
            lay = ' '.join('+%d:%s(%d)' % (o, n, s) for o, n, s, g in inside) + ('' if ok else ' [gaps]') + (' [end %d of %d]' % (cur, reach))
        print('\t'.join([cls, corpus, caller, local, str(size), callee, str(reach), '%s=-0x%x' % (sl[local][0], -a), lay]))


if __name__ == '__main__':
    main()
