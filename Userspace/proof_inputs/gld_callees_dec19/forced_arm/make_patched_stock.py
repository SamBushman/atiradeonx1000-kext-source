#!/usr/bin/env python3
"""make_patched_stock.py STOCK_DYLIB OUTDIR (fork F, Dec 19): byte-patched copies of the stock libGLProgrammability for the forced-arm isolation runs H asked for.
 err_k{4,8,12,16,20}: TParseContext::error (stock 97b9a7c4): the table load at 97b9a818 `lwz r0,8(r2)` (80020008) becomes `lwz r0,k(r2)`; r2 = table base 97b9a82c, entry k/4 -> arms 97b9a844/850/85c/868/874
   (k=8 is the unpatched word: copy err_k8 == stock, a sanity copy).
 shc_throw: _ShCompile (stock 97ba10c8): the check at 97ba1170/1180 is patched by hand (see PATCHES below once the instruction is read); NOT generated blindly.
Only these words change; every other byte equals the stock image (verified by cmp-style diff after writing)."""
import sys, os, struct
sys.path.insert(0, os.path.expanduser('~/wt_perf_p2/Tools/userspace'))
import machoutil
stock, outdir = sys.argv[1:3]
m = machoutil.load(stock); text = [s for s in m.secs if s['name'] == '__text'][0]
data = open(stock, 'rb').read()
def off(a): return text['off'] + (a - text['addr'])
os.makedirs(outdir, exist_ok=True)
assert struct.unpack('>I', data[off(0x97b9a818):off(0x97b9a818) + 4])[0] == 0x80020008, 'stock word at 97b9a818 is not lwz r0,8(r2)'
for k in (4, 8, 12, 16, 20):
    b = bytearray(data); b[off(0x97b9a818):off(0x97b9a818) + 4] = struct.pack('>I', 0x80020000 | k)
    open(os.path.join(outdir, 'err_k%d.dylib' % k), 'wb').write(b)
    nd = sum(1 for x, y in zip(data, b) if x != y); print('err_k%d.dylib: %d byte(s) differ from stock' % (k, nd))
# _ShCompile 97ba10c8: 97ba1170 `subf r9,r0,r0` (7d200050) makes r9 = r0 - r0 = 0 on EVERY execution, so `cmplw cr7,r9,r0` / `ble` at 97ba1180/1184 always falls to 97ba1194: the throw at 97ba1190 is unreachable for any
# real size (it needs 0 > max_size unsigned).  The patch `li r9,-1` (3920ffff) forces r9 = 0xffffffff > max_size, so the throw (bl 97c1e720 = __throw_length_error via stub) is taken.
assert struct.unpack('>I', data[off(0x97ba1170):off(0x97ba1170) + 4])[0] == 0x7d200050
b = bytearray(data); b[off(0x97ba1170):off(0x97ba1170) + 4] = struct.pack('>I', 0x3920ffff)
open(os.path.join(outdir, 'shc_throw.dylib'), 'wb').write(b); print('shc_throw.dylib: %d byte(s) differ' % sum(1 for x, y in zip(data, b) if x != y))
# NOTE: the shc_throw patch throws __throw_length_error (not out_of_range). Build copies: `cp shc_throw.dylib shc_throw_copy.dylib` for ARM_SC. Rows: shc_throw_cmds.tsv (spec fr_wc_f.spec from f_requests_dec18/gcall = _ShInitialize + _ShConstructCompiler + _ShCompile; every snippet reaches 97ba1170, which runs right after the handle->compiler lookup).
