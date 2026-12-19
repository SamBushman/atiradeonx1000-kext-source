#!/usr/bin/env python3
"""arith3 = layer 3b (shader-side counterparts of G's fixed-function matrix; fork F, Dec 19).  Same manifest format as ../arith2 (read its gen_arith2.py docstring for the harness contract).
Extra conventions here:
 textures  field 6 = FORMAT (internal format; default RGBA8): `unit0=2d:FILE:FILTER:WRAP:LODBIAS:FORMAT`, uploaded with glTexImage2D(internalformat=FORMAT, format=GL_RGBA, type=GL_UNSIGNED_BYTE) from the RGBA8 data file;
           GL converts RGBA->RGB8 (rgb), LUMINANCE8 (L=R), ALPHA8 (A), LUMINANCE8_ALPHA8 (L=R, A) and a shader reads them as (r,g,b,a) = RGB8:(R,G,B,1) LUMINANCE:(L,L,L,1) ALPHA:(0,0,0,A) LUMINANCE_ALPHA:(L,L,L,A).
 vertex    key `source=vbo|array` = attributes delivered from a VBO or from client vertex arrays (default immediate/array, unspecified).
 uniforms  `name=values` as before; bool/int/ivec/bvec plain ints; array/struct members in declaration order, matrices column-major (non-square matCxR: C columns of R floats).
 kind      value | compile_reject_expected | stock_limitation (as arith2)."""
import os, sys, math, functools
src = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'arith2', 'gen_arith2.py')).read()
exec(src[:src.index('# ---------- 1. texture sampling')])   # helpers: case(), tex2d(), tex data, U, ...
# data for format cases: RGBA with a varying alpha
TEXA = [[(TEX[r][c][0], TEX[r][c][1], TEX[r][c][2], (r*60 + c*20 + 30) % 256) for c in range(4)] for r in range(4)]
def conv(t, fmt):   # texel (r,g,b,a) -> what a shader reads
    r, g, b, a = t
    return {'RGBA8': (r, g, b, a), 'RGB8': (r, g, b, 255), 'LUMINANCE8': (r, r, r, 255), 'ALPHA8': (0, 0, 0, a), 'LUMINANCE8_ALPHA8': (r, r, r, a)}[fmt]
FORMATS = ['RGBA8', 'RGB8', 'LUMINANCE8', 'ALPHA8', 'LUMINANCE8_ALPHA8']
def tf(TX, fmt): return [[conv(t, fmt) for t in row] for row in TX]
# ---- 1. formats x filters x wrap (base level only: NEAREST/LINEAR) ----
for fmt in FORMATS:
    TF = tf(TEXA, fmt)
    for filt in ('NEAREST', 'LINEAR'):
        for wrap in ('REPEAT', 'CLAMP_TO_EDGE'):
            s, t = (1.3, -0.2) if filt == 'NEAREST' else (0.07, 0.93)
            case('fmt_%s_%s_%s' % (fmt.lower(), filt.lower(), 'rep' if wrap == 'REPEAT' else 'clamp'), dict(tex=(0,), u=(s, t, 0, 0)), 'uniform sampler2D tex; uniform vec4 u;', 'gl_FragColor = texture2D(tex, u.xy);',
                 (lambda TF=TF, s=s, t=t, filt=filt, wrap=wrap: tex2d(TF, s, t, filt, wrap)), 1 if filt == 'NEAREST' else 4,
                 'format %s %s %s coord (%g,%g); texture data tex_4x4a.txt' % (fmt, filt, wrap, s, t), tex='unit0=2d:tex_4x4a.txt:%s:%s:0:%s' % (filt, wrap, fmt))
