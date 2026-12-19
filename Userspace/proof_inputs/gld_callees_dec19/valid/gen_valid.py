#!/usr/bin/env python3
"""gen_valid.py — type-directed graph-spec generator, mechanism 3 (valid object graphs), fork F, Dec 19.
The corpus struct layouts and what the image's callers allocate seed a TYPE REGISTRY: for each struct type that a target takes as an argument, the registry names the image's own
constructor chain (the object factory) and the mutators callers apply.  A target is a signature (one registry type or a plain value per argument); the generator emits, per factory
variant, a spec whose `gcall` prelude runs the REAL constructors IN THE IMAGE UNDER TEST (stock and head alike) and passes the results as `arg N cell @X` — no hand-written graph.
usage: gen_valid.py            writes fr_valid_*.spec, valid_cmds_f360.tsv, valid_cmds_head355.tsv
Prelude args: number | @CELL | s:TEXT (`|` alternatives drawn per trial, `~` space, `^` newline).  Run with FNFUZZ_GCALL_REALHEAP=1 (imp rows) so the factories allocate from the real heap.
"""
import itertools, os, sys

# ---- type registry: struct layouts from the corpus + the image's factory chains ------------------------------------------------------------------------------------
# each factory returns (prelude_lines, cell) ; `v` is the variant tuple chosen from the type's VARIANTS
REG = {
    # PPStream: 0x34-byte object, 12 chunk-list pointers at +4..+0x30 (corpus _PPStreamCreate: calloc(0x34), 12 x _PPStreamChunkListCreate); callers: glpPPShaderToProgramString+..
    'PPStream': dict(size=0x34, variants=[('empty',), ('const1',), ('const3',)]),
    # PPParser: 0x490-byte object (_PPParserCreate(owner): calloc(0x490), +0x48c owner, +0x34/+0x38 = -1, scope list); callers attach a text with preprocess=1 (glpPPShaderToProgramString) and a stream
    'PPParser': dict(size=0x490, variants=[('own0', 'int'), ('own2', 'hex'), ('own0', 'neg'), ('own0', 'junk'), ('own0', 'empty'), ('own2', 'two')]),
    # Scope (cpp symbol-table scope, 0x20 B): _mem_CreatePool(0,0) -> _NewScopeInPool(pool) (as _InitCPP does for `_macros`), optionally _PushScope (as the parser does) so _CurrentScope is set
    'Scope': dict(size=0x20, variants=[('plain',), ('pushed',)]),
}
TEXTS = {'int': '12', 'hex': '0x1f~rest', 'neg': '-7~x', 'junk': 'abc', 'empty': '', 'two': '3~4'}


def factory(tname, v, cell):
    """gcall prelude lines (list of strings, 2-space indented) producing a @cell of registry type tname for variant v"""
    L = []
    if tname == 'PPStream':
        L.append('  gcall %s _PPStreamCreate' % cell)
        if v[0] in ('const1', 'const3'):
            for i in range(1 if v[0] == 'const1' else 3):
                # a constant record = 4 floats (16 B); the text is the record bytes (a kind-agnostic pattern); _PPStreamAddConstant callocs the 0x1c chunk and links it into the +0x2c list
                L.append('  gcall @K%d _PPStreamAddConstant %s s:ABCDEFGHIJKLMNOP' % (i, cell))
    elif tname == 'PPParser':
        L.append('  gcall %s _PPParserCreate %d' % (cell, 0 if v[0] == 'own0' else 2))
        L.append('  gcall @AT _PPParserAttachString %s s:%s 1' % (cell, TEXTS[v[1]]))
    elif tname == 'Scope':
        L.append('  gcall @POOL _mem_CreatePool 0 0')
        L.append('  gcall %s _NewScopeInPool @POOL' % cell)
        if v[0] == 'pushed':
            L.append('  gcall @PS _PushScope %s' % cell)
    else:
        raise ValueError(tname)
    return L


