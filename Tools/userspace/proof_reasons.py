#!/usr/bin/env python3
"""proof_reasons.py - why is a corpus function not in any fnfuzz ledger? (re-applies the fnfuzz_gen.py exclusion rules to the stock bytes)

  proof_reasons.py --corpus C --ledger Userspace/<C>/ppc/ledger.tsv --stock STOCK_MACHO --covered NAMES.txt --out OUT.tsv

Per function: hazards found in the stock code, using the generator's own predicates (bctrl/blrl/sc, mtspr/mfspr other than lr/ctr/xer, red-zone loads of the caller frame
(lwz.. off(r1) with off in -0x100..-1), sync/eieio/isync/lwarx/stwcx./dcbz/dcbf/icbi/dcbst, direct `bl` to an import outside the generator whitelist, or to an UNSAFE import)
and the ledger kind the generator would put it in: plain (no hazard), ctx (only indirect calls / non-whitelisted imports that are not UNSAFE), imp (only non-whitelisted imports),
EXCLUDED:<hazards>. `covered` lists the names that really are in a ledger; ELIGIBLE-NOT-IN-LEDGER = the generator's rules admit it but no ledger has it (name/asm-label/anchor gap)."""
import argparse, os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import machoutil, proof_static as ps

UNSAFE = re.compile(r'^_?(NS[A-Z]|IO[A-Z]|exit$|scandir$|mach_|host_info$|sysctl$|PP[A-Z]|Sh[A-Z]|glp|pthread_(?!mutex)|fork|exec|kill|abort$|system$|open$|write$|read$|unlink$)')
WL = set('memcpy memset bcopy memmove memcmp strlen strcmp strncmp strcpy strncpy strcat strchr strrchr bzero sqrt sqrtf pow powf exp exp2 log log2 log10 sin cos tan atan atan2 asin acos floor ceil fabs fmod modf frexp ldexp abs labs'.split())
HW = {598: 'sync', 854: 'eieio', 20: 'lwarx', 150: 'stwcx.', 1014: 'dcbz', 86: 'dcbf', 982: 'icbi', 54: 'dcbst'}


def hazards(ws, start, img):
    hz = []
    for i, w in enumerate(ws):
        op = w >> 26; pc = start + 4 * i
        if w == 0x4e800421: hz.append('bctrl')
        elif w == 0x4e800021: hz.append('blrl')
        elif w == 0x44000002: hz.append('sc')
        elif op == 31:
            xo = (w >> 1) & 0x3ff
            if xo in (467, 339):
                spr = ((w >> 16) & 31) | (((w >> 11) & 31) << 5)
                if spr not in (1, 8, 9): hz.append('spr')
            elif xo in HW: hz.append(HW[xo])
        elif op == 19 and ((w >> 1) & 0x3ff) == 150: hz.append('isync')
        elif op in (32, 34, 40, 42, 48, 50) and ((w >> 16) & 31) == 1:
            d = ps.sx(w & 0xffff, 16)
            if -0x100 <= d < 0: hz.append('redzone')
        elif op == 18 and (w & 1):
            kind, tgt, lk = ps.decode_branch(w, pc)
            r = img.resolve(tgt)
            if r and r[0].startswith('stub:'):
                nm = r[0][5:]
                if nm.lstrip('_') not in WL: hz.append('import')
                if UNSAFE.match(nm): hz.append('unsafe:' + nm)
    return hz


def main():
    ap = argparse.ArgumentParser()
    for k in ('corpus', 'ledger', 'stock', 'covered', 'out'): ap.add_argument('--' + k, required=True)
    a = ap.parse_args()
    img = ps.Img(a.stock)
    rows = [(int(p[0], 16), int(p[1]), p[2]) for p in (l.rstrip('\n').split('\t') for l in open(a.ledger)) if len(p) >= 3]
    img.set_funcs([(ad, ad + sz, nm) for ad, sz, nm in rows])
    cov = set(l.strip() for l in open(a.covered))
    out = open(a.out, 'w'); out.write('#corpus\tfunction\tstock_addr\tsize\tin_ledger\thazards\tgenerator_kind\n')
    cnt = {}
    for ad, sz, nm in rows:
        ws = img.words(ad, sz)
        if ws is None: continue
        ws = ps.strip_nops(ws)
        hz = hazards(ws, ad, img)
        s = sorted(set(hz))
        base = [h for h in s if not h.startswith('unsafe:') and h not in ('bctrl', 'import')]
        if not hz: kind = 'plain'
        elif base or 'blrl' in s or 'sc' in s: kind = 'EXCLUDED:' + ','.join(s)
        elif any(h.startswith('unsafe:') for h in s): kind = 'EXCLUDED-UNSAFE:' + ','.join(s)
        elif 'bctrl' in s: kind = 'ctx'
        else: kind = 'imp'
        inl = nm in cov
        if not inl and kind in ('plain', 'ctx', 'imp'): label = 'ELIGIBLE-NOT-IN-LEDGER:' + kind
        elif inl: label = 'IN-LEDGER'
        else: label = kind
        cnt[label.split(':')[0] + (':' + label.split(':')[1].split(',')[0] if ':' in label else '')] = cnt.get(label.split(':')[0] + (':' + label.split(':')[1].split(',')[0] if ':' in label else ''), 0) + 1
        out.write('%s\t%s\t0x%x\t%d\t%s\t%s\t%s\n' % (a.corpus, nm, ad, sz, 'yes' if inl else 'no', ','.join(s) or '-', label))
    sys.stderr.write('%s: %s\n' % (a.corpus, ' '.join('%s=%d' % kv for kv in sorted(cnt.items(), key=lambda x: -x[1])[:14])))


if __name__ == '__main__':
    main()
