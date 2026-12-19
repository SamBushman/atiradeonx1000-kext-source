#!/usr/bin/env python3
"""call_proto_audit.py CORPUS_PPC_DIR [--keep DIR] - arguments whose type class differs from the callee's declared parameter (decompile class of #360).

The corpora call their own functions through unprototyped declarations (`extern int f();`), so a float argument is promoted to double and a short/char to int and
nothing checks the callee. #360: a float loop count went to a callee that takes the float's raw BITS in a GPR, and became the high word of a double.
This tool derives real prototypes from the K&R definitions in part_*.c, swaps them in for the unprototyped declarations in a scratch copy and compiles every part with
gcc -m32 -fsyntax-only -Wfloat-conversion -Wint-conversion -Wno-implicit... ; reports every call-site argument that gcc converts: float/double -> int/pointer
(value conversion where the stock passes bits), int/pointer -> float/double (the converse), pointer <-> integer. Output: part:line:col class message, and a count per class.
(char/short arguments are promoted to int with the value preserved, so there is nothing to report.)"""
import re, sys, os, glob, shutil, subprocess, tempfile, collections
DEF = re.compile(r'(?m)^(?P<ret>[A-Za-z_][\w \*]*?)\s*\b(?P<name>[A-Za-z_]\w*)\((?P<params>[^()\n]*)\)\n(?P<decl>(?:[ \t]+[^\n{};]+;[ \t]*\n)*)\{')
def parse_defs(files):
    defs = {}
    for f in files:
        t = open(f, errors='replace').read()
        for m in DEF.finditer(t):
            name = m.group('name'); ret = m.group('ret').strip()
            if ret.split()[-1] in ('if', 'while', 'for', 'switch', 'return', 'else') or name in ('if', 'while', 'for', 'switch'): continue
            names = [p.strip() for p in m.group('params').split(',') if p.strip()]
            types = {}
            for line in m.group('decl').split('\n'):
                line = line.strip().rstrip(';')
                if not line: continue
                for part in line.split(','):
                    pass
                mm = re.match(r'(.*?)(\**)\s*(\w+)((?:\[[^\]]*\])*)$', line.split(',')[0].strip())
                # one declarator per line in the corpus style: "type [*] name;"
                mm = re.match(r'^(.*?[\w])\s*(\**)\s*(\w+)((?:\[[^\]]*\])*)$', line)
                if mm: types[mm.group(3)] = (mm.group(1) + ' ' + mm.group(2)).strip() + (' *' if False else '') , mm.group(4)
            if len(names) != len(set(names)): continue
            defs[name] = (ret, names, types)
    return defs
def proto(name, d):
    ret, names, types = d
    ps = []
    for n in names:
        if n in types:
            ty, arr = types[n]
            ps.append('%s %s%s' % (ty, n, arr))
        else: ps.append('int %s' % n)
    return '%s %s(%s);' % (ret, name, ', '.join(ps) if ps else 'void')
def main():
    src = sys.argv[1]; keep = None
    if '--keep' in sys.argv: keep = sys.argv[sys.argv.index('--keep') + 1]
    work = keep or tempfile.mkdtemp(prefix='cpa_'); 
    if os.path.exists(work): shutil.rmtree(work)
    shutil.copytree(src, work, ignore=shutil.ignore_patterns('*.tsv', 'evidence*', 'data'))
    parts = sorted(glob.glob(os.path.join(work, 'part_*.c')))
    defs = parse_defs(parts)
    dh = open(os.path.join(work, 'decls.h'), errors='replace').read()
    n = 0
    for name, d in defs.items():
        pat = re.compile(r'(?m)^extern [^;\n]*\b%s\(\)[^;\n]*;[ \t]*$' % re.escape(name))
        if pat.search(dh):
            dh = pat.sub(lambda m: proto(name, d) + ' /* proto */', dh, count=1); n += 1
    open(os.path.join(work, 'decls.h'), 'w').write(dh)
    sys.stderr.write('definitions %d, unprototyped declarations replaced with prototypes %d\n' % (len(defs), n))
    cls = collections.Counter(); out = []
    from concurrent.futures import ThreadPoolExecutor
    def comp(f):
        return f, subprocess.run(['gcc', '-m32', '-fsyntax-only', '-Wconversion', '-Wno-sign-conversion', '-Wfloat-conversion', '-Wint-conversion', '-Wno-error', '-fpermissive', '-I', work, f], capture_output=True, text=True)
    with ThreadPoolExecutor(max_workers=int(os.environ.get('JOBS', '8'))) as ex: results = list(ex.map(comp, parts))
    for f, r in results:
        lines = r.stderr.split('\n')
        for i, l in enumerate(lines):
            m = re.match(r'^(\S+?):(\d+):(\d+): (warning|error): (.*)$', l)
            if not m: continue
            msg = m.group(5)
            if 'passing argument' in msg and ('makes' in msg or 'from' in msg):
                k = 'arg-ptr/int'
            elif 'conversion from' in msg and ("'float'" in msg or "'double'" in msg or "‘float’" in msg or "‘double’" in msg):
                k = 'float-conv'
            else: continue
            src_line = lines[i + 1].split('|', 1)[-1].strip() if i + 1 < len(lines) else ''
            # keep only conversions that sit inside a call of a function we prototyped
            if not any(re.search(r'\b%s\s*\(' % re.escape(nm), src_line) for nm in defs): continue
            cls[k] += 1; out.append('%s:%s:%s\t%s\t%s\t%s' % (os.path.basename(m.group(1)), m.group(2), m.group(3), k, msg[:110], src_line[:170]))
    print('\n'.join(out)); sys.stderr.write(str(dict(cls)) + '\n')
if __name__ == '__main__': main()