# ---- 1b. formats x mip filters (solid levels; mip8 file) ----
for fmt in FORMATS:
    for filt, bias, lv in (('NEAREST_MIPMAP_NEAREST', 3.0, (1,)), ('LINEAR_MIPMAP_LINEAR', 4.5, (2, 3, 0.5))):
        def ref(fmt=fmt, lv=lv):
            ML = [conv(m, fmt) for m in MIP]
            if len(lv) == 1: return [x/255 for x in ML[lv[0]]]
            return [(ML[lv[0]][c]*(1-lv[2]) + ML[lv[1]][c]*lv[2])/255 for c in range(4)]
        case('fmtmip_%s_%s' % (fmt.lower(), 'nn' if filt.startswith('NEAREST') else 'll'), dict(tex=(0,), u=(bias, 0, 0, 0)), 'uniform sampler2D tex; uniform vec4 u;', 'gl_FragColor = texture2D(tex, gl_TexCoord[0].st, u.x);',
             ref, 1 if len(lv) == 1 else 12, 'format %s %s, lambda=-2+bias=%g -> level %s (solid levels, mip8.txt)' % (fmt, filt, bias-2, lv), tex='unit0=2d:mip8.txt:%s:CLAMP_TO_EDGE:0:%s' % (filt, fmt))
# ---- 2. extras ----
def four(): return [tex2d(T, c, c, 'NEAREST', 'CLAMP_TO_EDGE') for T, c in ((TEX, .125), (TEXB, .375), (TEXA, .625), (TEX, .875))]
case('units4_sum', dict(t0=(0,), t1=(1,), t2=(2,), t3=(3,)), 'uniform sampler2D t0; uniform sampler2D t1; uniform sampler2D t2; uniform sampler2D t3;',
     'gl_FragColor = (texture2D(t0, vec2(0.125)) + texture2D(t1, vec2(0.375)) + texture2D(t2, vec2(0.625)) + texture2D(t3, vec2(0.875)))*0.25;',
     lambda: [sum(x[c] for x in four())*.25 for c in range(4)], 2, 'four units, four sampler uniforms 0..3 (units 0,3 tex_4x4, 1 tex_4x4b, 2 tex_4x4a)',
     tex='unit0=2d:tex_4x4.txt:NEAREST:CLAMP_TO_EDGE;unit1=2d:tex_4x4b.txt:NEAREST:CLAMP_TO_EDGE;unit2=2d:tex_4x4a.txt:NEAREST:CLAMP_TO_EDGE;unit3=2d:tex_4x4.txt:NEAREST:CLAMP_TO_EDGE')
case('units4_scrambled', dict(t0=(3,), t1=(2,), t2=(1,), t3=(0,)), 'uniform sampler2D t0; uniform sampler2D t1; uniform sampler2D t2; uniform sampler2D t3;',
     'gl_FragColor = (texture2D(t0, vec2(0.125)) + texture2D(t1, vec2(0.375)) + texture2D(t2, vec2(0.625)) + texture2D(t3, vec2(0.875)))*0.25;',
     lambda: [sum(x[c] for x in [tex2d(T, c_, c_, 'NEAREST', 'CLAMP_TO_EDGE') for T, c_ in ((TEX, .125), (TEXA, .375), (TEXB, .625), (TEX, .875))])*.25 for c in range(4)], 2,
     'same textures, sampler uniforms permuted (t0=3,t1=2,t2=1,t3=0): unit 3 = tex_4x4, 2 = tex_4x4a, 1 = tex_4x4b, 0 = tex_4x4',
     tex='unit0=2d:tex_4x4.txt:NEAREST:CLAMP_TO_EDGE;unit1=2d:tex_4x4b.txt:NEAREST:CLAMP_TO_EDGE;unit2=2d:tex_4x4a.txt:NEAREST:CLAMP_TO_EDGE;unit3=2d:tex_4x4.txt:NEAREST:CLAMP_TO_EDGE')
case('tex1d_mirror', dict(tex1=(0,), u=(1.3, 0, 0, 0)), 'uniform sampler1D tex1; uniform vec4 u;', 'gl_FragColor = texture1D(tex1, u.x);', lambda: [v/255 for v in T1D[2]], 1,
     '1D nearest mirrored repeat: 1.3 -> 0.7 -> texel 2', tex='unit0=1d:tex1d_4.txt:NEAREST:MIRRORED_REPEAT')