# ---- targets: argument signature, rot partner, row type -------------------------------------------------------------------------------------------------------
# arg kinds: ('reg', TYPE) -> registry object via the factory; ('ptr', TYPE_DECL) -> a fresh graph node; ('int', LO, HI) ; ('pick', V...) ; ('null',)
TARGETS = [
    dict(name='_PPStreamFree', stock='97b84c28', mode='imp', rot='_PPStreamCreate', args=[('reg', 'PPStream')], vkey=lambda: REG['PPStream']['variants'],
         doc='frees the 12 chunk lists then the stream; stock never returns on random args (0% normal)'),
    dict(name='_AddSymbol', stock='97b8a1d8', mode='imp', rot='_NewSymbol', args=[('ptr', 'VLOC'), ('reg', 'Scope'), ('pick', '5', '77', '1000'), ('pick', '0', '1', '2')], vkey=lambda: REG['Scope']['variants'],
         doc='loc -> 8-byte SourceLoc, scope = factory scope (or 0 -> _CurrentScope after _PushScope), atom, kind; empty tree root so no atom-table reads (second insertion needs the global atable: not modelled)'),
    dict(name='_PPParserGetInteger', stock='97b803cc', mode='ctx', rot='_PPParserGetCharacter', args=[('reg', 'PPParser'), ('ptr', 'VOUT')], vkey=lambda: REG['PPParser']['variants'],
         doc='reads one part of the attached text and strtol()s it into *valueOut; status 0 / 0x15 / 0x2d'),
]
TYPES_TXT = {'VLOC': 'type VLOC 0x10\n  rand 0x0\n', 'VOUT': 'type VOUT 0x10\n'}


def spec(t, vi, v):
    name = t['name']; stag = '%s_%d' % (name.lstrip('_'), vi)
    s = '# %s (stock %s) valid-graph spec %d (fork F, Dec 19, gen_valid.py): %s\n# variant %s: the argument objects are built by the image\'s own constructors via gcall\n' % (name, t['stock'], vi, t['doc'], '/'.join(v))
    for k in sorted(set(a[1] for a in t['args'] if a[0] == 'ptr')): s += TYPES_TXT[k].replace('rand 0x0\n', 'set 0x0 0x1\n') if k == 'VLOC' else TYPES_TXT[k]
    s += 'func %s\n' % name
    cells = {}
    ai = 0
    for k, a in enumerate(t['args']):
        if a[0] == 'reg':
            c = '@A%d' % k; cells[k] = c
            s += '\n'.join(factory(a[1], v, c)) + '\n'
    for k, a in enumerate(t['args']):
        if a[0] == 'reg':
            if name == '_AddSymbol' and v[0] == 'pushed' and k == 1:
                s += '  arg %d pick 0 0\n' % k      # scope 0: _AddSymbol uses _CurrentScope (set by the prelude's _PushScope); half the trials
                continue
            s += '  arg %d cell %s\n' % (k, cells[k])
        elif a[0] == 'ptr': s += '  arg %d ptr %s\n' % (k, a[1])
        elif a[0] == 'int': s += '  arg %d int %d %d\n' % (k, a[1], a[2])
        elif a[0] == 'pick': s += '  arg %d pick %s\n' % (k, ' '.join(a[1:]))
    # observation of the factory object after the call (gcall objects live outside the digested arena heap)
    if name == '_AddSymbol': s += '  gwatchp @A1 - 0x14 1\n'
    if name == '_PPParserGetInteger': s += '  gwatchp @A0 - 0xc 2\n'
    open('fr_valid_%s.spec' % stag, 'w').write(s)
    return 'fr_valid_%s.spec' % stag


rows = {'f360': [], 'head355': []}
for t in TARGETS:
    for vi, v in enumerate(t['vkey']()):
        f = spec(t, vi, v)
        for tag, helpers, script in (('f360', 'helpers_valid_f360.tsv', 'solver_run_gcall_f360.sh'),):
            for mode in ('real', 'sc', 'rot'):
                rn = ('ROTNAME=%s ' % t['rot']) if mode == 'rot' else ''
                rows[tag].append("%s\t%s\t%s\t%s\t%sHELPERS=$HOME/rung3/fnf_F/d_solver/specs/%s FNFUZZ_GCALL_REALHEAP=1 FNFUZZ_BIN=~/rung3/g181_g1/fnfuzz_stubfn_cov17 sh ~/rung3/fnf_F/d_solver/specs/%s %s %s %s - 100 %s\t%s"
                                 % (t['name'], t['stock'], t['mode'], t['name'], rn, helpers, script, t['name'], t['mode'], f, mode, f[:-5]))
open('valid_cmds_f360.tsv', 'w').write('\n'.join(rows['f360']) + '\n')
print(len(rows['f360']), 'rows')
