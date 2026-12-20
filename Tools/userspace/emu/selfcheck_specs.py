#!/usr/bin/env python3
"""selfcheck_specs.py SPEC_DIR CMDS_TSV STOCK_MACHO [--out FILE] (fork F, Dec 18): re-run each generated fnfuzz spec the way the HARNESS would, in unicorn on the stock image, before G5 time is spent.
Harness semantics modelled: graph spec nodes are built FRESH per `ptr` reference (no aliasing unless the spec says so), zero-filled; `fnq` fields / args become callback addresses that return the value;
FNFUZZ_STUBFN items stub the named internal function (by ADDRESS, every call site, the Nth-call schedule honoured); FNFUZZ_FAULT items force the Nth call of an import; every other import returns 0;
every other internal callee is EXECUTED natively; unmapped accesses FAULT (the real run would SIGSEGV).  Verdict per row: SELF-HIT (target block executed) / SELF-MISS(why).
Unsupported spec constructs -> SELF-UNSUPPORTED(what).  A SELF-MISS means the spec as written would not reach the block in the harness (aliasing lost, wild pointer, un-stubbed callee...)."""
import sys, os, re
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import solve_reach as sr
ARENA = sr.ARENA_LO

GCALLS = {}
def parse_spec(path):
    GCALLS[path] = []
    types = {}; cur = None; func = None; args = {}; gsets = []; ok = True; bad = []
    for l in open(path):
        l = l.rstrip('\n')
        if not l.strip() or l.startswith('#'): continue
        t = l.split()
        if t[0] == 'type': cur = t[1]; types[cur] = dict(size=int(t[2], 0), fields=[], share=(len(t) > 3 and t[3] == 'share'), inst=None); func = None
        elif t[0] == 'func': func = t[1]; cur = None
        elif t[0] == 'gset': gsets.append((t[1], ('&', t[2][1:], int(t[3], 0) if len(t) > 3 else 0) if t[2].startswith('&') else int(t[2], 0)))
        elif l.startswith('  ') and cur: types[cur]['fields'].append(t)
        elif l.startswith('  ') and func and t[0] == 'arg':
            args[int(t[1])] = t[2:]
        elif l.startswith('  ') and func and t[0] == 'gcall': GCALLS[path].append(t[1:])   # gcall @CELL FUNC arg..: prelude call of a real image function (cov13+)
        elif l.startswith('  ') and func and t[0] in ('gptr', 'gwatchp', 'gwatch'): pass   # observation-only directives (watch cells): no effect on reachability
        else: bad.append(l[:40])
    return types, args, gsets, bad