case('tex3d_proj', dict(tex3=(0,), u=(0.5, 1.5, 1.5, 2.0)), 'uniform sampler3D tex3; uniform vec4 u;', 'gl_FragColor = texture3DProj(tex3, u);', lambda: [v/255 for v in T3D[1][1][0]], 1,
     'texture3DProj: (0.5,1.5,1.5)/2 = (0.25,0.75,0.75) -> texel x0 y1 z1', tex='unit0=3d:tex3d_2.txt:NEAREST:CLAMP_TO_EDGE')
case('cube_unnormalised', dict(cube=(0,), u=(-0.2, 7.0, 0.5, 0)), 'uniform samplerCube cube; uniform vec4 u;', 'gl_FragColor = textureCube(cube, u.xyz);', lambda: [v/255 for v in CUBE[2][1]], 1,
     'cube map with a long non-normalised direction: dominant +Y', tex='unit0=cube:cube.txt:NEAREST:CLAMP_TO_EDGE')
case('cube_two_units', dict(c=(0,), t=(1,), u=(1.0, 0.1, 0.1, 0.375)), 'uniform samplerCube c; uniform sampler2D t; uniform vec4 u;',
     'gl_FragColor = textureCube(c, u.xyz)*0.5 + texture2D(t, vec2(u.w))*0.5;', lambda: add(sc([v/255 for v in CUBE[0][1]], .5), sc(tex2d(TEXB, .375, .375, 'NEAREST', 'CLAMP_TO_EDGE'), .5)), 2,
     'cube on unit 0 and a 2D on unit 1 in the same shader', tex='unit0=cube:cube.txt:NEAREST:CLAMP_TO_EDGE;unit1=2d:tex_4x4b.txt:NEAREST:CLAMP_TO_EDGE')
case('tex_bias_no_mips', dict(tex=(0,), u=(0.3, 0.6, 3.0, 0)), 'uniform sampler2D tex; uniform vec4 u;', 'gl_FragColor = texture2D(tex, u.xy, u.z);', lambda: tex2d(TEX, .3, .6, 'LINEAR', 'CLAMP_TO_EDGE'), 4,
     'bias argument on a texture without mips (LINEAR): no effect', tex='unit0=2d:tex_4x4.txt:LINEAR:CLAMP_TO_EDGE')
case('cube_lod_frag', dict(cube=(0,)), 'uniform samplerCube cube;', 'gl_FragColor = textureCubeLod(cube, vec3(1.0, 0.1, 0.1), 0.0);', lambda: [v/255 for v in CUBE[0][1]], 1,
     'textureCubeLod in a fragment shader: expect compile error', tex='unit0=cube:cube.txt:NEAREST:CLAMP_TO_EDGE', kind='compile_reject_expected')
case('tex1d_lod_frag', dict(tex1=(0,)), 'uniform sampler1D tex1;', 'gl_FragColor = texture1DLod(tex1, 0.6, 0.0);', lambda: [v/255 for v in T1D[2]], 1,
     'texture1DLod in a fragment shader: expect compile error', tex='unit0=1d:tex1d_4.txt:NEAREST:CLAMP_TO_EDGE', kind='compile_reject_expected')
case('tex_nested_sample', dict(tex=(0,)), 'uniform sampler2D tex;', 'vec4 a = texture2D(tex, vec2(0.125, 0.125)); gl_FragColor = texture2D(tex, a.xy*0.0 + vec2(0.625, 0.375));',
     lambda: tex2d(TEX, .625, .375, 'NEAREST', 'CLAMP_TO_EDGE'), 1, 'dependent read whose coordinate depends (trivially) on an earlier sample; result is the second texel', tex=T4('NEAREST', 'CLAMP_TO_EDGE'))
