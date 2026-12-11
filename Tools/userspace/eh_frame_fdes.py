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
