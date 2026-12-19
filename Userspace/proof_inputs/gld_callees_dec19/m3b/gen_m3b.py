#!/usr/bin/env python3
"""gen_m3b.py - mechanism 3 (type-directed valid-graph) specs for H's mech3_targets_dec19.tsv (fork F, Dec 19).  Rows real + sc (H attaches rot partners); f360 head.
Terminal events as in thr/ (FNFUZZ_ENDAT on the defined ___cxa_throw / terminate; malloc forced to nodes). NOT BUILT (UNKNOWN, reason in README): ParseBinary/ParseSelection/ParseBranch__errorReportTail (a shared tail of the parent function: needs the parent frame), OutputAggregate op-with-type arm."""
SP = []
def sp(func, addr, mode, name, text, why, env='', sc_env=None): SP.append((func, addr, mode, name, text, why, env, sc_env if sc_env is not None else env))
THROW_F = 'FNFUZZ_ENDATMASK=r4,r5 FNFUZZ_ENDAT=97c19308=bda10 '
THROW_S = 'FNFUZZ_ENDATMASK=r4,r5 FNFUZZ_ENDAT=97c19308=97c19300 '
EXC = "FNFUZZ_FAULT='malloc:1:*M3EXC' "
for nm, a, ad in (('std____throw_bad_exception', '97c12c80', 'bad_exception'), ('std____throw_bad_typeid', '97c12d4c', 'bad_typeid')):
    sp(nm, a, 'imp', ad, 'type M3EXC 0x100\nfunc %s\n' % nm, 'imp row: __cxa_allocate_exception runs natively (malloc 1 forced to a node), the typeinfo/vtable/destructor words come from bound slots, entering ___cxa_throw is the terminal event (as thr/)', THROW_F + EXC, THROW_S + EXC)
AL = 'std__allocator_wchar_t___allocate'
sp(AL, '97c177e0', 'imp', 'alloc_zero', 'func %s\n  arg 0 ptr M3A\n  arg 1 pick 0\ntype M3A 0x10\n' % AL, 'n = 0: returns 0 (97c1780c)')
sp(AL, '97c177e0', 'imp', 'alloc_small', 'type M3A 0x10\ntype M3BLK 0x2000\nfunc %s\n  arg 0 ptr M3A\n  arg 1 pick 8\n' % AL, 'n = 8: __default_alloc_template<true,0>::allocate(32) runs natively with malloc (the 32-byte small-object free list refill) forced to a node (97c1781c arm)', "FNFUZZ_FAULT='malloc:0:*M3BLK' ")
sp(AL, '97c177e0', 'imp', 'alloc_toobig', 'type M3A 0x10\ntype M3EXC 0x100\nfunc %s\n  arg 0 ptr M3A\n  arg 1 pick 0x40000000\n' % AL, 'n >= 0x40000000: std::__throw_bad_alloc (native) -> ___cxa_throw terminal event (97c17814/20 arms)', THROW_F + EXC, THROW_S + EXC)
RB = 'std___Rb_tree_rotate_left'
def rb(name, rootself, parent, inner, why):
    t = 'type RBIN 0x20\ntype RBY 0x20\n' + ('  ptr 0x8 RBIN\n' if inner else '')
    t += 'type RBPAR 0x20\n' + ('  ptr 0x8 RBX\n' if parent == 'left' else '  ptr 0xc RBX\n' if parent == 'right' else '')
    t += 'type RBX 0x20 share\n  ptr 0xc RBY\n' + ('' if rootself else '  ptr 0x4 RBPAR\n')
    t += 'type RBROOT 0x10\n' + ('  ptr 0x0 RBX\n' if rootself else '  ptr 0x0 RBROOT2\ntype RBROOT2 0x10\n')
    sp(RB, '97c314f8', 'rz', name, t + 'func %s\n  arg 0 ptr RBX\n  arg 1 ptr RBROOT\n' % RB, why)