# ---- 3. varyings from VBO vs array ----
exec(src[src.index("p = 16.5/32"):src.index("case('vary_color',")])
NR = planar((1.0, 0.0, 0.0), (0.6, 0.4, 0.0), (0.6, 0.0, 0.4))
for srcname in ('vbo', 'array'):
    case('vary_color_%s' % srcname, dict(), '', 'gl_FragColor = gl_Color;', lambda: bil(*VC), 3, 'gl_Color from %s attributes (planar corners)' % srcname, vtx=vs(color=VC) + ';source=' + srcname)
    case('vary_tc01_%s' % srcname, dict(), '', 'gl_FragColor = vec4(gl_TexCoord[0].st, gl_TexCoord[1].st*0.5);', lambda: bil(*TC[0])[:2] + [x*.5 for x in bil(*TC[1])[:2]], 3, 'texcoord 0 and 1 from %s attributes' % srcname, vtx=vs(tc0=TC[0], tc1=TC[1]) + ';source=' + srcname)
    case('vary_user_%s' % srcname, dict(), 'varying vec4 va; varying float vb;', 'gl_FragColor = vec4(va.xy, vb*0.5, va.w*0.25);',
         lambda: (lambda a, c: [a[0], a[1], (c[0]+c[1])*.5, a[3]*.25])(bil(*TC[1]), bil(*VC)), 4, 'user varyings (v_user.vert) from %s attributes' % srcname, vtx='vs=v_user.vert;' + vs(color=VC, tc1=TC[1]) + ';source=' + srcname)
    case('vary_normal_%s' % srcname, dict(), 'varying vec3 nrm;', 'vec3 n = normalize(nrm); gl_FragColor = vec4(n*0.5+0.5, 1.0);',
         lambda: (lambda v: (lambda l: [v[0]/l*.5+.5, v[1]/l*.5+.5, v[2]/l*.5+.5, 1])(math.sqrt(sum(x*x for x in v))))(bil(*[n+(0,) for n in NR])[:3]), 4, 'normal varying (v_nrm.vert) from %s attributes' % srcname, vtx='vs=v_nrm.vert;' + vs(n=[n+(0,) for n in NR]) + ';source=' + srcname)
# ---- 5. uniform types / matrices ----
def mulv(M, C_, R, v): return [sum(M[c*R + r]*v[c] for c in range(C_)) for r in range(R)]
case('uni_bool', dict(b=(1,)), 'uniform bool b;', 'gl_FragColor = b ? vec4(1.0, 0.0, 0.0, 1.0) : vec4(0.0, 1.0, 0.0, 1.0);', lambda: [1, 0, 0, 1], 1, 'bool uniform set with glUniform1i(1)')
case('uni_int_arith', dict(i=(7,)), 'uniform int i;', 'gl_FragColor = vec4(float(i*3)*0.01, float(i/2)*0.1, float(i-10)*-0.1, 1.0);', lambda: [.21, .3, .3, 1], 1, 'int uniform arithmetic: 21, 3, -3')
case('uni_ivec2', dict(v=(3, -4)), 'uniform ivec2 v;', 'gl_FragColor = vec4(float(v.x)*0.1, float(v.y)*-0.1, float(v.x*v.y)*-0.01, 1.0);', lambda: [.3, .4, .12, 1], 1, 'ivec2 uniform')
case('uni_bvec3', dict(v=(1, 0, 1)), 'uniform bvec3 v;', 'gl_FragColor = vec4(any(v) ? 1.0 : 0.0, all(v) ? 1.0 : 0.0, v.y ? 1.0 : 0.0, v.z ? 0.5 : 0.0);', lambda: [1, 0, 0, .5], 1, 'bvec3 uniform with any/all/select')
case('uni_struct', dict(s=(0.25, 0.5, 0.75, 1.0)), 'struct S { float a; vec3 b; }; uniform S s;', 'gl_FragColor = vec4(s.a, s.b.x, s.b.y, s.b.z*0.5);', lambda: [.25, .5, .75, .5], 1, 'uniform struct {float; vec3} (members s.a then s.b)')
case('uni_vec3_array_loop', dict(v=tuple(0.1*(k+1) for k in range(12))), 'uniform vec3 v[4];', 'vec3 s = vec3(0.0); for (int i = 0; i < 4; i++) s += v[i]; gl_FragColor = vec4(s*0.25, 1.0);',
     lambda: [sum(0.1*(3*i + c + 1) for i in range(4))*.25 for c in range(3)] + [1], 2, 'uniform vec3[4] summed in a loop (12 floats 0.1..1.2)')
