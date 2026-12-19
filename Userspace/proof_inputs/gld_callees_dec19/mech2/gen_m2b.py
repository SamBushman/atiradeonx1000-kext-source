#!/usr/bin/env python3
"""gen_m2b.py - mechanism 2 specs for H's mech2_targets_dec19.tsv (fork F, Dec 19): one spec per unhit leader, derived from the stock CFG.  Rows: real + sc (H attaches rot partners)."""
import sys
sys.path.insert(0, '/home/sam/wt_perf_p2/Tools/userspace')
import callflow as cf
APP = '__ZN13TInfoSinkBase6appendERKSbIcSt11char_traitsIcE14pool_allocatorIcEE'
SP = []   # (func, stock_addr, mode, name, text, comment)
def sp(func, addr, mode, name, text, why): SP.append((func, addr, mode, name, text, why))
STRB = 'type M2STRB 0x40\n  set 0x4 3\n  istr 0x10 abc\ntype M2TXT 0x10\n  ptr 0x4 M2STRB 0x10\n'
sp(APP, '97b8ca78', 'imp', 'append_f2', STRB + 'type M2THIS 0x10\n  set 0x4 0x2\nfunc %s\n  arg 0 ptr M2THIS\n  arg 1 ptr M2TXT\n' % APP, 'this+4 flags = 2: skips the string append, takes the (flags&2) arm to 97b8cb14 (fprintf stderr "%s")')
sp(APP, '97b8ca78', 'imp', 'append_f6', STRB + 'type M2REP 0x40\n  set 0x4 0\n  set 0x8 0x100\ntype M2THIS 0x10\n  ptr 0x0 M2REP 0x10\n  set 0x4 0x6\nfunc %s\n  arg 0 ptr M2THIS\n  arg 1 ptr M2TXT\n' % APP, 'flags = 6 with a large capacity rep: first arm (no reserve) then the 97b8cb14 arm')
sp('TIntermSymbol__traverse', '97b97d40', 'rz', 'tsym_cb', 'type M2TV 0x40\n  fnq 0x0 0 0 1\ntype M2T 0x10\nfunc TIntermSymbol__traverse\n  arg 0 ptr M2T\n  arg 1 ptr M2TV\n', 'traverser+0 = a callback (recorded fn), non-null: reaches the ctr tail call at 97b97d4c')
sp('BindingTable__NextAttribRequestBinding', '97bb09f0', 'rz', 'nextattr_null', 'type M2BT 0x40\n  set 0x4 0x1234\nfunc BindingTable__NextAttribRequestBinding\n  arg 0 ptr M2BT\n  arg 1 null\n', 'binding == NULL: returns this+4 (97bb0a00)')
sp('BindingTable__NextUniformBinding', '97bb171c', 'rz', 'nextuni_null', 'type M2BT 0x40\n  set 0x14 0x1234\nfunc BindingTable__NextUniformBinding\n  arg 0 ptr M2BT\n  arg 1 null\n', 'binding == NULL: returns this+0x14 (97bb172c)')
sp('___cxa_get_globals_fast', '97c1a0c8', 'rz', 'cxa_nokey', 'func ___cxa_get_globals_fast\n  gset USETK 0\n', '_use_thread_key forced to 0 (data symbol patched identically in both images): returns &_globals_static (97c1a0f0)')
CH = 'type M2CH 0x40\n  set 0x0 0x0\n  set 0x8 0x0\n  set 0xc 0x%x\n  set 0x10 0x%x\ntype M2LS 0x10\n  ptr 0x0 M2CH\ntype M2ST 0x40\n  ptr 0x10 M2LS\n'
sp('_IsParamSampler', '97c06614', 'imp', 'isparam_sampler', CH % (0x10000, 0x80000003) + 'func _IsParamSampler\n  arg 0 pick 2\n  arg 1 pick 3\n  arg 2 ptr M2ST\n', 'arrayKind 2, a kind-0 chunk with index 3 (word 0x10 low half), chunk word +0xc kind field 1 and +0x10 bit31: reaches 97c06630, 97c06638, 97c06648; returns 1')
sp('_IsParamSampler', '97c06614', 'imp', 'isparam_notsampler', CH % (0x20000, 0x80000003) + 'func _IsParamSampler\n  arg 0 pick 2\n  arg 1 pick 3\n  arg 2 ptr M2ST\n', 'same chunk but kind field 2: reaches 97c06630/97c06638, not 97c06648; returns 0')
sp('_IsParamSampler', '97c06614', 'imp', 'isparam_nochunk', 'type M2LS 0x10\ntype M2ST 0x40\n  ptr 0x10 M2LS\nfunc _IsParamSampler\n  arg 0 pick 2\n  arg 1 pick 3\n  arg 2 ptr M2ST\n', 'empty chunk list: ChunkAtIndex returns 0; the +0xc load of address 0 faults on both images (crash-agreement test of 97c06638 reached with a NULL chunk)')
H = cf.Img(cf.IMG + 'head_glprog', False); S = cf.Img(cf.IMG + 'stock_libGLProgrammability.dylib', True); H5 = cf.Img(cf.IMG + 'head_glprog355b', False)
def dsym(X, n): return next(a for a, nm in X.dsyms if nm == n)
for tag, X in (('f360', H), ('head355', H5)):
    open('m2b_%s.data' % tag, 'w').write('USETK\t%x\t%x\n' % (dsym(S, '_use_thread_key'), dsym(X, '_use_thread_key')))
rows = []
for func, addr, mode, name, text, why in SP:
    f = 'fr_m2b_%s.spec' % name; open(f, 'w').write('# %s (stock %s) mech2 path spec %s (fork F, Dec 19, gen_m2b.py): %s\n' % (func, addr, name, why) + text)
    for md in ('real', 'sc'):
        dat = 'FNFUZZ_DATA=$HOME/rung3/fnf_F/d_solver/specs/m2b_f360.data ' if 'gset' in text else ''
        rows.append("%s\t%s\t%s\t%s\t%sFNFUZZ_BIN=~/rung3/g181_g1/fnfuzz_stubfn_cov16 sh ~/rung3/fnf_F/d_solver/specs/solver_run_f360.sh %s %s %s - 100 %s\t%s" % (func, addr, mode, func, dat, func, mode, f, md, f[:-5]))
open('m2b_cmds_f360.tsv', 'w').write('\n'.join(rows) + '\n'); print(len(SP), 'specs', len(rows), 'rows')
