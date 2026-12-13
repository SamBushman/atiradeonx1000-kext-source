"""stock_words.py - read 32-bit big-endian instruction words of a stock Mach-O (thin or fat; the ppc slice) by VM address.
  w = StockWords(path); w.word(addr) -> int or None;  w.is_blr(addr)  (0x4e800020)."""
import struct
class StockWords:
    def __init__(self, path):
        raw = open(path, 'rb').read()
        if struct.unpack('>I', raw[:4])[0] == 0xcafebabe:
            n = struct.unpack('>I', raw[4:8])[0]
            for i in range(n):
                ct, cs, off, size, al = struct.unpack('>5I', raw[8 + 20 * i:28 + 20 * i])
                if ct == 18: raw = raw[off:off + size]; break
        assert struct.unpack('>I', raw[:4])[0] == 0xfeedface, 'not a 32-bit big-endian Mach-O: ' + path
        ncmds = struct.unpack('>I', raw[16:20])[0]; self.segs = []; o = 28
        for _ in range(ncmds):
            cmd, cs = struct.unpack('>2I', raw[o:o + 8])
            if cmd == 1:
                vm, vs, fo, fs = struct.unpack('>4I', raw[o + 24:o + 40]); self.segs.append((vm, min(vs, fs), fo))
            o += cs
        self.raw = raw
    def word(self, a):
        for vm, sz, fo in self.segs:
            if vm <= a < vm + sz: return struct.unpack('>I', self.raw[fo + a - vm:fo + a - vm + 4])[0]
        return None
    def is_blr(self, a): return self.word(a) == 0x4e800020