case('uni_mat2_array_const', dict(m=(1.0, 0.0, 0.0, 1.0, 0.5, 0.25, -0.25, 0.5), u=(0.8, 0.4, 0, 0)), 'uniform mat2 m[2]; uniform vec4 u;', 'vec2 r = m[1]*u.xy; gl_FragColor = vec4(r, m[0][1][1], 1.0);',
     lambda: mulv((0.5, 0.25, -0.25, 0.5), 2, 2, (.8, .4)) + [1.0, 1], 2, 'uniform mat2[2], constant index 1 times vec2; m[0][1][1]=1')
M3 = (0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9)
case('uni_mat3_chain', dict(m=M3, n=(0.5, 0.0, 0.0, 0.0, 0.5, 0.0, 0.0, 0.0, 0.5), u=(1.0, 0.5, 0.25, 0)), 'uniform mat3 m; uniform mat3 n; uniform vec4 u;', 'vec3 v = m*(n*u.xyz); gl_FragColor = vec4(v, 1.0);',
     lambda: mulv(M3, 3, 3, [.5, .25, .125]) + [1], 3, 'mat3*(mat3*vec3) with a scaling matrix')
case('uni_mat3_transpose_120', dict(m=M3, u=(1.0, 0.5, 0.25, 0)), 'uniform mat3 m; uniform vec4 u;', 'vec3 v = transpose(m)*u.xyz; gl_FragColor = vec4(v, 1.0);',
     lambda: [sum(M3[r*3 + c]*[1, .5, .25][c] for c in range(3)) for r in range(3)] + [1], 3, '#version 120 transpose(mat3)*vec3', ver='120')
case('uni_outer_120', dict(c=(0.5, 0.25, 0.75, 0), r=(1.0, 0.5, 0.25, 0)), 'uniform vec4 c; uniform vec4 r;', 'mat3 o = outerProduct(c.xyz, r.xyz); gl_FragColor = vec4(o[1][2], o[2][0], o[0][1], 1.0);',
     lambda: [.75*.5, .5*.25, .25*1.0, 1], 2, '#version 120 outerProduct(vec3,vec3): m[col][row]=c[row]*r[col]', ver='120')
M23 = (0.1, 0.2, 0.3, 0.4, 0.5, 0.6)   # mat2x3: 2 columns, 3 rows
case('uni_mat2x3_120', dict(m=M23, u=(0.5, 0.25, 0, 0)), 'uniform mat2x3 m; uniform vec4 u;', 'vec3 v = m*u.xy; gl_FragColor = vec4(v, 1.0);', lambda: mulv(M23, 2, 3, [.5, .25]) + [1], 2, '#version 120 non-square mat2x3 * vec2 -> vec3', ver='120')
M32 = (0.1, 0.2, 0.3, 0.4, 0.5, 0.6)   # mat3x2: 3 columns, 2 rows
case('uni_mat3x2_120', dict(m=M32, u=(0.5, 0.25, 1.0, 0)), 'uniform mat3x2 m; uniform vec4 u;', 'vec2 v = m*u.xyz; gl_FragColor = vec4(v, 0.0, 1.0);', lambda: mulv(M32, 3, 2, [.5, .25, 1.0]) + [0, 1], 2, '#version 120 mat3x2 * vec3 -> vec2', ver='120')
M34 = tuple(0.05*(i+1) for i in range(12))   # mat3x4: 3 columns, 4 rows
case('uni_mat3x4_120', dict(m=M34, u=(1.0, 0.5, 0.25, 0)), 'uniform mat3x4 m; uniform vec4 u;', 'gl_FragColor = m*u.xyz;', lambda: mulv(M34, 3, 4, [1.0, .5, .25]), 3, '#version 120 mat3x4 * vec3 -> vec4', ver='120')
case('uni_vec2_array_swizzle', dict(v=(0.1, 0.2, 0.3, 0.4, 0.5, 0.6)), 'uniform vec2 v[3];', 'gl_FragColor = vec4(v[2].yx, v[0].y, v[1].x);', lambda: [.6, .5, .2, .3], 1, 'uniform vec2[3] constant index + swizzle')
# ---- emit ----
# ======== arith3b: depth / frag builtins, built-in state, sequences, DXT (fork F, Dec 19) ========
SEQ = {}      # case name -> sequence column (semicolon separated steps: prog:NAME | fixed | draw | read)
DEPTH = {}    # case name -> expected depth at the pixel (also written to the note; colour column carries the colour)
def case_b(name, decl, body, ref, tol, note, seq=None, **kw):
    case(name, dict(), decl, body, ref, tol, note, **kw)
    if seq: SEQ[name] = seq