def run(spec, cmd, img, entry, target, datafile):
    from unicorn import Uc, UC_ARCH_PPC, UC_MODE_PPC32, UC_MODE_BIG_ENDIAN, UC_HOOK_CODE, UC_HOOK_MEM_READ_UNMAPPED, UC_HOOK_MEM_WRITE_UNMAPPED
    import unicorn.ppc_const as pc_
    types, args, gsets, bad = parse_spec(spec)
    if bad: return 'SELF-UNSUPPORTED(%s)' % ';'.join(bad[:2])
    uc = Uc(UC_ARCH_PPC, UC_MODE_PPC32 + UC_MODE_BIG_ENDIAN)
    for vm, vs, fo, fs, _n in img.segs:
        if vs == 0: continue
        lo = vm & ~0xfff; hi = (vm + vs + 0xfff) & ~0xfff
        try: uc.mem_map(lo, hi - lo)
        except Exception: pass
        uc.mem_write(vm, img.d[fo:fo+min(fs, vs)])
    land = {}
    m_l = re.search(r'FNFUZZ_LAND=(\S+)', cmd)
    if m_l:
        for it_ in m_l.group(1).split(','):
            q_ = it_.split(':'); land[int(q_[0], 16)] = [int(q_[0], 16), int(q_[2], 16), 0, int(q_[4]) if len(q_) > 4 else 1, False]
    m_e = re.search(r'FNFUZZ_ENDON=(\S+)', cmd); endon = set(m_e.group(1).split(',')) if m_e else set()
    endat = set(int(x.split('=')[0], 16) for x in (re.search(r'FNFUZZ_ENDAT=(\S+)', cmd).group(1).split(',') if re.search(r'FNFUZZ_ENDAT=(\S+)', cmd) else []))
    heap = [ARENA + 0x80000]; native_heap = (not re.search(r'solver_run\w*\.sh \S+ imp ', cmd)) or 'FNFUZZ_GCALL_REALHEAP=1' in cmd
    uc.mem_map(ARENA, 0x100000); uc.mem_map(sr.STACK_TOP - 0x10000, 0x20000); uc.mem_map(0xe0000000, 0x1000)
    uc.mem_write(sr.STACK_TOP - 0x10000, (os.urandom(0x10000) if os.environ.get('SC_FILL') == 'rand' else bytes([int(os.environ.get('SC_FILL', '5a'), 16)]) * 0x10000))
    nxt = [ARENA]; fnq = {}                                     # idx -> value list
    def alloc(n):
        a = nxt[0]; nxt[0] = (a + max(n, 0x40) + 0x3f) & ~0x3f; return a
    def w32(a, v): uc.mem_write(a, (v & 0xffffffff).to_bytes(4, 'big'))
    def build(tname, depth=0):
        ty = types[tname]
        if ty['share'] and ty['inst']: return ty['inst']
        a = alloc(ty['size'])
        if ty['share']: ty['inst'] = a
        if depth > int(os.environ.get('SC_GDEPTH', '6')): return a       # fnfuzz.c gb_build: a node deeper than FNFUZZ_GDEPTH (default 6) stays zero-filled (a share instance is registered before this check)
        for f in ty['fields']:
            off = int(f[1], 0)
            if f[0] == 'set': w32(a + off, int(f[2], 0))
            elif f[0] == 'self': w32(a + off, a + int(f[2], 0))
            elif f[0] == 'padd': w32(a + off, int.from_bytes(uc.mem_read(a + int(f[2], 0), 4), 'big') + int(f[3], 0))
            elif f[0] == 'ptr':
                if depth > 6: return a
                w32(a + off, build(f[2], depth + 1) + (int(f[4], 0) if len(f) > 4 else 0))
            elif f[0] == 'istr':
                uc.mem_write(a + off, f[2].split('|')[0].encode() + b'\0')
            elif f[0] == 'str':
                tx = f[2].split('|')[0].replace('\\r', '\r').replace('\\n', '\n').encode() + b'\0'; sa = alloc(len(tx)); uc.mem_write(sa, tx); w32(a + off, sa)
            elif f[0] in ('u8', 'u16', 'u32'):
                v_ = int(f[2], 0); uc.mem_write(a + off, v_.to_bytes({'u8': 1, 'u16': 2, 'u32': 4}[f[0]], 'big'))
            elif f[0] == 'fnqp':
                fnq[int(f[2])] = [build(f[3], depth + 1)]; w32(a + off, 0xe0000000 + 0x10 * int(f[2]))   # eager, as fnfuzz.c: gs_qv[idx] = gb_build(TYPE, depth+1) at build time
            elif f[0] == 'fnq': fnq[int(f[2])] = [int(x, 0) for x in f[3:]]; w32(a + off, 0xe0000000 + 0x10 * int(f[2]))
            elif f[0] == 'fnaddr':
                tab_ = {}
                for lf_ in os.environ.get('SC_LEDGERS', '').split(','):
                    if lf_ and os.path.exists(lf_):
                        for l_ in open(lf_):
                            q_ = l_.rstrip('\n').split('\t')
                            if len(q_) > 2 and not q_[0].startswith('#'):
                                try: tab_.setdefault(q_[1], int(q_[2], 16))
                                except ValueError: pass
                if f[2] not in tab_: raise ValueError('fnaddr %s not in SC_LEDGERS' % f[2])
                w32(a + off, (tab_[f[2]] + (int(f[3], 0) if len(f) > 3 else 0)) & 0xffffffff)   # cov14 fnaddr: the stock address of ledger row NAME
            else: raise ValueError('field ' + f[0])
        return a
    regs = {k: 0x12345679 for k in range(3, 11)}      # an argument the spec does not set is a harness-random value: use a nonzero stand-in so a model that needs 0 but does not say so is caught
    try:
        for k, a in sorted(args.items()):
            if k >= 8:
                v8 = (build(a[1]) + (int(a[3], 0) if len(a) > 3 else 0)) if a[0] == 'ptr' else int(a[1], 0)
                uc.mem_write(sr.STACK_TOP + 0x38 + 4 * (k - 8), (v8 & 0xffffffff).to_bytes(4, 'big')); continue
            if a[0] == 'rel' and a[2] == 'val': regs[3 + k] = (regs[3 + int(a[1])] + int(a[3], 0)) & 0xffffffff   # arg N rel M val D: value of argument M plus D (earlier line)
            elif a[0] == 'ptr': regs[3 + k] = build(a[1]) + (int(a[3], 0) if len(a) > 3 else 0)
            elif a[0] == 'pick': regs[3 + k] = int(a[1], 0)
            elif a[0] == 'str':
                txt = ' '.join(a[1:]).strip('"').encode().decode('unicode_escape').encode() + b'\0'; sa = alloc(len(txt) + 1); uc.mem_write(sa, txt); regs[3 + k] = sa
            elif a[0] == 'cell': pass      # resolved after the gcall prelude
            elif a[0] == 'fnq': fnq[int(a[1])] = [int(x, 0) for x in a[2:]]; regs[3 + k] = 0xe0000000 + 0x10 * int(a[1])
            else: return 'SELF-UNSUPPORTED(arg %s)' % a[0]
    except ValueError as e: return 'SELF-UNSUPPORTED(%s)' % e
    if gsets:
        dm = {}
        if datafile and os.path.exists(datafile):
            for l in open(datafile):
                q = l.split()
                if len(q) == 3: dm[q[0]] = int(q[1], 16)
        for nme, v in gsets:
            if nme in dm: w32(dm[nme], (build(v[1]) + v[2]) if isinstance(v, tuple) else v)
    if os.environ.get('SC_BINDCTYPE'):      # emulator only: the dyld-bound external ctype/rune table slot (a7b7c0a8) -> a table whose isalpha/isalnum flags (0x500 at +0x34+4c) are set for letters, digits, '_'
        try:
            tb_ = 0x3ff00000; uc.mem_map(tb_, 0x2000)
            for c_ in range(128):
                if chr(c_).isalnum() or chr(c_) == '_': uc.mem_write(tb_ + 0x34 + 4 * c_, (0x500).to_bytes(4, 'big'))
            w32(0xa7b7c0a8, tb_)
        except Exception as e_: sys.stderr.write('BINDCTYPE %s\n' % e_)
    stubout = {}
    stub = {}                                                   # entry address -> schedule [(n,val)]
    m = re.search(r'FNFUZZ_STUBFN=(\S+)', cmd)
    if m:
        for it in m.group(1).split(','):
            outs_ = it.split('/')[1:]; it = it.split('/')[0]
            mm = re.match(r'([0-9a-f]+)=([0-9a-f]+):(?:(\d+):)?(0x[0-9a-f]+|\d+|\*\w+)$', it)
            if not mm: return 'SELF-UNSUPPORTED(stubfn item %s)' % it
            stub.setdefault(int(mm.group(1), 16), []).append((int(mm.group(3) or 0), mm.group(4) if mm.group(4)[0]=='*' else int(mm.group(4), 0)))
            for o_ in outs_: stubout.setdefault((int(mm.group(1), 16), int(mm.group(3) or 0)), []).append(o_)
    faults = {}; faultout = {}
    m = re.search(r"FNFUZZ_FAULT='([^']*)'", cmd)
    if m:
        for it in m.group(1).split(','):
            nm_, n_, v_ = it.rsplit(':', 2); fo_ = v_.split('/')[1:]; v_ = v_.split('/')[0]; faultout.setdefault(('_' + nm_ if not nm_.startswith('_') else nm_, int(n_)), []).extend(fo_); faults.setdefault('_' + nm_ if not nm_.startswith('_') else nm_, []).append((int(n_), v_ if v_[0]=='*' else int(v_, 16)))
    mp_ = re.search(r'FNFUZZ_STACKPOKE=(\S+)', cmd)
    if mp_:
        for it in mp_.group(1).split(','):
            o_, b_ = it.split(':')
            ms_ = re.match(r'arg(\d+)([+-]0x[0-9a-f]+)-sp$', b_)
            if ms_: uc.mem_write(sr.STACK_TOP + int(o_, 16), ((regs[3 + int(ms_.group(1))] + int(ms_.group(2), 16) - sr.STACK_TOP) & 0xffffffff).to_bytes(4, 'big'))
            else: uc.mem_write(sr.STACK_TOP + int(o_, 16), bytes([int(b_, 16)]))
    imps = sr.import_stubs(img); defs_ = {}
    for a_, n_ in img.syms.items(): defs_.setdefault(n_, a_)
    cnt = {}; st = dict(hit=False, why='returned without reaching the block', n=0)
    def hook(u, addr, size, ud):
        st['n'] += 1
        if os.environ.get('SC_TRACE'): sys.stderr.write('%x\n' % addr)
        if addr == target:
            st['hit'] = True
            if not os.environ.get('SC_FULL'): u.emu_stop(); return
        if os.environ.get('SC_COVER'): st.setdefault('seen', set()).add(addr)
        if addr == 0xdead0000: st['returned'] = True; u.emu_stop(); return
        if st['n'] > int(os.environ.get('SC_MAXINS', '300000')): st['why'] = 'instruction budget'; u.emu_stop(); return
        if addr in land and not land[addr][4]:   # FNFUZZ_LAND (cov16): one-shot forced landing at the call instruction: r3 = zeroed exception node, r4 = SEL, PC = the pad; the call is not executed
            land[addr][4] = True; ex_ = alloc(0x40); u.reg_write(pc_.UC_PPC_REG_3, ex_); u.reg_write(pc_.UC_PPC_REG_4, land[addr][3] & 0xffffffff); u.reg_write(pc_.UC_PPC_REG_PC, land[addr][1]); st['landed'] = True; return
        if addr in imps and imps[addr] in endon: st['returned'] = True; u.emu_stop(); return   # FNFUZZ_ENDON: entering this import is the terminal event
        if addr in endat: st['returned'] = True; u.emu_stop(); return          # FNFUZZ_ENDAT: entering this function (stock address) is the terminal event: the call is recorded and the trial ends as a normal return (fnfuzz cov11)
        val = None
        if addr in stub:
            cnt[addr] = cnt.get(addr, 0) + 1; sch = stub[addr]; val = sch[-1][1]
            for n, v in sch:
                if n == cnt[addr] or n == 0: val = v
            if any(n for n, _ in sch):
                val = next((v for n, v in sch if n == cnt[addr]), sch[-1][1])
        elif addr in imps and imps[addr] in defs_:                    # a function DEFINED in this image behind a bind stub: the harness executes it natively unless STUBFN'd at its definition
            da_ = defs_[imps[addr]]
            if da_ in stub:
                cnt[da_] = cnt.get(da_, 0) + 1; sch = stub[da_]; val = next((v for n, v in sch if n == cnt[da_]), sch[-1][1])
                for o_ in stubout.get((da_, cnt[da_]), []) + stubout.get((da_, 0), []):
                    mo_ = re.match(r'r(\d+)\+0x([0-9a-f]+)=0x([0-9a-f]+)$', o_); u.mem_write((u.reg_read(getattr(pc_, 'UC_PPC_REG_%s' % mo_.group(1))) + int(mo_.group(2), 16)) & 0xffffffff, bytes.fromhex(mo_.group(3)))
            else: u.reg_write(pc_.UC_PPC_REG_PC, da_); return
        elif addr in imps:
            nm = imps[addr]; cnt[addr] = cnt.get(addr, 0) + 1; val = 0
            if native_heap and nm.lstrip('_') in ('malloc', 'calloc', 'realloc', 'free') and not faults.get(nm, faults.get('_' + nm.lstrip('_'))):      # ctx/rz rows: libc malloc is the real one (imp rows interpose it and return 0 unless FNFUZZ_FAULT forces a value)
                b_ = nm.lstrip('_'); rr = [u.reg_read(getattr(pc_, 'UC_PPC_REG_%d' % k)) for k in (3, 4)]
                if b_ == 'free': val = 0
                else:
                    n_ = rr[0] * rr[1] if b_ == 'calloc' else (rr[1] if b_ == 'realloc' else rr[0])
                    p_ = heap[0]; heap[0] = (p_ + max(n_, 16) + 15) & ~15
                    if b_ == 'realloc' and rr[0] and n_: u.mem_write(p_, bytes(u.mem_read(rr[0], min(n_, 0x2000))))
                    val = p_
            if nm.lstrip('_') in ('strtol', 'strtoul'):          # libc strtol(str, endptr, base) modelled for the prediction (emulator only)
                try:
                    r_ = [u.reg_read(getattr(pc_, 'UC_PPC_REG_%d' % k)) for k in (3, 4, 5)]; o_ = bytearray(); p_ = r_[0]
                    while len(o_) < 0x100:
                        c_ = bytes(u.mem_read(p_ + len(o_), 1))[0]
                        if c_ == 0: break
                        o_.append(c_)
                    tx_ = o_.decode('latin1'); import re as re_
                    m_ = re_.match(r'\s*([+-]?)(0[xX][0-9a-fA-F]+|[0-9]+)', tx_) if r_[2] in (0, 10, 16) else None
                    if m_:
                        v_ = int(m_.group(2), 16 if m_.group(2)[:2].lower() == '0x' else (8 if (m_.group(2)[0] == '0' and len(m_.group(2)) > 1 and r_[2] == 0) else 10)); v_ = -v_ if m_.group(1) == '-' else v_
                        val = v_ & 0xffffffff; end_ = p_ + m_.end()
                    else: val = 0; end_ = p_
                    if r_[1]: u.mem_write(r_[1], end_.to_bytes(4, 'big'))
                except Exception as e_: st['why'] = 'FAULT native strtol: %s' % e_; u.emu_stop(); return
            if nm.lstrip('_') in ('strlen', 'strncpy', 'strcpy', 'strcmp', 'memcmp', 'strncmp'):          # libc string functions run natively in the harness (rz/ctx rows); modelled for the D15 documented-behaviour checks
                try:
                    b_ = nm.lstrip('_'); r_ = [u.reg_read(getattr(pc_, 'UC_PPC_REG_%d' % k)) for k in (3, 4, 5)]
                    def cs_(p, lim=0x1000):
                        o = bytearray()
                        while len(o) < lim:
                            c = bytes(u.mem_read(p + len(o), 1))[0]
                            if c == 0: break
                            o.append(c)
                        return bytes(o)
                    if b_ == 'strlen': val = len(cs_(r_[0]))
                    elif b_ in ('strncpy', 'strcpy'):
                        src = cs_(r_[1]) + b'\0'; n_ = len(src) if b_ == 'strcpy' else r_[2]
                        u.mem_write(r_[0], (src + bytes(max(0, n_ - len(src))))[:n_]); val = r_[0]
                    elif b_ in ('strcmp', 'strncmp'):
                        a1, a2 = cs_(r_[0]), cs_(r_[1])
                        if b_ == 'strncmp': a1, a2 = a1[:r_[2]], a2[:r_[2]]
                        val = (a1 > a2) - (a1 < a2) & 0xffffffff
                    else:
                        a1, a2 = bytes(u.mem_read(r_[0], r_[2])), bytes(u.mem_read(r_[1], r_[2])); val = ((a1 > a2) - (a1 < a2)) & 0xffffffff
                except Exception as e_: st['why'] = 'FAULT native %s: %s' % (nm, e_); u.emu_stop(); return
            if nm.lstrip('_') in ('memset', 'bzero', 'memcpy', 'memmove'):       # libc runs natively in the harness (only malloc & co. are interposed)
                try:
                    r3_, r4_, r5_ = (u.reg_read(getattr(pc_, 'UC_PPC_REG_%d' % k)) for k in (3, 4, 5))
                    n__ = r4_ if nm.lstrip('_') == 'bzero' else r5_
                    if n__ > 0x10000: raise ValueError('range 0x%x' % n__)
                    if nm.lstrip('_') == 'bzero': u.mem_write(r3_, bytes(r4_)) if r4_ else None
                    elif r5_: u.mem_write(r3_, (bytes([r4_ & 0xff]) * r5_) if 'set' in nm else bytes(u.mem_read(r4_, r5_)))
                    val = r3_
                except Exception as e_: st['why'] = 'FAULT native %s(r3=%x r4=%x r5=%x): %s' % (nm, r3_, r4_, r5_, e_); u.emu_stop(); return
            for o_ in faultout.get((nm, cnt[addr]), []) + faultout.get((nm, 0), []):
                mo_ = re.match(r'r(\d+)\+0x([0-9a-f]+)=0x([0-9a-f]+)$', o_); u.mem_write((u.reg_read(getattr(pc_, 'UC_PPC_REG_%s' % mo_.group(1))) + int(mo_.group(2), 16)) & 0xffffffff, bytes.fromhex(mo_.group(3)))
            for n, v in faults.get(nm, faults.get('_' + nm.lstrip('_'), [])):
                if n == 0 or n == cnt[addr]: val = v
        elif 0xe0000000 <= addr < 0xe0000100 and addr % 16 == 0:
            q = fnq.get((addr - 0xe0000000) // 16, [0]); val = q[0]
        if addr in stub:
            for o_ in stubout.get((addr, cnt[addr]), []) + stubout.get((addr, 0), []):
                mo_ = re.match(r'r(\d+)\+0x([0-9a-f]+)=0x([0-9a-f]+)$', o_); u.mem_write((u.reg_read(getattr(pc_, 'UC_PPC_REG_%s' % mo_.group(1))) + int(mo_.group(2), 16)) & 0xffffffff, bytes.fromhex(mo_.group(3)))
        if isinstance(val, str): val = build(val[1:])
        if val is not None: u.reg_write(pc_.UC_PPC_REG_3, val); u.reg_write(pc_.UC_PPC_REG_PC, u.reg_read(pc_.UC_PPC_REG_LR))
    def unm(u, access, address, size, value, ud):
        if os.environ.get('SC_ZEROPAGE') and address < 0x10000:       # emulator-only: dyld-bound global slots read as 0 here; a null-page read yields zeros (real runs bind the slot)
            try: u.mem_map(address & ~0xfff, 0x1000); return True
            except Exception: return False
        return False
    uc.hook_add(UC_HOOK_CODE, hook); uc.hook_add(UC_HOOK_MEM_READ_UNMAPPED | UC_HOOK_MEM_WRITE_UNMAPPED, unm)
    if os.environ.get('SC_PCDUMP'):          # emulator diagnostics: SC_PCDUMP=hexpc[,hexpc..] prints r0..r31 the first 3 times each pc executes
        pcs_ = {int(x, 16): 0 for x in os.environ['SC_PCDUMP'].split(',')}
        def pcd(uc_, addr, size, ud):
            if addr in pcs_ and pcs_[addr] < 3:
                pcs_[addr] += 1; sys.stderr.write('PC %x %s\n' % (addr, ' '.join('r%d=%x' % (k, uc_.reg_read(getattr(pc_, 'UC_PPC_REG_%d' % k))) for k in (0, 2, 3, 9, 10, 13, 17, 18, 19, 20, 21, 25, 30))))
        uc.hook_add(UC_HOOK_CODE, pcd)
    if os.environ.get('SC_STACKREAD'):
        from unicorn import UC_HOOK_MEM_READ, UC_HOOK_MEM_WRITE
        wr_ = set(); first = []; allread = set()
        def mw(u, acc, a, sz, val, ud):
            for i in range(sz): wr_.add(a + i)
        def mr(u, acc, a, sz, val, ud):
            if sr.STACK_TOP - 0x400 <= a < sr.STACK_TOP + 0x400 and not first and any((a + i) not in wr_ for i in range(sz)):
                first.append((u.reg_read(pc_.UC_PPC_REG_PC), a - sr.STACK_TOP, sz))
            if sr.STACK_TOP - 0x400 <= a < sr.STACK_TOP + 0x400:
                for i in range(sz):
                    if (a + i) not in wr_: allread.add(a + i - sr.STACK_TOP)
        uc.hook_add(UC_HOOK_MEM_WRITE, mw); uc.hook_add(UC_HOOK_MEM_READ, mr); st['first'] = first; st['allread'] = allread
    for k, v in regs.items(): uc.reg_write(getattr(pc_, 'UC_PPC_REG_%d' % k), v)
    try: uc.reg_write(pc_.UC_PPC_REG_MSR, uc.reg_read(pc_.UC_PPC_REG_MSR) | 0x2000)      # FP available (lfs/stfs would raise an exception in the emulator otherwise)
    except Exception: pass
    uc.reg_write(pc_.UC_PPC_REG_1, sr.STACK_TOP); uc.reg_write(pc_.UC_PPC_REG_LR, 0xdead0000)
    gcells = {}
    if GCALLS.get(spec):
        tab_ = {}
        for lf_ in os.environ.get('SC_LEDGERS', '').split(','):
            if lf_ and os.path.exists(lf_):
                for l_ in open(lf_):
                    q_ = l_.rstrip('\n').split('\t')
                    if len(q_) > 2 and not q_[0].startswith('#'):
                        try: tab_.setdefault(q_[1], int(q_[2], 16))
                        except ValueError: pass
        for gc in GCALLS[spec]:
            cell, fn = gc[0], gc[1]
            if fn not in tab_: return 'SELF-UNSUPPORTED(gcall %s not in SC_LEDGERS)' % fn
            av = []
            for t in gc[2:]:
                if t.startswith('s:'):
                    alts = t[2:].split('|'); tx = alts[0].replace('~', ' ').replace('^', '\n').replace('%', '#').encode() + b'\0'; sa = alloc(len(tx)); uc.mem_write(sa, tx); av.append(sa)
                elif t[0] == '@': av.append(gcells.get(t, 0))
                else: av.append(int(t, 0))
            for k, v in enumerate(av[:8]): uc.reg_write(getattr(pc_, 'UC_PPC_REG_%d' % (3 + k)), v & 0xffffffff)
            uc.reg_write(pc_.UC_PPC_REG_1, sr.STACK_TOP); uc.reg_write(pc_.UC_PPC_REG_LR, 0xdead0000); st['returned'] = False; n0 = st['n']
            try: uc.emu_start(tab_[fn], 0xdead0000, count=int(os.environ.get('SC_MAXINS', '300000')) + 100000)
            except Exception as e:
                return 'SELF-MISS(gcall %s FAULT %s at %x)' % (fn, str(e)[:30], uc.reg_read(pc_.UC_PPC_REG_PC))
            if not st['returned'] and uc.reg_read(pc_.UC_PPC_REG_PC) != 0xdead0000: return 'SELF-MISS(gcall %s did not return: %s pc=%x)' % (fn, st['why'], uc.reg_read(pc_.UC_PPC_REG_PC))
            gcells[cell] = uc.reg_read(pc_.UC_PPC_REG_3); st['n'] = 0; st['returned'] = False; st.pop('seen', None)
        for k, a in sorted(args.items()):
            if a[0] == 'cell' and k < 8: regs[3 + k] = (gcells.get(a[1], 0) + (int(a[2], 0) if len(a) > 2 else 0)) & 0xffffffff
        for k, v in regs.items(): uc.reg_write(getattr(pc_, 'UC_PPC_REG_%d' % k), v)
        uc.reg_write(pc_.UC_PPC_REG_1, sr.STACK_TOP); uc.reg_write(pc_.UC_PPC_REG_LR, 0xdead0000)
    if os.environ.get('SC_PRE'):      # emulator only: run the no-argument functions SC_PRE=hexaddr[,hexaddr] (e.g. the image's static initialiser) before the entry; their coverage/instruction count is discarded
        for pre_ in os.environ['SC_PRE'].split(','):
            uc.reg_write(pc_.UC_PPC_REG_1, sr.STACK_TOP); uc.reg_write(pc_.UC_PPC_REG_LR, 0xdead0000); st['returned'] = False
            try: uc.emu_start(int(pre_, 16), 0xdead0000, count=3000000)
            except Exception as e: return 'SELF-MISS(SC_PRE %s FAULT %s at %x)' % (pre_, str(e)[:30], uc.reg_read(pc_.UC_PPC_REG_PC))
            st['n'] = 0; st['returned'] = False; st.pop('seen', None)
        for k, v in regs.items(): uc.reg_write(getattr(pc_, 'UC_PPC_REG_%d' % k), v)
        uc.reg_write(pc_.UC_PPC_REG_1, sr.STACK_TOP); uc.reg_write(pc_.UC_PPC_REG_LR, 0xdead0000)
    try:
        uc.emu_start(entry, 0xdead0000, count=int(os.environ.get('SC_MAXINS', '300000')) + 100000)
        if uc.reg_read(pc_.UC_PPC_REG_PC) == 0xdead0000: st['returned'] = True
    except Exception as e:
        if not st['hit']: st['why'] = 'FAULT %s at %x' % (str(e)[:30], uc.reg_read(pc_.UC_PPC_REG_PC))
        elif os.environ.get('SC_FULL'): sys.stderr.write('FAULT-AFTER-HIT %s at %x (r3=%x)\n' % (str(e)[:30], uc.reg_read(pc_.UC_PPC_REG_PC), uc.reg_read(pc_.UC_PPC_REG_3)))
    if st.get('allread') is not None: sys.stderr.write('UNWRITTEN-READS %s %s\n' % (spec.split('/')[-1], ' '.join('%x' % o if o >= 0 else '-%x' % -o for o in sorted(st['allread']))))
    if st.get('first') is not None: sys.stderr.write('STACKREAD %s %s\n' % (spec.split('/')[-1], ('pc=%x off=%+#x size=%d' % st['first'][0]) if st['first'] else 'none'))
    if os.environ.get('SC_COVER'): sys.stderr.write('COVER %s returned=%s why=%s %s\n' % (spec.split('/')[-1], bool(st.get('returned')), st['why'].replace(' ', '_') if not st.get('returned') else '-', ' '.join('%x' % a for a in sorted(st.get('seen', ())) if a != 0xdead0000)))
    if os.environ.get('SC_OUTDUMP'):
        try:
            mem_ = bytes(uc.mem_read(ARENA, 0x80000)); i_ = 0; mk = int(os.environ['SC_OUTDUMP'], 16).to_bytes(4, 'big')
            while True:
                i_ = mem_.find(mk, i_)
                if i_ < 0: sys.stderr.write('OUT %s marker-not-found\n' % spec.split('/')[-1]); break
                if i_ % 4 == 0:
                    w_ = [int.from_bytes(mem_[i_ + 4*k:i_ + 4*k + 4], 'big') for k in range(4)]; sb = mem_[i_ + 0x10:i_ + 0x50].split(b'\0')[0]
                    sys.stderr.write('OUT %s r3=%x len=%x size=%x type=%x str=%r\n' % (spec.split('/')[-1], uc.reg_read(pc_.UC_PPC_REG_3), w_[1], w_[2], w_[3], sb)); break
                i_ += 1
        except Exception as e_: sys.stderr.write('OUT error %s\n' % e_)
    if os.environ.get('SC_FULL'): sys.stderr.write('FULL %s hit=%s why=%s n=%d\n' % (spec.split('/')[-1], st['hit'], st['why'], st['n']))
    if os.environ.get('SC_R3'):
        try: sys.stderr.write('R3 %x RET=%s %s\n' % (uc.reg_read(pc_.UC_PPC_REG_3), bool(st.get('returned')), ' '.join('%s=%s' % (k, bytes(uc.mem_read(v, 0x20)).hex()) for k, v in sorted(gcells.items()) if ARENA <= v < ARENA + 0xff000)))
        except Exception as e_: sys.stderr.write('R3 error %s\n' % e_)
    return 'SELF-HIT' if st['hit'] else 'SELF-MISS(%s)' % st['why']

def main():
    a = sys.argv[1:]; D, cmds, stockp = a[:3]; out = a[a.index('--out') + 1] if '--out' in a else None
    img = sr.Image(stockp); res = []
    for l in open(cmds):
        p = l.rstrip('\n').split('\t')
        if len(p) < 5 or 'NOT-FORCEABLE' in (p[5] if len(p) > 5 else ''): continue
        m = re.search(r'solver_run\w*\.sh \S+ \S+ (\S+\.spec) (\S+) ', p[4])
        if not m: continue
        spec = D + '/' + m.group(1); df = None if m.group(2) == '-' else D + '/' + m.group(2); blk = int(p[1], 16)
        fe = img.func_of(blk); v = run(spec, p[4], img, fe[0], blk, df) if fe else 'SELF-UNSUPPORTED(no function)'
        res.append('%s\t%s\t%s' % (p[0], p[1], v)); print(res[-1])
    if out: open(out, 'w').write('\n'.join(res) + '\n')
if __name__ == '__main__': main()
