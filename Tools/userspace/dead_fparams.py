#!/usr/bin/env python3
"""dead_fparams.py STOCK_MACHO CORPUS_DIR [--apply]  - drop floating-point parameters of the decompiled corpus that are DEAD on entry in the stock binary (#352, class of #351).

Ghidra gives many functions up to 13 trailing `double` parameters (f1..f13: forwardedFloatArgN / unusedFloatArgN / fparam_N). gcc counts them as incoming stack-argument
words (an FPR argument also occupies the GPR/stack slots a call would use), so it may turn a call with stack arguments into a sibling call that stores them into the CALLER's
frame (#351: _glReadPixels_Exec). A parameter f_k is KEPT when, on some path from the function's entry, f_k is read before it is written:
  * directly by any non-call instruction,
  * by a call: `bl` to an in-corpus function whose own live-in set contains f_k (fixpoint over the corpus), or `bl` to an import / unknown target (every f1-f13),
  * by an indirect call/tail jump (bctrl/blrl/bctr): f_1..f_13 only when the function is `float-carrying` (see CARRY below), else none.
Only the trailing suffix above the highest kept parameter is dropped (an FPR parameter's register is its position among the FP parameters, so a middle one cannot go).
The dropped names become `double` locals at the top of the body (the body still passes them on as residue to callees, exactly the values the stock registers held: unknown).
CARRY (indirect calls): the public GL entry points forward their float arguments to the driver through ctx function pointers; whether a function really has float arguments follows from the
GL signature: the name (after removing _Exec/_Comp/_CompExec/_ListExec/_NoopExec and the ARB/EXT/NV/ATI/SGIS/APPLE/SGIX vendor suffix) ends in `f` or `d` (not `fv`/`dv`: those take pointers),
or is in GLFLOAT_NAMES. Non-GL helpers (_gle*, _gli*, _glg*, ...) with an indirect call keep everything (conservative).
Without --apply prints `NAME ENTRY n_fp kept dropped reason`."""
import sys, re, glob, os, struct, capstone
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
macho, cdir = sys.argv[1], sys.argv[2]; APPLY = '--apply' in sys.argv
# --- stock Mach-O loader (thin or fat; ppc slice)
d = open(macho, 'rb').read()
if struct.unpack('>I', d[:4])[0] == 0xcafebabe:
    for i in range(struct.unpack('>I', d[4:8])[0]):
        ct, cs, off, sz, al = struct.unpack('>5I', d[8+20*i:28+20*i])
        if ct == 18: d = d[off:off+sz]; break
ncmds = struct.unpack('>I', d[16:20])[0]; p = 28; segs = []; syms = {}
symoff = nsyms = stroff = 0
for _ in range(ncmds):
    cmd, cs_ = struct.unpack('>II', d[p:p+8])
    if cmd == 1: segs.append(struct.unpack('>4I', d[p+24:p+40]))
    elif cmd == 2: symoff, nsyms, stroff, _s = struct.unpack('>4I', d[p+8:p+24])
    p += cs_
for i in range(nsyms):
    sx, ty, se, ds, va = struct.unpack('>IBBhI', d[symoff+12*i:symoff+12*i+12])
    if va and not (ty & 0xe0) and (ty & 0x0e) == 0x0e: syms[va] = d[stroff+sx:d.index(b'\0', stroff+sx)].decode('latin1')
def fo(a):
    for vm, vs, o, fs in segs:
        if vm <= a < vm + vs: return o + a - vm
    return None
CS = capstone.Cs(capstone.CS_ARCH_PPC, capstone.CS_MODE_32 + capstone.CS_MODE_BIG_ENDIAN); CS.detail = False
# --- corpus functions
FUNCS = {}   # addr -> dict(name,size,file,hdr_start,hdr)
for f in sorted(glob.glob(cdir + '/part_*.c')):
    s = open(f, errors='replace').read()
    for m in re.finditer(r'(?m)^/\* (\S+) @ 0x([0-9a-f]+) \((\d+) bytes\) \*/\n((?:[^\n]*\n)*?)\{\n', s):
        FUNCS[int(m.group(2), 16)] = dict(name=m.group(1), size=int(m.group(3)), file=f, hdr=m.group(4))
RETF = {}
for _e, _f in FUNCS.items(): RETF[_e] = bool(re.match(r'\s*(?:double|float)\b', _f['hdr']))
def split_params(hdr):
    m = re.match(r'(?s)(.*?\b(\w+)\()(.*)\)\s*$', hdr.strip())
    if not m: return None
    body = m.group(3); out = []; depth = 0; cur = ''
    for ch in body:
        if ch == '(': depth += 1
        if ch == ')': depth -= 1
        if ch == ',' and depth == 0: out.append(cur); cur = ''
        else: cur += ch
    if cur.strip(): out.append(cur)
    return m.group(1), [x.strip() for x in out]