# gl_FragCoord / FrontFacing / FragDepth / PointCoord.  Quad is z=0 in the default ortho => window z 0.5, FragCoord.w = 1.
case_b('fragcoord_xy', '', 'gl_FragColor = vec4(gl_FragCoord.xy/32.0, 0.0, 1.0);', lambda: [16.5/32, 16.5/32, 0, 1], 2, 'gl_FragCoord.xy at pixel (16,16) = (16.5,16.5)')
case_b('fragcoord_zw', '', 'gl_FragColor = vec4(gl_FragCoord.z, gl_FragCoord.w, 0.0, 1.0);', lambda: [0.5, 1.0, 0, 1], 3, 'gl_FragCoord.z = 0.5 (quad at z=0, default depth range), .w = 1/w = 1 (orthographic)')
case_b('fragcoord_pixel_edges', '', 'gl_FragColor = vec4(fract(gl_FragCoord.x), fract(gl_FragCoord.y), 0.0, 1.0);', lambda: [0.5, 0.5, 0, 1], 1, 'pixel centres are at .5')
for px_ in ((0, 0), (31, 31)):
    case_b('fragcoord_corner_%d_%d' % px_, '', 'gl_FragColor = vec4(gl_FragCoord.xy/32.0, 0.0, 1.0);', (lambda p=px_: [(p[0]+.5)/32, (p[1]+.5)/32, 0, 1]), 2, 'gl_FragCoord.xy at corner pixel %s' % (px_,), pixel='%d,%d' % px_)
