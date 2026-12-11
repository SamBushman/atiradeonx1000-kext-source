#!/usr/bin/env python3
"""eh_frame_fdes.py STOCK_BINARY - list the FDEs of the stock __TEXT,__eh_frame: pc_begin, pc_range, has-LSDA, CIE augmentation.  (#325)"""
import sys, os, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import machoutil as mo
def fdes(path):
  m = mo.load(path)
  s = [x for x in m.secs if x['name'] == '__eh_frame']
  if not s: return []
  s = s[0]
  data = open(path, 'rb').read()[s['off']:s['off'] + s['size']]
  base = s['addr']; p = 0; cies = {}; out = []
  def uleb(b, i):
      r = sh = 0
      while True:
          c = b[i]; i += 1; r |= (c & 0x7f) << sh; sh += 7
          if not c & 0x80: return r, i
  while p + 4 <= len(data):
      ln = struct.unpack('>I', data[p:p + 4])[0]
      if ln == 0: break
      body = p + 4; idv = struct.unpack('>I', data[body:body + 4])[0]
      if idv == 0:
          i = body + 5; j = data.index(b'\0', i); aug = data[i:j].decode(); cies[p] = aug
      else:
          cie = body - idv; aug = cies.get(cie, '?'); pcb = body + 4
          pc = (struct.unpack('>i', data[pcb:pcb + 4])[0] + base + pcb) & 0xffffffff
          rng = struct.unpack('>I', data[pcb + 4:pcb + 8])[0]
          al, k = uleb(data, pcb + 8)
          out.append((pc, rng, aug, al))
      p = body + ln


  return out

if __name__ == '__main__':
  for pc, rng, aug, al in fdes(sys.argv[1]): print('%08x\t%d\t%s\t%d' % (pc, rng, aug, al))

def cfi_summary(path):
    """{pc_begin: (pc_range, final-prologue CFA offset (max def_cfa_offset), sorted saved registers (reg:offset), augmentation)} - the unwind rule a frame of that function uses (#325 equivalence check)"""
    import re
    m = mo.load(path); s = [x for x in m.secs if x['name'] == '__eh_frame']
    if not s: return {}
    s = s[0]; data = open(path, 'rb').read()[s['off']:s['off'] + s['size']]; base = s['addr']; p = 0; cies = {}; res = {}
    def ul(b, i):
        r = sh = 0
        while True:
            c = b[i]; i += 1; r |= (c & 0x7f) << sh; sh += 7
            if not c & 0x80: return r, i
    def sl(b, i):
        r = sh = 0
        while True:
            c = b[i]; i += 1; r |= (c & 0x7f) << sh; sh += 7
            if not c & 0x80:
                if c & 0x40: r -= 1 << sh
                return r, i
    while p + 4 <= len(data):
        ln = struct.unpack('>I', data[p:p + 4])[0]
        if ln == 0: break
        body = p + 4; idv = struct.unpack('>I', data[body:body + 4])[0]
        if idv == 0:
            i = body + 5; j = data.index(b'\0', i); aug = data[i:j].decode(); i = j + 1
            ca, i = ul(data, i); da, i = sl(data, i); i += 1
            al, i = ul(data, i); cies[p] = (aug, ca, da)
        else:
            aug, ca, da = cies[body - idv]; pcb = body + 4
            pc = (struct.unpack('>i', data[pcb:pcb + 4])[0] + base + pcb) & 0xffffffff
            rng = struct.unpack('>I', data[pcb + 4:pcb + 8])[0]
            al, i = ul(data, pcb + 8); i += al; end = body + ln; cfa = 0; mx = 0; saves = {}
            while i < end:
                op = data[i]; i += 1; hi = op & 0xc0
                if hi == 0x40: continue
                if hi == 0x80:
                    o, i = ul(data, i); saves[op & 0x3f] = o * da
                elif hi == 0xc0: pass
                elif op == 0: pass
                elif op in (2,): i += 1
                elif op == 3: i += 2
                elif op == 4: i += 4
                elif op == 0xe: cfa, i = ul(data, i); mx = max(mx, cfa)
                elif op == 0xd: _, i = ul(data, i)
                elif op == 0xc: _, i = ul(data, i); cfa, i = ul(data, i); mx = max(mx, cfa)
                elif op == 5: r, i = ul(data, i); o, i = ul(data, i); saves[r] = o * da
                elif op == 9: _, i = ul(data, i); _, i = ul(data, i)
                elif op == 0x2e: _, i = ul(data, i)
                elif op in (0xa, 0xb): pass
                elif op == 0x11: r, i = ul(data, i); o, i = sl(data, i); saves[r] = o * da
                else: i = end
            res[pc] = (rng, mx, tuple(sorted(saves.items())), aug)
        p = body + ln
    return res


def parse_eh(path):
    """the stock __eh_frame as data for re-emission (#325): ({cie_offset: dict(aug, code_align, data_align, ra, pers_enc, pers_ptr_addr, lsda_enc, fde_enc, initial(bytes))},
    [dict(pc, range, cie, lsda (address or None), cfi(bytes after the augmentation data, padding included))]).  Addresses are stock vm addresses."""
    m = mo.load(path); s = [x for x in m.secs if x['name'] == '__eh_frame'][0]
    data = open(path, 'rb').read()[s['off']:s['off'] + s['size']]; base = s['addr']
    def ul(b, i):
        r = sh = 0
        while True:
            c = b[i]; i += 1; r |= (c & 0x7f) << sh; sh += 7
            if not c & 0x80: return r, i
    def sl(b, i):
        r = sh = 0
        while True:
            c = b[i]; i += 1; r |= (c & 0x7f) << sh; sh += 7
            if not c & 0x80:
                if c & 0x40: r -= 1 << sh
                return r, i
    cies, fdes, p = {}, [], 0
    while p + 4 <= len(data):
        ln = struct.unpack('>I', data[p:p + 4])[0]
        if ln == 0: break
        body = p + 4; end = body + ln; idv = struct.unpack('>I', data[body:body + 4])[0]
        if idv == 0:
            i = body + 5; j = data.index(b'\0', i); aug = data[i:j].decode(); i = j + 1
            ca, i = ul(data, i); da, i = sl(data, i); ra = data[i]; i += 1
            c = dict(aug=aug, code_align=ca, data_align=da, ra=ra, pers_enc=None, pers_ptr_addr=None, lsda_enc=None, fde_enc=None)
            if aug.startswith('z'):
                al, i = ul(data, i); k = i; i += al
                for ch in aug[1:]:
                    if ch == 'P':
                        c['pers_enc'] = data[k]; c['pers_ptr_addr'] = (struct.unpack('>i', data[k + 1:k + 5])[0] + base + k + 1) & 0xffffffff; k += 5
                    elif ch == 'L': c['lsda_enc'] = data[k]; k += 1
                    elif ch == 'R': c['fde_enc'] = data[k]; k += 1
            c['initial'] = data[i:end]; cies[p] = c
        else:
            c = cies[body - idv]; pcb = body + 4
            pc = (struct.unpack('>i', data[pcb:pcb + 4])[0] + base + pcb) & 0xffffffff
            rng = struct.unpack('>I', data[pcb + 4:pcb + 8])[0]
            al, i = ul(data, pcb + 8); ls = None
            if 'L' in c['aug']:
                v = struct.unpack('>i', data[i:i + 4])[0]
                ls = (v + base + i) & 0xffffffff if v else None
            i += al
            fdes.append(dict(pc=pc, range=rng, cie=body - idv, lsda=ls, cfi=data[i:end]))
        p = end
    return cies, fdes
