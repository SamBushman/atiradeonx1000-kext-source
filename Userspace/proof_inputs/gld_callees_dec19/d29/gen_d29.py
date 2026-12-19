#!/usr/bin/env python3
"""gen_d29.py -- D29 / issue #305 stock control for libGLProgrammability _PPParserGetPart (fork F, Dec 19).
The macro is built by the image's OWN code: _PPParserCreate, _PPParserAttachString(text "MAC = <body> ; MAC", preprocess 0), _PPParserParseAliasDeclaration (reads "MAC", "=", the body tokens, ";" and
registers the macro in parser+0x44c via MacroCreate/SetSearchString/SetReplaceString/ScopeAddMacro).  The row then calls _PPParserGetPart(parser, partBuf, 1): the next token is "MAC", FindMacro hits
(param count 0), GetReplaceString formats the L-byte replacement text (+NUL) into the stock's 260-byte local at sp+0x50.
Replacement text = "ab" + ' ' + Q-tokens (each <= 200 chars so every _PPParserGetPart token is < 0xff) ; the alias body parser appends one ' ' per token, so L = sum(len(tok)+1) = the requested length.
Stock frame (disassembly 0x97b7d288): stmw r25 at -0x1c(r1) of the caller side => saved r25..r31 at sp+0x154..0x16f, caller back chain sp+0x170, CR slot sp+0x174, saved LR sp+0x178; buffer = sp+0x50..0x153.
GetReplaceString writes L text bytes + NUL (L+1 bytes) at buffer offsets 0..L.  Offset o maps to sp+0x50+o.
usage: gen_d29.py -> fr_d29_L<len>.spec, d29_cmds_f360.tsv, EXPECT.tsv
"""
import os
LENS = [250, 259, 260, 261, 296, 300, 324, 1000]
def tokens(L):
    t = ['ab']; R = L - 3
    while R > 0:
        c = min(R, 200)
        if R - c == 1: c -= 1
        t.append('Q' * (c - 1)); R -= c
    return t
def repl(L): return ''.join(x + ' ' for x in tokens(L))
def stock_effect(L):
    r = repl(L).encode() + b'\0'; assert len(r) == L + 1
    ov = r[260:]; eff = []
    names = {0x154: 'r25', 0x158: 'r26', 0x15c: 'r27', 0x160: 'r28', 0x164: 'r29', 0x168: 'r30', 0x16c: 'r31', 0x170: 'caller_backchain', 0x174: 'caller_CR_slot', 0x178: 'saved_LR'}
    for o in range(260, L + 1):
        sp = 0x50 + o; w = sp & ~3
        eff.append((o, sp, names.get(w, 'beyond_LR(sp+0x%x)' % w), r[o]))
    return eff
def lr_expect(L):
    r = repl(L).encode() + b'\0'
    if L + 1 <= 296: return None
    b = [r[296 + i] if 296 + i <= L else None for i in range(4)]
    return b
HEAD = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'helpers_d29_f360.tsv')).read()
rows = []; ex = ['L\tbuffer_bytes_written\tfirst_overrun_offset\tstock_effect\tstock_LR_word\thead\tcommon_r3']
for L in LENS:
    name = 'fr_d29_L%d.spec' % L
    s = ('# D29/#305 stock control (fork F, Dec 19, gen_d29.py): macro MAC with a %d-byte replacement text, then _PPParserGetPart(parser, partBuf, 1)\n'
         'type PBUF 0x110\nfunc _PPParserGetPart\n  gcall @A0 _PPParserCreate 0\n  gcall @AT _PPParserAttachString @A0 s:MAC~=~%s~;~MAC 0\n  gcall @AL _PPParserParseAliasDeclaration @A0\n'
         '  arg 0 cell @A0\n  arg 1 ptr PBUF\n  arg 2 pick 1\n  gwatchp @A0 - 0xc 2\n') % (L, '~'.join(tokens(L)))
    open(name, 'w').write(s)
    lw = lr_expect(L)
    if L + 1 <= 260: eff = 'none (all %d bytes inside the 260-byte buffer)' % (L + 1)
    else:
        e = stock_effect(L); parts = []
        for nm in ['r25', 'r26', 'r27', 'r28', 'r29', 'r30', 'r31', 'caller_backchain', 'caller_CR_slot', 'saved_LR']:
            bs = [x for x in e if x[2] == nm]
            if bs: parts.append('%s %d byte(s) (first byte 0x%02x)' % (nm, len(bs), bs[0][3]))
        eff = '; '.join(parts)
    lrs = '-' if lw is None else ' '.join('--' if x is None else '%02x' % x for x in lw)
    ex.append('%d\t%d\t%s\t%s\t%s\t%s\t2' % (L, L + 1, '260' if L >= 260 else '-', eff, lrs,
              'malloc(L+1)+free (L>=260, 0x104)' if L >= 260 else 'local buffer, no extra malloc'))
    for m in ('real', 'sc', 'rot'):
        rn = 'ROTNAME=_PPParserGetCharacter ' if m == 'rot' else ''
        rows.append('_PPParserGetPart\t97b7d288\tctx\t_PPParserGetPart\t%sHELPERS=$HOME/rung3/fnf_F/d_solver/specs/helpers_d29_f360.tsv FNFUZZ_GCALL_REALHEAP=1 FNFUZZ_BIN=~/rung3/g181_g1/fnfuzz_stubfn_cov17 sh ~/rung3/fnf_F/d_solver/specs/solver_run_gcall_f360.sh _PPParserGetPart ctx %s - 100 %s\t%s' % (rn, name, m, name[:-5]))
open('d29_cmds_f360.tsv', 'w').write('\n'.join(rows) + '\n'); open('EXPECT.tsv', 'w').write('\n'.join(ex) + '\n')