case_b('frontfacing_front', '', 'gl_FragColor = gl_FrontFacing ? vec4(1.0, 0.0, 0.0, 1.0) : vec4(0.0, 1.0, 0.0, 1.0);', lambda: [1, 0, 0, 1], 1, 'default winding: front facing')
case_b('frontfacing_back', '', 'gl_FragColor = gl_FrontFacing ? vec4(1.0, 0.0, 0.0, 1.0) : vec4(0.0, 1.0, 0.0, 1.0);', lambda: [0, 1, 0, 1], 1, 'quad drawn with reversed winding (kind=backface): not front facing', kind='backface')
case_b('fragdepth_const', '', 'gl_FragColor = vec4(0.0, 0.0, 1.0, 1.0); gl_FragDepth = 0.25;', lambda: [0, 0, 1, 1], 1, 'gl_FragDepth = 0.25 -> expected depth readback 0.25 (16-bit 16384) at (16,16)')
DEPTH['fragdepth_const'] = 0.25
case_b('fragdepth_fragcoord_x', '', 'gl_FragColor = vec4(0.0, 0.0, 1.0, 1.0); gl_FragDepth = gl_FragCoord.x/32.0;', lambda: [0, 0, 1, 1], 1, 'gl_FragDepth = x/32 -> expected depth (16.5/32)=0.515625 at (16,16)')
DEPTH['fragdepth_fragcoord_x'] = 16.5/32
case_b('fragdepth_not_written_branch', '', 'gl_FragColor = vec4(0.0, 1.0, 1.0, 1.0); if (gl_FragCoord.x < 8.0) gl_FragDepth = 0.1;', lambda: [0, 1, 1, 1], 1, 'gl_FragDepth written only in a branch not taken at (16,16): depth = interpolated 0.5', ver=None)
DEPTH['fragdepth_not_written_branch'] = 0.5
case_b('pointcoord_120', '', 'gl_FragColor = vec4(gl_PointCoord, 0.0, 1.0);', lambda: [0.53125, 0.53125, 0, 1], 6, 'gl_PointCoord (#version 120) in a 16-pixel point centred on (16,16): (16.5-8)/16 = 0.53125; kind=point,size=16', ver='120', kind='point,size=16')
# built-in state read from the fragment shader (state= keys in the vertex field; values are comma lists)
def st(**k): return ';'.join('%s=%s' % (n, ','.join(x if isinstance(x, str) else repr(float(x)) for x in v)) for n, v in k.items())
FOG = ('linear', 0.35, 2.0, 6.0, 0.1, 0.2, 0.3, 0.4)   # mode(GL_LINEAR=1.0 enum is harness-defined), density, start, end, rgba
case_b('state_fog_params', '', 'gl_FragColor = vec4(gl_Fog.density, gl_Fog.start*0.1, gl_Fog.end*0.1, gl_Fog.scale);', lambda: [0.35, 0.2, 0.6, 1/(6.0-2.0)], 2, 'gl_Fog.density/start/end/scale from state fog= (linear: scale = 1/(end-start) = 0.25)', vtx=st(fog=FOG))
case_b('state_fog_color', '', 'gl_FragColor = gl_Fog.color;', lambda: [0.1, 0.2, 0.3, 0.4], 1, 'gl_Fog.color from state fog=', vtx=st(fog=FOG))
LIGHT = (0.0, 0.0, 1.0, 0.0,  0.1, 0.2, 0.3, 1.0,  0.5, 0.6, 0.7, 1.0,  0.9, 0.8, 0.7, 1.0)   # pos, amb, dif, spc
for nm_, sl, lab in (('ambient', slice(4, 8), 'ambient'), ('diffuse', slice(8, 12), 'diffuse'), ('specular', slice(12, 16), 'specular'), ('position', slice(0, 4), 'position')):
    case_b('state_light0_' + nm_, '', 'gl_FragColor = gl_LightSource[0].%s;' % lab, (lambda sl=sl: list(LIGHT[sl])), 1, 'gl_LightSource[0].%s from state light0= (identity modelview, so eye-space position = given)' % lab, vtx=st(light0=LIGHT))
