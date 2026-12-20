#!/usr/bin/env python3
# Decode the 26 D40 crt3 "pic_jump" stub rows (stock GLDriver __text 0x1af4..0x27a4, 32 B each) and map each to the symbol stub / import it tail-jumps to.
# usage: jumpstubs.py <proof_ledger dt94 tsv> <stock gld> <h7 gld>  (needs emurun.Img from evidence_324/emu_differential)
import sys, struct, re
sys.path.insert(0, '/home/sam/g5logs/g181/emu')
import emurun as e
rows = [l.split('\t') for l in open(sys.argv[1]) if 'DEMOTED-NO-EVIDENCE' in l]
S = e.Img(sys.argv[2], 0); H = e.Img(sys.argv[3], 0)
def W(I, a): return struct.unpack('>I', I.mem[a:a + 4])[0]
def sx(v): return v - 0x10000 if v & 0x8000 else v
def symstub(I, a):   # standard picsymbolstub1: mflr r0; bcl; mflr r11; addis r11,r11,hi; mtlr r0; lwzu r12,lo(r11); mtctr r12; bctr
    w = [W(I, a + 4 * i) for i in range(8)]
    if w[0] == 0x7c0802a6 and w[1] == 0x429f0005 and w[2] == 0x7d6802a6 and (w[3] >> 16) == 0x3d6b and w[4] == 0x7c0803a6 and (w[5] >> 16) == 0x3d8b + 0 - 0 or False: pass
    if w[0] == 0x7c0802a6 and w[1] == 0x429f0005 and w[2] == 0x7d6802a6 and (w[3] >> 16) == 0x3d6b and w[4] == 0x7c0803a6 and (w[5] >> 16) == 0x858b and w[6] == 0x7d8903a6 and w[7] == 0x4e800420:
        slot = (a + 8 + ((w[3] & 0xffff) << 16) + sx(w[5] & 0xffff)) & 0xffffffff; return slot
    return None
print('row\taddr\tshape\tjump_target\ttarget_kind\tlazy_slot\timport\tname_match\th7_has_import_stub')
for r in rows:
    nm = r[1]; a = int(re.search(r'_([0-9a-f]{8})$', nm)[1], 16); w = [W(S, a + 4 * i) for i in range(8)]
    ok = w[0] == 0x7c0802a6 and w[1] == 0x429f0005 and w[2] == 0x7d8802a6 and (w[3] >> 16) == 0x3d8c and w[4] == 0x7c0803a6 and (w[5] >> 16) == 0x398c and w[6] == 0x7d8903a6 and w[7] == 0x4e800420
    if not ok: print('%s\t%x\tUNDECODED\t%s' % (nm, a, ' '.join('%08x' % x for x in w))); continue
    tgt = (a + 8 + ((w[3] & 0xffff) << 16) + sx(w[5] & 0xffff)) & 0xffffffff
    slot = symstub(S, tgt); imp = ''
    if slot is not None:
        imp = dict(S.stubslots).get(slot, '') or str(S.imports.get(slot, ''))
    kind = 'symbol_stub' if slot is not None else ('function@%x' % tgt)
    base = re.sub(r'_stub_[0-9a-f]{8}$', '', nm).lstrip('_')
    match = 'yes' if imp and imp.lstrip('_') == base else ('n/a(internal)' if slot is None else 'NO')
    hh = 'yes' if imp and any(n.lstrip('_') == imp.lstrip('_') for _, n in H.stubslots) else ('' if not imp else 'no')
    print('%s\t%x\tpic_jump\t%x\t%s\t%s\t%s\t%s\t%s' % (nm, a, tgt, kind, ('%x' % slot) if slot else '', imp, match, hh))