def fp_suffix(params):
    n = 0
    for x in reversed(params):
        if re.match(r'^(double|float)\s+\w+$', x): n += 1
        else: break
    return n
GLFLOAT = {'ClearColor','ClearDepth','DepthRange','Frustum','Ortho','PolygonOffset','PointSize','LineWidth','SampleCoverage','BlendColor','ClearAccum','AlphaFunc','PixelZoom','MapGrid1','MapGrid2','Map1','Map2','DepthBounds','MinSampleShading','FogCoord','Color','Normal','TexCoord','Index','EvalCoord','RasterPos','WindowPos','MultiTexCoord','SecondaryColor','Vertex','VertexAttrib','Rect','ProgramEnvParameter4','ProgramLocalParameter4','Uniform1','Uniform2','Uniform3','Uniform4','ProgramParameter4','Materialf','Light','LightModel','Fog','TexEnv','TexGen','TexParameter','PointParameter','PixelTransfer','PixelStore','Rotate','Scale','Translate','LoadMatrix','MultMatrix','CombinerParameter','FinalCombinerInput'}
def carry(name):
    m = re.match(r'_gl([A-Z]\w*?)(?:_(?:Exec|Comp|CompExec|ListExec|NoopExec))$', name)
    if not m: return True                      # helper: conservative
    b = re.sub(r'(ARB|EXT|NV|ATI|SGIS|SGIX|APPLE|IBM|MESA|HP)$', '', m.group(1))
    return bool(re.search(r'(?<![iv])[fd]$', b)) or b in GLFLOAT
INST = {}
CUR = [None, None]
def disasm(ent):
    f = FUNCS[ent]; o = fo(ent); return list(CS.disasm(d[o:o+f['size']], ent))
FR = re.compile(r'\bf(\d{1,2})\b')
DEFS = {}
def ext_effect(t):
    """(defs, uses) of a `bl` to an address outside the corpus functions: scan to the first blr; leaf with no FPR < f14 access = millicode (no effect); anything else: unknown"""
    o = fo(t)
    if o is None: return set(range(0, 14)), set(range(1, 14))
    for i in CS.disasm(d[o:o+400], t):
        op, a = i.mnemonic, i.op_str
        if op == 'blr': return set(), set()
        if op in ('bl', 'bla', 'bctr', 'bctrl', 'blrl') or (op.startswith('b') and op not in ('bdnzl',) and not op.startswith('bc') and op not in ('bne','beq','blt','bgt','ble','bge','bdnz','bnl','bng','bns','bso','bun','bnu')) : return set(range(0, 14)), set(range(1, 14))
        if any(int(x) < 14 for x in FR.findall(a)): return set(range(0, 14)), set(range(1, 14))
    return set(range(0, 14)), set(range(1, 14))
_ext = {}
def fdefuse(i, livein_of, name):
    """(defs, uses) over f0..f31 of one instruction; calls resolved via livein_of"""
    op, a = i.mnemonic, i.op_str; regs = [int(x) for x in FR.findall(a)]
    if op in ('bl', 'bla'):
        t = int(a, 0) if re.match(r'^(0x[0-9a-f]+|\d+)$', a) else None
        if t in FUNCS: return set(DEFS.get(t, range(0, 14))), set(livein_of(t))
        if t not in _ext: _ext[t] = ext_effect(t)
        return _ext[t]
    if op in ('bctrl', 'blrl'): return set(range(0, 14)), (set(range(1, 14)) if carry(name) else set())
    if op in ('bctr',): return set(), (set(range(1, 14)) if carry(name) else set())
    if op.startswith('b') and op not in ('blr',):
        m_ = re.search(r'(0x[0-9a-f]+)$', a)
        if m_ and CUR[0] is not None:
            t = int(m_.group(1), 16)
            if not (CUR[0] <= t < CUR[1]):                 # branch out of the function: tail call
                if t in FUNCS: return set(), set(livein_of(t))
                if t not in _ext: _ext[t] = ext_effect(t)
                return set(), set(_ext[t][1])
        return set(), set()
    if op == 'blr': return set(), ({1} if RETF.get(CUR[0]) else set())      # a function returning double/float returns f1: the incoming f1 flows out when nothing writes it
    if op == 'nop': return set(), set()
    if op.startswith('stf'): return set(), set(regs[:1])
    if op.startswith('lf'): return set(regs[:1]), set()
    if op.startswith('fc') or op.startswith('fcmp'): return set(), set(regs[-2:]) if len(regs) >= 2 else set(regs)
    if regs: return {regs[0]}, set(regs[1:])
    return set(), set()
