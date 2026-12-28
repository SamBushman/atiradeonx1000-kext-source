#!/usr/bin/env python3
"""gen_compexec.py (fork F, Dec 20): ONE graph spec for the whole GLEngine *_CompExec family (open rows of the proof ledger). All members share the display-list ctx (+0x53e8 list header, +0x53fc/+0x5400 buffer, +0x4de0/+0x4df8 dispatch hook byte). Two ctx alternatives per member: A = hook byte 1 (the tail `bctr` arm), B = 0. Arg shapes from the census sig + name (suffix 'v' => the last non-ctx int arg is a pointer to float data). Run WITHOUT FNFUZZ_LISTCTX."""
import os,re,sys,glob
W=os.path.expanduser('~/wt_perf_p2/Userspace')
S={}
for f in sorted(glob.glob(W+'/GLEngine/ppc/trace_diff_census_*.tsv')):
    for l in open(f):
        c=l.split('\t')
        if len(c)>4 and c[1].startswith('_gl') and c[3]!='-': S.setdefault(c[1],c[3])
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import famlib
D=famlib.load(W+'/GLEngine/ppc')
PTRN=re.compile(r'^(v|m|value|values|params|pointer|ptr|data|array|points|matrix|coords|string|names|equation|table|image|pixels|bitmap|lists|indices|textures|buffers|fences|programs|ids|src|dst|out|result|vector|vec|texCoord)$|(Ptr|Data|Array|Matrix|Points|Params|Values)$')   # singular enum/int names (param, list, name, coord, target, pname, p, s, t) deliberately NOT here
src={}
for f in sorted(glob.glob(W+'/GLEngine/ppc/part_*.c'))[:0]:
    t=open(f,errors='replace').read()
    for m in re.finditer(r'^[a-z_ ]*?\**(\w+)\(([^)]*)\)\s*\n',t,re.M):
        n=m.group(1); a=m.group(2).strip(); src.setdefault(n,len([x for x in a.split(',') if x.strip()]))
OVR={'_glFogCoordfv_CompExec':'pp','_glMap2f_CompExec':'pi'+'i'*8+'pffff','_glMap2d_CompExec':'pi'+'i'*12+'pdddd','_glMapVertexAttrib2dARB_CompExec':'pii'+'i'*12+'pdddd','_glRectd_CompExec':'pdddd','_glRectf_CompExec':'pffff'}   # corpus decls (Dec 20): glContext p, 'undefined4' shadow words/enums i, points/data p, float f, double d (census sigs write every FP param as d)
S.update(OVR)
# EXTRA_ROWS=file of row names (Dec 27: rows H's plain typed-i runs found uninformative): build the same family spec for exactly those rows -> fam_gleng_compexec_extra.*
EXTRA=set(open(os.environ['EXTRA_ROWS']).read().split()) if os.environ.get('EXTRA_ROWS') else None
OUT='fam_gleng_compexec_extra' if EXTRA is not None else 'fam_gleng_compexec'
rows=[]
for l in open(os.path.expanduser('~/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv')):
    c=l.rstrip('\n').split('\t')
    if EXTRA is None and c[0]=='GLEngine' and c[5] in('NOT-ESTABLISHED','NO-EVIDENCE') and c[1].endswith('_CompExec'): rows.append(c)
    elif EXTRA is not None and c[0]=='GLEngine' and c[1] in EXTRA: rows.append(c)
hdr=open(W+'/proof_inputs/gleng_carry_dec20/fr_glColor3d_CompExec.spec').read().split('func _glColor3d_CompExec')[0]
hdr=hdr.split('\n',1)[1] if hdr.startswith('#') else hdr
out=['# FAMILY spec: GLEngine *_CompExec (%d open rows), fork F Dec 20. gen_compexec.py. ctx = display-list ctx (as fr_glColor3d_CompExec.spec v2); alt A hook byte 1, alt B hook byte 0. RUN WITHOUT FNFUZZ_LISTCTX (it overwrites arg 0). FNFUZZ_FLOATARGS=1 for the fp args.'%len(rows),
'type CX_DATA 0x80\n  randfill 0 0x80 0x40000000',hdr.replace('C3_CTX','CX_CTX')]
led=[]
for c in rows:
    n=c[1]; sig=S.get(n); k=(len(sig) if sig else src.get(n,1)); sig=sig or 'i'*k
    for alt in 'AB':
        out.append('func %s\n  arg 0 ptr CX_CTX%s'%(n,alt))
        for i,ch in enumerate(sig[1:],1):
            if ch in 'df': continue
            last_int=(i==len(sig)-1) or all(x in 'df' for x in sig[i+1:])
            pn=D[n][0][i] if n in D and i<len(D[n][0]) else ''
            isptr=(ch=='p') or bool(PTRN.match(pn)) or (pn in('v1','v2') and bool(re.match(r'_glRect[dfis]v_',n))) or (n in D and pn in famlib.ptr_params(D,n)[2] and pn!='glContext') or (n.endswith('v_CompExec') and last_int and n not in OVR and not pn)
            if isptr: out.append('  arg %d ptr CX_DATA'%i)
            elif False: out.append('  arg %d ptr CX_DATA'%i)
            else: out.append('  arg %d pick 0 1 2 3 0x1700'%i)
    led.append('\t'.join([n,c[2],sig,c[5]]))
open(OUT+'.spec','w').write('\n'.join(out)+'\n'); open(OUT+'.rows.tsv','w').write('#name\tstock_addr\tsig\tstate\n'+'\n'.join(led)+'\n')
print(len(rows),'rows;',sum(1 for c in rows if c[1] in S),'with census sig')
