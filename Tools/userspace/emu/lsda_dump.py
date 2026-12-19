#!/usr/bin/env python3
"""lsda_dump.py STOCK_MACHO [FUNC_HEX ...] (fork F, Dec 19): parse __eh_frame FDEs (LSDA pointer) and the LSDA call-site tables (__gcc_except_tab); print per function: call-site ranges -> landing pad, action."""
import sys, os, struct
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
import machoutil
m = machoutil.load(sys.argv[1]); want = [int(x, 16) for x in sys.argv[2:]]
S = {s['name']: s for s in m.secs}
eh = S['__eh_frame']; D = m.read(eh['addr'], eh['size']); base = eh['addr']
def uleb(b, o):
    r = 0; s = 0
    while True:
        x = b[o]; o += 1; r |= (x & 0x7f) << s; s += 7
        if not x & 0x80: return r, o
def sleb(b, o):
    r, o2 = uleb(b, o); 
    if b[o2 - 1] & 0x40: r -= 1 << (7 * (o2 - o))
    return r, o2
def rdptr(b, o, enc, secbase):
    if enc == 0xff: return None, o
    f = enc & 0x0f; ap = enc & 0x70
    if f == 0: v = struct.unpack('>I', b[o:o+4])[0]; n = 4
    elif f == 3: v = struct.unpack('>I', b[o:o+4])[0]; n = 4
    elif f == 0x0b: v = struct.unpack('>i', b[o:o+4])[0]; n = 4
    elif f == 2: v = struct.unpack('>H', b[o:o+2])[0]; n = 2
    elif f == 1: v, n2 = uleb(b, o); n = n2 - o
    else: raise ValueError('enc %x' % enc)
    if ap == 0x10: v = (v + secbase + o) & 0xffffffff
    return v, o + n
cies = {}; o = 0; fdes = []
while o + 4 <= len(D):
    ln = struct.unpack('>I', D[o:o+4])[0]
    if ln == 0: break
    st = o + 4; en = st + ln; cid = struct.unpack('>I', D[st:st+4])[0]
    if cid == 0:
        p = st + 4; ver = D[p]; p += 1; aug = D[p:D.index(b'\0', p)].decode(); p += len(aug) + 1
        ca, p = uleb(D, p); da, p = sleb(D, p); ra = D[p]; p += 1
        info = {'aug': aug, 'fde_enc': 0, 'lsda_enc': 0xff}
        if aug.startswith('z'):
            al, p = uleb(D, p); q = p
            for ch in aug[1:]:
                if ch == 'P': pe = D[q]; q += 1; _, q = rdptr(D, q, pe, base)
                elif ch == 'L': info['lsda_enc'] = D[q]; q += 1
                elif ch == 'R': info['fde_enc'] = D[q]; q += 1
        cies[o] = info
    else:
        ci = cies.get(st - cid)
        if ci:
            p = st + 4; pc, p = rdptr(D, p, ci['fde_enc'], base); rg, p = rdptr(D, p, ci['fde_enc'] & 0x0f, base)
            lsda = None
            if ci['aug'].startswith('z'):
                al, p = uleb(D, p); q = p
                if 'L' in ci['aug']: lsda, _ = rdptr(D, q, ci['lsda_enc'], base)
            fdes.append((pc, rg, lsda))
    o = en
print('%d FDEs' % len(fdes))
for pc, rg, lsda in sorted(fdes):
    if want and not any(pc <= w < pc + rg for w in want): continue
    print('FDE %x..%x lsda=%s' % (pc, pc + rg, hex(lsda) if lsda else None))
    if not lsda: continue
    lb = m.read(lsda, 160); p = 0
    lse = lb[p]; p += 1
    lpstart = pc
    if lse != 0xff: lpstart, p = rdptr(lb, p, lse, lsda)
    tte = lb[p]; p += 1
    if tte != 0xff: tto, p = uleb(lb, p)
    cse = lb[p]; p += 1; cl, p = uleb(lb, p); end = p + cl
    while p < end:
        a, p = rdptr(lb, p, cse & 0x0f, 0); l, p = rdptr(lb, p, cse & 0x0f, 0); lp, p = rdptr(lb, p, cse & 0x0f, 0); act, p = uleb(lb, p)
        print('   call %x..%x  pad %s  action %d' % (pc + a, pc + a + l, hex(lpstart + lp) if lp else '-', act))
