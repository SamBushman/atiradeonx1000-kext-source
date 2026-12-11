"""eh_raw.py - the stock's C++ exception data for functions emitted as raw code (#325).

A function whose landing pads are code the C corpus cannot express is linked from the stock's own words (link_corpus raw entries: every instruction keeps its
offset, relative branches / PIC data accesses are symbolic), so the stock's call-site table is valid for it unchanged.  This module reads the stock FDE + LSDA of such a
function and writes them back as assembler: a zPLR CIE/FDE (personality cell, LSDA pointer, the stock's CFI bytes) and the LSDA with its type-table entries pointing at local
cells that hold the typeinfo symbols."""
import struct


def uleb(b, i):
    r = sh = 0
    while True:
        c = b[i]; i += 1; r |= (c & 0x7f) << sh; sh += 7
        if not c & 0x80:
            return r, i


def sleb(b, i):
    r = sh = 0
    while True:
        c = b[i]; i += 1; r |= (c & 0x7f) << sh; sh += 7
        if not c & 0x80:
            if c & 0x40:
                r -= 1 << sh
            return r, i


def parse_lsda(read, addr):
    """-> (bytes of the whole LSDA, list of (offset, kind) of its type-table words) ; read(addr, n) -> bytes"""
    head = read(addr, 64)
    i = 0
    assert head[i] == 0xff, 'LPStart given: not supported'; i += 1
    tenc = head[i]; i += 1
    assert tenc in (0xff, 0x00, 0x9b), 'type table encoding 0x%x' % tenc
    ttype_base = None
    if tenc != 0xff:
        off, i = uleb(head, i); ttype_base = i + off
    cenc = head[i]; i += 1
    assert cenc in (0x01, 0x03), 'call-site encoding 0x%x' % cenc
    clen, i = uleb(head, i)
    big = read(addr, 4096)
    cs_end = i + clen
    acts = []
    j = i
    while j < cs_end:
        if cenc == 0x01:
            _, j = uleb(big, j); _, j = uleb(big, j); _, j = uleb(big, j)
        else:
            j += 12
        a, j = uleb(big, j); acts.append(a)
    act_start = cs_end
    act_end = act_start; maxf = 0; minf = 0
    for a in acts:
        p = act_start + a - 1 if a else None
        while p is not None and a:
            f, q = sleb(big, p); nx, q2 = sleb(big, q)
            act_end = max(act_end, q2)
            maxf = max(maxf, f); minf = min(minf, f)
            if nx == 0: break
            p = q + nx
    ents = []
    if ttype_base is not None:
        for k in range(1, maxf + 1):
            ents.append(ttype_base - 4 * k)
    end = max([act_end] + ([ttype_base] if ttype_base is not None else []))
    # exception specifications: filter -n = byte offset n-1 into the list that starts at ttype_base, uleb type indexes ending in 0
    if ttype_base is not None and minf < 0:
        for a in acts:
            p = act_start + a - 1 if a else None
            while p is not None and a:
                f, q = sleb(big, p); nx, q2 = sleb(big, q)
                if f < 0:
                    s = ttype_base - f - 1
                    while True:
                        v, s = uleb(big, s)
                        if v == 0: break
                    end = max(end, s)
                if nx == 0: break
                p = q + nx
    return big[:end], ents, tenc


def emit(blobs, read, label_for_code, label_for_data, pers_cell, tag='eh'):
    """blobs: [(F, range, lsda_addr or None, cfi_bytes, cie)] ; returns assembler lines (sections are switched inside; ends in .text).  label_for_code(F) is the raw entry label.
    A function without an LSDA gets the stock's own augmentation data (zPLR: length 4 and a zero LSDA pointer; zPR: length 0); the CIE of each kind used is emitted once,
    with the stock's augmentation and initial instructions (bytes verbatim, padding included)."""
    o = ['.section __DATA,__const', '.align 2', 'L%s_pers:' % tag, '.long %s' % label_for_code(pers_cell)]
    lsda_lines = []
    for F, rng, lsda, cfi, cie in blobs:
        if lsda is None:
            continue
        data, ents, tenc = parse_lsda(read, lsda)
        entset = {e - lsda: e for e in ents}
        lsda_lines += ['.align 2', 'L%s_lsda_%x:' % (tag, F)]
        k = 0
        pos = 0
        while pos < len(data):
            if pos in entset:
                ea = entset[pos]
                v = struct.unpack('>i', data[pos:pos + 4])[0]
                if v == 0:
                    lsda_lines.append('.long 0')
                elif tenc == 0x00:
                    lsda_lines.append('.long %s' % label_for_data(v & 0xffffffff))      # absolute pointer: dyld rebases the word (__DATA)
                else:
                    cell = (ea + v) & 0xffffffff
                    tgt = struct.unpack('>I', read(cell, 4))[0]
                    cl = 'L%s_ti_%x_%d' % (tag, F, k); k += 1
                    o += ['.align 2', '%s:' % cl, '.long %s' % label_for_data(tgt)]
                    lsda_lines.append('.long %s - .' % cl)
                pos += 4
            else:
                lsda_lines.append('.byte 0x%02x' % data[pos]); pos += 1
    o += ['.section __DATA,__gcc_except_tab'] + lsda_lines
    # the type cells above live in __const; the LSDA stays in __gcc_except_tab
    o += ['.section __TEXT,__eh_frame,coalesced,no_toc+strip_static_syms+live_support']
    kinds = {}
    for F, rng, lsda, cfi, cie in blobs:
        kinds[cie['aug']] = cie
    for aug, cie in sorted(kinds.items()):
        c = 'L%s_CIE_%s' % (tag, aug)
        n = 1 + 4 + (1 if 'L' in aug else 0) + 1
        body = ['.long 0x0', '.byte 0x1', '.ascii "%s\\0"' % aug, '.byte 0x%x' % cie['code_align'], '.byte 0x%x' % (cie['data_align'] & 0x7f), '.byte 0x%x' % cie['ra'],
                '.byte 0x%x' % n, '.byte 0x%x' % cie['pers_enc'], '.long L%s_pers - .' % tag]
        if 'L' in aug:
            body.append('.byte 0x%x' % cie['lsda_enc'])
        body.append('.byte 0x%x' % cie['fde_enc'])
        body += ['.byte 0x%02x' % b for b in cie['initial']]
        o += [c + ':', '.set %s_cl,%s_E-%s_S' % (c, c, c), '.long %s_cl' % c, '%s_S:' % c] + body + ['.align 2', '%s_E:' % c]
    for F, rng, lsda, cfi, cie in blobs:
        c = 'L%s_CIE_%s' % (tag, cie['aug'])
        o += ['L%s_SF_%x:' % (tag, F), '.set L%s_fl_%x,L%s_EF_%x-L%s_AF_%x' % (tag, F, tag, F, tag, F), '.long L%s_fl_%x' % (tag, F),
              'L%s_AF_%x:' % (tag, F), '.long L%s_AF_%x - %s' % (tag, F, c), '.long %s - .' % label_for_code(F), '.long %d' % rng]
        if 'L' not in cie['aug']:
            o += ['.byte 0x0']
        elif lsda is None:
            o += ['.byte 0x4', '.long 0']
        else:
            o += ['.byte 0x4', '.long L%s_lsda_%x - .' % (tag, F)]
        o += ['.byte 0x%02x' % b for b in cfi] + ['.align 2', 'L%s_EF_%x:' % (tag, F)]
    o += ['.text']
    return o
