import sys, os, re, collections
sys.path.insert(0, 'Tools/userspace/emu')
import trace_diff as T
name = sys.argv[1]; n = int(sys.argv[2])
stock, reb, ledger = sys.argv[3:6]
T._init(stock, reb, 'Userspace/ATIRadeonX1000GLDriver/ppc/link/symbol_map.tsv', sys.argv[6], ledger, 'Userspace/ATIRadeonX1000GLDriver/ppc/ledger.tsv', '/home/sam/g5logs/fnf_237/gld_nargs.tsv', n, None)
orig = T.eval_input; H = collections.Counter(); ex = {}
import struct
PATCH = os.environ.get('EFF_NOCLAMP') == '1'
def ev(row, ia, da, sw, arena, *a, **k):
    if PATCH:
        off = ia[0] - T.ARENA
        if 0 <= off <= len(arena) - 0x120:
            b = bytearray(arena); b[off+0xf4:off+0xf8] = struct.pack('>I', 0); b[off+0xf8:off+0xfc] = struct.pack('>I', 0x3f800000); arena = bytes(b)
    r = orig(row, ia, da, sw, arena, *a, **k); v, det = r[0], r[1]
    if v not in ('IDENTICAL', 'REORDERED', 'READ_SET', 'FAULT_SITE', 'LAYOUT_DEP'):
        key = v + ': ' + re.sub(r'\(\d{9,10}', '(ADDR', det)[:260]; H[key] += 1; ex.setdefault(key, det)
    return r
T.eval_input = ev
row = T.load_row(ledger, name); T.fuzz_row(row, n, T._G['S'], T._G['R'], T._G['sims'], T._G['ctl'])
tot=sum(H.values()); print("TOTAL nonident", tot)
for k, c in H.most_common(400):
    if "write" in k or k.startswith("EFFECTS") or k.startswith("FAULT_MISMATCH") or k.startswith("UNINIT"): print(c, k)
print("reads-only rows", sum(c for k,c in H.items() if not ("write" in k or k.startswith("EFFECTS") or k.startswith("FAULT_MISMATCH"))))