def cfg(ins):
    idx = {i.address: k for k, i in enumerate(ins)}; succ = {}
    for k, i in enumerate(ins):
        op, a = i.mnemonic, i.op_str; nx = [k+1] if k+1 < len(ins) else []
        tg = None
        m = re.search(r'(0x[0-9a-f]+)$', a)
        if op in ('blr', 'bctr', 'bctrl_never') or op == 'blr': succ[k] = []; continue
        if op.startswith('b') and op not in ('bl', 'bla', 'bctrl', 'blrl', 'bctr', 'blr') and m:
            t = int(m.group(1), 16); tg = idx.get(t)
            if op in ('b', 'ba'): succ[k] = [tg] if tg is not None else []; continue
            succ[k] = ([tg] if tg is not None else []) + nx; continue
        if op in ('bctr',): succ[k] = []; continue
        succ[k] = nx
    return succ
LIVE = {}
def analyse(ent, livein_of):
    CUR[0], CUR[1] = ent, ent + FUNCS[ent]['size']
    ins = disasm(ent); name = FUNCS[ent]['name']; succ = cfg(ins); n = len(ins)
    du = [fdefuse(i, livein_of, name) for i in ins]
    liv = [set() for _ in range(n)]; ch = True
    while ch:
        ch = False
        for k in range(n - 1, -1, -1):
            out = set()
            for s in succ[k]: out |= liv[s]
            new = du[k][1] | (out - du[k][0])
            if new != liv[k]: liv[k] = new; ch = True
    return {r for r in liv[0] if 1 <= r <= 13} if n else set()
def body_defs(ent):
    CUR[0], CUR[1] = ent, ent + FUNCS[ent]['size']
    out = set(); name = FUNCS[ent]['name']
    for i in disasm(ent):
        op = i.mnemonic
        if op in ('bl', 'bla'):
            a = i.op_str; t = int(a, 0) if re.match(r'^(0x[0-9a-f]+|\d+)$', a) else None
            if t in FUNCS: out |= DEFS.get(t, set(range(0, 14)))
            else:
                if t not in _ext: _ext[t] = ext_effect(t)
                out |= _ext[t][0]
        elif op in ('bctrl', 'blrl'): out |= set(range(0, 14))
        else:
            df, _u = fdefuse(i, lambda t: set(), name) if not op.startswith('b') else (set(), set())
            out |= {r for r in df if r < 14}
    return out
for e in FUNCS: DEFS[e] = set()
for it in range(12):
    chg = 0
    for e in FUNCS:
        n_ = body_defs(e)
        if n_ != DEFS[e]: DEFS[e] = n_ | DEFS[e]; chg += 1
    if not chg: break
# fixpoint over the corpus (live-in sets only grow)
for e in FUNCS: LIVE[e] = set()
for it in range(12):
    chg = 0
    for e in FUNCS:
        new = analyse(e, lambda t: LIVE.get(t, set()))
        if new != LIVE[e]: LIVE[e] = new | LIVE[e]; chg += 1
    if not chg: break
rows = []
for e, f in sorted(FUNCS.items()):
    sp = split_params(f['hdr'].strip().split('\n')[0]) if '\n' in f['hdr'].strip() or True else None
    hdr1 = f['hdr'].strip().split('\n')[0]
    sp = split_params(hdr1)
    if not sp: continue
    pre, params = sp; k = fp_suffix(params)
    if k == 0: continue
    live = LIVE[e]; hi = max([r for r in live if r <= k], default=0)
    dropped = k - hi
    rows.append((f['name'], e, k, hi, dropped, 'carry' if carry(f['name']) else 'nocarry'))
    f['_k'] = k; f['_hi'] = hi; f['_params'] = params; f['_pre'] = pre
tot = len(rows); nd = sum(1 for r in rows if r[4]); print('# functions with FP params: %d; with droppable suffix: %d; params dropped: %d' % (tot, nd, sum(r[4] for r in rows)), file=sys.stderr)
if not APPLY:
    for r in rows: print('%s\t%x\t%d\t%d\t%d\t%s' % r)
    sys.exit(0)
# --- apply: rewrite definitions in the parts and the extern declarations in decls.h
drop = {}
for e, f in FUNCS.items():
    if f.get('_k') and f['_k'] > f['_hi']:
        names = [re.match(r'^(?:double|float)\s+(\w+)$', x).group(1) for x in f['_params'][len(f['_params']) - f['_k'] + f['_hi']:]]
        keep = f['_params'][:len(f['_params']) - f['_k'] + f['_hi']]
        drop[f['name']] = (f, keep, names, [x.split()[0] for x in f['_params'][len(f['_params']) - f['_k'] + f['_hi']:]], f['_params'][len(f['_params']) - f['_k'] + f['_hi']:])