rb('rot_root_noinner', True, None, False, 'x == *root (root update), y->left NULL')
rb('rot_root_inner', True, None, True, 'x == *root, y->left non-NULL (inner subtree reparented)')
rb('rot_left_child', False, 'left', True, 'x is its parent\'s left child, inner non-NULL')
rb('rot_right_child', False, 'right', False, 'x is its parent\'s right child, inner NULL')
GO = '_PPCRuntimeCompilerGetOffsetInRegister'
sp(GO, '97bda07c', 'rz', 'getoffset_a', 'type M3TBL 0x40\n  set 0xc 0x1234\n  set 0x0 0x77\ntype M3CMP 0x100\n  set 0x3c 0x2\n  ptr 0x40 M3TBL\n  set 0x48 0x300\nfunc %s\n  arg 0 ptr M3CMP\n  arg 1 pick 1\n' % GO, 'register record 1 (+0x38): selector word +4 = 2, descriptor ptr +8 -> table, byte at +0x10+selector = 3: returns table[3] = 0x1234')
sp(GO, '97bda07c', 'rz', 'getoffset_b', 'type M3TBL 0x40\n  set 0x0 0x77\n  set 0x4 0x99\ntype M3CMP 0x100\n  set 0x3c 0x0\n  ptr 0x40 M3TBL\n  set 0x48 0x01000000\nfunc %s\n  arg 0 ptr M3CMP\n  arg 1 pick 1\n' % GO, 'selector 0: byte at +0x10 = 1: returns table[1] = 0x99')
SG = '_ShGetLinkerShaderToProgramString'
LNK = open('../str/fr_s2p_s1.spec').read().split('func ')[0].split('\n', 1)[1]
sp(SG, '97ba2508', 'ctx', 'sg_null', 'func %s\n  arg 0 null\n' % SG, 'handle NULL -> 0 (97ba2524 arm not taken)')
sp(SG, '97ba2508', 'ctx', 'sg_vt_null', 'type M3VT 0x40\n  fnq 0xc 0 0\ntype M3H 0x10\n  ptr 0x0 M3VT\nfunc %s\n  arg 0 ptr M3H\n' % SG, 'virtual +0xc returns NULL -> 0')
sp(SG, '97ba2508', 'ctx', 'sg_linker', LNK + 'type M3VT 0x40\n  fnqp 0xc 0 FRPPTHIS 100\ntype M3H 0x10\n  ptr 0x0 M3VT\nfunc %s\n  arg 0 ptr M3H\n' % SG, 'virtual +0xc returns a linker node (the s2p normal-completion layout FRPPTHIS): TGenericLinker__getShaderToProgramString runs natively on zeroed stream managers -- UNKNOWN outcome (crash agreement is acceptable)')
UN = '__cxxabiv1____unexpected'
sp(UN, '97c19e44', 'ctx', 'unexpected_cb', 'func %s\n  arg 0 fnq 0 0\n' % UN, 'handler = a recorded callback (called once with r3 = handler), then std::terminate is the terminal event (ENDAT on std::terminate 97c19e0c)', 'FNFUZZ_ENDAT=97c19e0c=29f8 ', 'FNFUZZ_ENDAT=97c19e0c=97c19e04 ')
OA = 'OutputAggregate'
base = 'type M3SINK 0x40\n  set 0x4 0x0\ntype M3INFO 0x40\n  ptr 0x8 M3SINK\ntype M3TRV 0x40\n  ptr 0x30 M3INFO\n  set 0x20 0x0\ntype M3AGG 0x40\n  set 0x30 0x%x\nfunc OutputAggregate\n  arg 0 pick 1\n  arg 1 ptr M3AGG\n  arg 2 ptr M3TRV\n'
sp(OA, '97b972b8', 'imp', 'agg_eopnull', base % 0, 'node op (+0x30) == 0: the "node is still EOpNull!" arm; TInfoSinkBase::append(const char*) runs natively on a flags-0 sink')
sp(OA, '97b972b8', 'imp', 'agg_op1', base % 1, 'node op 1: operator string from the bound table, no type string (op 1 and 4 skip getCompleteString)')
sp(OA, '97b972b8', 'imp', 'agg_op4', base % 4, 'node op 4: same skip arm')
rows = []
for func, addr, mode, name, text, why, env, sc_env in SP:
    f = 'fr_m3b_%s.spec' % name; open(f, 'w').write('# %s (stock %s) mech3 valid-graph spec %s (fork F, Dec 19, gen_m3b.py): %s\n' % (func, addr, name, why) + text)
    for md, e in (('real', env), ('sc', sc_env)):
        rows.append("%s\t%s\t%s\t%s\t%sFNFUZZ_BIN=~/rung3/g181_g1/fnfuzz_stubfn_cov16 sh ~/rung3/fnf_F/d_solver/specs/solver_run_f360.sh %s %s %s - 100 %s\t%s" % (func, addr, mode, func, e, func, mode, f, md, f[:-5]))
open('m3b_cmds_f360.tsv', 'w').write('\n'.join(rows) + '\n'); print(len(SP), 'specs', len(rows), 'rows')