MAT = (0.2, 0.3, 0.4, 1.0,  0.6, 0.5, 0.4, 1.0,  0.9, 0.9, 0.1, 1.0,  32.0)   # amb dif spc shininess
case_b('state_material_diffuse', '', 'gl_FragColor = gl_FrontMaterial.diffuse;', lambda: list(MAT[4:8]), 1, 'gl_FrontMaterial.diffuse from state mat=', vtx=st(mat=MAT))
case_b('state_material_shininess', '', 'gl_FragColor = vec4(gl_FrontMaterial.shininess/64.0, gl_FrontMaterial.ambient.xy, 1.0);', lambda: [0.5, 0.2, 0.3, 1], 2, 'gl_FrontMaterial.shininess = 32 and ambient from state mat=', vtx=st(mat=MAT))
case_b('state_clipplane0', '', 'gl_FragColor = gl_ClipPlane[0]*0.5 + 0.5;', lambda: [0.9, 0.5, 0.25, 0.65], 2, 'gl_ClipPlane[0] = (0.8, 0.0, -0.5, 0.3) from state clip0= (identity modelview): *0.5+0.5', vtx=st(clip0=(0.8, 0.0, -0.5, 0.3)))
# shader / fixed-function sequences (sequence column; steps run in order, last draw is read back)
case_b('seq_red', '', 'gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0);', lambda: [1, 0, 0, 1], 1, 'program red alone (building block for sequences)')
case_b('seq_green', '', 'gl_FragColor = vec4(0.0, 1.0, 0.0, 1.0);', lambda: [0, 1, 0, 1], 1, 'program green (building block)')
case_b('seq_two_programs', '', 'gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0);', lambda: [0, 1, 0, 1], 1, 'red program draw, then green program draw: read back = green', seq='prog:c_seq_red;draw;prog:c_seq_green;draw')
case_b('seq_program_then_fixed', '', 'gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0);', lambda: [1, 1, 1, 1], 1, 'program draw, then fixed function (current colour default white, no texture, no lighting): read back = white (assumes harness default colour 1,1,1,1)', seq='prog:c_seq_red;draw;fixed;draw')
case_b('seq_fixed_then_program', '', 'gl_FragColor = vec4(0.0, 1.0, 0.0, 1.0);', lambda: [0, 1, 0, 1], 1, 'fixed function draw, then program green: read back = green', seq='fixed;draw;prog:c_seq_green;draw')
case_b('seq_program_rebind', '', 'gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0);', lambda: [1, 0, 0, 1], 1, 'red, green, red again: read back = red (re-binding a used program)', seq='prog:c_seq_red;draw;prog:c_seq_green;draw;prog:c_seq_red;draw')
case_b('seq_fixed_read_between', '', 'gl_FragColor = vec4(0.0, 1.0, 0.0, 1.0);', lambda: [0, 1, 0, 1], 1, 'program green drawn after a read of the previous fixed draw: read back after the last draw = green', seq='fixed;draw;read;prog:c_seq_green;draw')
# DXT (the driver compresses on upload: solid 565-exact colours so DXT1/DXT5 encode exactly; field 6 is the internal format)
for fmt_, nm_, data in (('COMPRESSED_RGB_S3TC_DXT1_EXT', 'dxt1', 'tex_solid_red.txt'), ('COMPRESSED_RGBA_S3TC_DXT5_EXT', 'dxt5', 'tex_solid_grn_a128.txt')):
    col = (1.0, 0.0, 0.0, 1.0) if nm_ == 'dxt1' else (0.0, 1.0, 0.0, 128/255)
    for filt in ('NEAREST', 'LINEAR'):
        case_b('fmt_%s_%s' % (nm_, filt.lower()), 'uniform sampler2D tex;', 'gl_FragColor = texture2D(tex, gl_TexCoord[0].st);', (lambda col=col: list(col)), 2, '%s solid colour texture (%s), %s: exact colours expected (uploaded as RGBA8 data, compressed by the driver)' % (fmt_, data, filt), tex='unit0=2d:%s:%s:CLAMP_TO_EDGE:0:%s' % (data, filt, fmt_))
for c_ in C:
    if c_['name'] == 'uni_struct': c_['kind'] = 'stock_limitation'; c_['note'] += ' [stock bug #370: stock returns (255,255,255,0); head correct]'
exec(src[src.index("# ---------- emit ----------"):].replace("'arith2/%s","'arith3/%s").replace("fn = 'b_%s.frag'","fn = 'c_%s.frag'"))

# ---- arith3b extras: depth column, sequence column, extra texture files ----
def _w(fn, hdr, lines): open(fn, 'w').write('# ' + hdr + '\n' + '\n'.join(lines) + '\n')
_w('tex_4x4a.txt', '4x4 RGBA8 with varying alpha (format tests)', [' '.join('%d,%d,%d,%d' % p for p in row) for row in TEXA])
_w('tex_solid_red.txt', '4x4 solid (255,0,0,255): DXT1 exact', [' '.join(['255,0,0,255'] * 4)] * 4)
_w('tex_solid_grn_a128.txt', '4x4 solid (0,255,0,128): DXT5 exact', [' '.join(['0,255,0,128'] * 4)] * 4)
L = open('manifest.tsv').read().splitlines()
out = [L[0] + '\tsequence\texpected_depth']
for l in L[1:]:
    nm = l.split('\t')[0].split('/')[-1][2:-5]
    out.append(l + '\t%s\t%s' % (SEQ.get(nm, '-'), ('%.6f' % DEPTH[nm]) if nm in DEPTH else '-'))
open('manifest.tsv', 'w').write('\n'.join(out) + '\n')
print('manifest: %d rows incl. sequence/depth columns' % (len(out) - 1))
