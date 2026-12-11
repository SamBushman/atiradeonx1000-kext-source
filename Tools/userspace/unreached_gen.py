#!/usr/bin/env python3
"""unreached_gen.py TEST_COVERAGE.tsv CALLERS.tsv > coverage_unreached.tsv - one row per function no test entered, with a class and the recorded reason (issue #181 criterion 2).
CALLERS.tsv = callers_of.py output (direct stock callers and whether they were entered)."""
import sys,re
cov=[l.rstrip('\n').split('\t') for l in open(sys.argv[1]) if l.startswith('0x')]
cal={}
for l in open(sys.argv[2]):
    f=l.rstrip('\n').split('\t'); cal[f[0]]=f[2]
print('# stock entry\tname\tsize\tclass\treason / evidence (direct stock callers: name[entered?])')
def cls(nm,size,why,callers):
    n=nm.lstrip('_')
    if why.startswith('tiny'):
        if re.search(r'(C[124]|D[0124])E',nm) or re.search(r'(C|D)[0-4](E|ERK|Ev)',nm) or re.search(r'(Ctor|Dtor)',nm):
            return 'tiny: compiler-generated constructor/destructor alias entry','a 4-12 byte alias entry of the C++ ctor/dtor (C1/C2/C4/D0/D1/D2/D4): only reached when a caller binds that exact symbol; the callers in this image call the other alias or the body inline'
        if n.startswith(('_Unwind','Unwind')) or '__Unwind' in nm: return 'tiny: unwinder accessor','libgcc unwinder getter/setter, reached only while an exception is being unwound through a personality routine'
        if n.startswith('_op_') or n.startswith('op_'): return 'tiny: preprocessor operator','see entered list'
        return 'tiny: accessor / thunk (<=48 bytes)','4-48 byte accessor, setter or forwarding thunk (std::string / allocator / sampler-attach / runtime-compiler setter ...); direct stock callers: '+(callers or 'none')+'; each is either inlined at its call sites by the original compiler or reached only through a context/vtable slot no test dispatches'
    if why.startswith('no static blocker'):
        if n.startswith(('yy_scan','yy_switch','yyinput','yy_try_NUL')): return 'flex runtime entry, no live path','flex library API; callers: '+(callers or 'none')+' - the only callers are other unreached flex entries (yy_scan_string has no caller), or yyinput from PaParseComment (comments are removed by the preprocessor scanner before the GLSL scanner sees them), or the NUL-character state of the scanner (a shader string cannot contain NUL through ShCompile)'
        if n.startswith(('scpy','ncpy','handleDigit')): return 'debug dump helper','string-copy helpers of PrintAttribute/PrintOutput/PrintParam/PrintTemp (the PP-stream text dumpers, exported PrintAttribute(_PPStreamToken) etc.), not reached by glpPPDisassemble; callers: '+(callers or 'none')
        if 'cxxabiv' in nm or n.startswith(('check_exception_spec','Unwind_ForcedUnwind','__Unwind_ForcedUnwind')): return 'C++ runtime (private libstdc++ copy)','dynamic_cast / exception-specification / forced-unwind support of the image\'s private libstdc++; nothing in the shader compiler uses dynamic_cast or throws through an exception specification; callers: '+(callers or 'none')
        if n.startswith(('std__','std___')): return 'std:: template instance, no live caller','instantiation with no direct caller in the image (reached, if at all, through an inlined copy): '+(callers or 'NO DIRECT CALLER')
        if not callers or callers.startswith('NO DIRECT'): return 'no direct caller in the image','no `bl`/`b` to it anywhere in the stock image: an exported method for the GL driver (not one of the Sh*/Binding query exports glsl_test GT_API drives) or reached through a vtable / function pointer no driven path loads - not reachable through ShCompile / ShLink / the ARB parser / the emulator entry points as driven; whether a driver call reaches it is not established'
        return 'has direct callers, path not driven','direct callers (name[entered?]): '+callers+' - the call sites exist and the callers are reachable, but no test input made the condition guarding the call true; NOT established that a shader can reach it'
    return 'static blocker',why
for f in cov:
    if f[3]!='no': continue
    ent,nm,size,_,why=f[0],f[1],f[2],f[3],f[4] if len(f)>4 else ''
    c,r=cls(nm,int(size),why,cal.get(ent,''))
    print('\t'.join([ent,nm,size,c,r]))