byfile = {}
for nm, (f, keep, names, types, raw) in drop.items(): byfile.setdefault(f['file'], []).append(nm)
cnt = 0
for fn, nms in byfile.items():
    s = open(fn, errors='replace').read()
    for nm in nms:
        f, keep, names, types, raw = drop[nm]
        old = f['hdr'].strip().split('\n')[0]
        new = f['_pre'] + ','.join(keep) + ')'
        i = s.find('\n' + old + '\n{\n')
        if i < 0: print('NOT FOUND', nm, file=sys.stderr); continue
        bodystart = i + len(old) + 4; bodyend = s.find('\n}\n', bodystart); body = s[bodystart:bodyend if bodyend > 0 else len(s)]
        keepraw = [r for r in raw if not re.search(r'(?m)^\s*(?:(?:unsigned|signed|const|volatile|static)\s+)*(?:double|float|int|uint|char|short|long|byte|ushort|ulong|bool|undefined\d?|longlong|ulonglong|u?int\d+_t)\s+\**' + re.escape(r.split()[-1]) + r'\s*(?:;|=|\[|,)', body)]   # a local of that name already exists (name collision)
        decl = ''.join('  %s;\n' % r for r in keepraw)       # one declaration per line, like the corpus (the link stage's duplicate-declaration cleanup parses line by line)
        s = s[:i+1] + new + '\n{\n' + decl + s[bodystart:]; cnt += 1
    open(fn, 'w').write(s)
dh = open(cdir + '/decls.h', errors='replace').read(); nh = 0
for nm, (f, keep, names, types, raw) in drop.items():
    def rep(m):
        global nh
        ps = [x.strip() for x in m.group(2).split(',')]
        k = f['_k'] - f['_hi']
        if len(ps) < k or not all(re.match(r'^(double|float)\s+\w+$', x) for x in ps[len(ps)-k:]): return m.group(0)
        nh += 1; return m.group(1) + ','.join(ps[:len(ps)-k]) + ');'
    dh = re.sub(r'(?m)^(extern \w[\w \*]*?\b' + re.escape(nm) + r'\()([^)\n]*)\);', rep, dh)
open(cdir + '/decls.h', 'w').write(dh)
# direct calls: a prototyped call passes the dropped arguments no more -> truncate every call `NAME(args)` of a changed function to its new arity
def split_call_args(t, i):
    """t[i] is just after '(' ; returns (list of (start,end) arg spans, index of the matching ')')"""
    depth = 0; spans = []; st = i; j = i; q = None
    while j < len(t):
        ch = t[j]
        if q:
            if ch == '\\': j += 1
            elif ch == q: q = None
        elif ch in '"\'': q = ch
        elif ch in '([{': depth += 1
        elif ch in ')]}':
            if depth == 0:
                if t[st:j].strip(): spans.append((st, j))
                return spans, j
            depth -= 1
        elif ch == ',' and depth == 0: spans.append((st, j)); st = j + 1
        j += 1
    return None, None
ncall = 0
names_re = {nm: re.compile(r'(?<![\w>.])' + re.escape(nm) + r'(?:\)\s*)?\(') for nm in drop}   # NAME( and the unprototyped cast form ((T (*)())NAME)(
for fn in sorted(glob.glob(cdir + '/part_*.c')) + [cdir + '/decls.h'] + sorted(glob.glob(cdir + '/hand/part_*.c')):
    t = open(fn, errors='replace').read(); orig = t
    for nm, (f, keep, names, types, raw) in drop.items():
        nk = len(keep); pos = 0; out = []; last = 0
        for m in names_re[nm].finditer(t):
            spans, close = split_call_args(t, m.end())
            if spans is None or len(spans) <= nk: continue
            if any(re.match(r'\s*(double|float|int|void|undefined\w*|uint|char|short|long|unsigned)\b[^()]*$', t[a:b]) for a, b in spans[:1]) and fn.endswith('decls.h'): continue
            out.append((spans[nk-1][1] if nk else m.end(), close)); ncall += 1
        if out:
            res = []; last = 0
            for a, b in out:
                res.append(t[last:a]); last = b
            res.append(t[last:]); t = ''.join(res)
    if t != orig: open(fn, 'w').write(t)
print('definitions rewritten: %d, extern decls rewritten: %d, call sites truncated: %d' % (cnt, nh, ncall))
