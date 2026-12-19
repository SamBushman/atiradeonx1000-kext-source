#!/usr/bin/env python3
"""Arithmetic/texture/derivative/discard/varying/loop/array/precision shaders, layer 2 (fork F, Dec 19; request: G).
Same idea as ../arith (CPU double-precision expected values, per-case 8-bit tolerance) with extra manifest columns:
 file  uniforms  expected_rgba  expected_rgba8  tolerance_8bit  note  pixel  textures  vertex  kind
HARNESS CONTRACT (glslexec-style): 32x32 viewport, one quad covering it, origin lower-left, default per-vertex texcoord0 = (x,y) of the corner
 in [0,1] (so pixel (px,py) centre sees tc0 = ((px+.5)/32,(py+.5)/32); default pixel = 16,16 -> 0.515625). Default colour white, normal (0,0,1),
 other texcoords 0. Clear colour 0.1,0.2,0.3,0.4 (= 26,51,77,102). Fixed-function vertex pipeline unless the `vertex` column names a vs=.
 pixel     : x,y of the pixel to read (default 16,16).
 uniforms  : name=v1,v2,..; float/vec/mat as before, int/sampler as plain ints; ARRAY uniforms: all elements in order (glUniform1fv/4fv count N).
 textures  : `unitK=TARGET:FILE:FILTER:WRAP[:LODBIAS]` ; TARGET 2d|1d|3d|cube ; FILTER NEAREST|LINEAR|NEAREST_MIPMAP_NEAREST|LINEAR_MIPMAP_LINEAR (min=mag base filter: NEAREST/LINEAR);
             WRAP CLAMP_TO_EDGE|REPEAT|MIRRORED_REPEAT (all axes). Data files in this dir (RGBA8, row 0 = first uploaded row = t in [0,1/h)), format in each file header.
             Mipmapped file: every level uploaded explicitly (no glGenerateMipmap), base level max.
 vertex    : `vs=FILE;color=c00|c10|c11|c01;tc0=..;tc1=..;n=..` corner order (0,0),(1,0),(1,1),(0,1), each corner `a,b,c,d`.
 kind      : stock_limitation = known stock-driver bug (#365 #366 #367 #361): off-tolerance on stock is expected, head must equal stock;  value = shader must compile and expected values apply;  compile_reject_expected = 1.10/1.20 rules say compile/link error (report the error, pixels only if accepted).
Expected = double precision; where noted, float32 sequence emulated.  GLSL 1.10 unless the case lists #version 120."""
import math, os, struct, functools
def f32(x): return struct.unpack('f', struct.pack('f', x))[0]
def clamp(x): return max(0.0, min(1.0, x))
def fract(x): return x - math.floor(x)
def U2S(d): return ';'.join('%s=%s' % (k, ','.join('%g' % x for x in v)) for k, v in d.items()) or '-'
U = 'uniform vec4 u; uniform vec4 w;'
C = []
def case(name, unif, decl, body, ref, tol, note, ver=None, tex='-', vtx='-', pixel='16,16', kind='value'):
    C.append(dict(name=name, unif=unif, decl=decl, body=body, ref=ref, tol=tol, note=note, ver=ver, tex=tex, vtx=vtx, pixel=pixel, kind=kind))
# ---------- texture data ----------
TEX = [[((r*64+c*16) % 256, (c*64+r*16+7) % 256, (r*c*13+5) % 256, 255) for c in range(4)] for r in range(4)]   # = ../arith/tex_4x4.txt
TEXB = [[((c*85) % 256, (r*85) % 256, 255-c*60, 255) for c in range(4)] for r in range(4)]
T1D = [(255, 0, 0, 255), (0, 255, 0, 255), (0, 0, 255, 255), (255, 255, 0, 255)]
T3D = [[[(x*255, y*255, z*255, 255) for x in range(2)] for y in range(2)] for z in range(2)]   # T3D[z][y][x]
MIP = [(200, 0, 0, 255), (0, 200, 0, 255), (0, 0, 200, 255), (200, 200, 0, 255)]   # level0 8x8 .. level3 1x1, each solid
CUBE = [('+X', (255, 0, 0, 255)), ('-X', (128, 0, 0, 255)), ('+Y', (0, 255, 0, 255)), ('-Y', (0, 128, 0, 255)), ('+Z', (0, 0, 255, 255)), ('-Z', (0, 0, 128, 255))]
def wrapi(i, n, mode):
    if mode == 'CLAMP_TO_EDGE': return max(0, min(n-1, i))
    if mode == 'REPEAT': return i % n
    if mode == 'MIRRORED_REPEAT':
        i = i % (2*n); return i if i < n else 2*n-1-i
def wrapc(s, mode):   # coordinate wrap for NEAREST
    if mode == 'REPEAT': return fract(s)
    if mode == 'MIRRORED_REPEAT':
        s = s % 2.0; return s if s <= 1 else 2-s
    return max(0.0, min(1.0, s))
def px(t, r, c): return [v/255 for v in t[r][c]]
def tex2d(T, s, t, filt, wrap):
    h = len(T); wd = len(T[0])
    if filt == 'NEAREST':
        s = wrapc(s, wrap); t = wrapc(t, wrap)
        return px(T, min(h-1, int(t*h)), min(wd-1, int(s*wd)))
    u = s*wd-0.5; v = t*h-0.5; i0 = math.floor(u); j0 = math.floor(v); a = u-i0; b = v-j0
    out = [0]*4
    for (dj, wj) in ((0, 1-b), (1, b)):
        for (di, wi) in ((0, 1-a), (1, a)):
            p = px(T, wrapi(j0+dj, h, wrap), wrapi(i0+di, wd, wrap))
            out = [o+wi*wj*q for o, q in zip(out, p)]
    return out
def sc(l, k): return [x*k for x in l]
def add(a, b): return [x+y for x, y in zip(a, b)]
T4 = lambda f, wr, F='tex_4x4.txt': 'unit0=2d:%s:%s:%s' % (F, f, wr)
# ---------- 1. texture sampling ----------
def tcase(name, filt, wrap, s, t, note, tol=None):
    case('tex_%s' % name, dict(tex=(0,), u=(s, t, 0, 0)), 'uniform sampler2D tex; uniform vec4 u;', 'gl_FragColor = texture2D(tex, u.xy);',
         lambda: tex2d(TEX, s, t, filt, wrap), tol or (1 if filt == 'NEAREST' else 4), note + ' [%s %s coord (%g,%g)]' % (filt, wrap, s, t), tex=T4(filt, wrap))
tcase('lin_clamp', 'LINEAR', 'CLAMP_TO_EDGE', 0.3, 0.6, 'bilinear inside the 4x4 grid: u=0.7,v=1.9 in texel space')
tcase('lin_clamp_outside', 'LINEAR', 'CLAMP_TO_EDGE', -0.2, 1.3, 'coords outside [0,1] clamp to the edge texel (3,0 corner)')
tcase('lin_repeat_edge', 'LINEAR', 'REPEAT', 0.05, 0.95, 'bilinear across the wrap seam in both axes')
tcase('lin_mirror', 'LINEAR', 'MIRRORED_REPEAT', 1.1, 0.3, 'bilinear, s past 1 mirrored')
tcase('near_repeat', 'NEAREST', 'REPEAT', 1.375, -0.625, 'nearest, repeat: col=floor(5.5)%4=1 row=floor(-2.5)%4=1')
tcase('near_mirror', 'NEAREST', 'MIRRORED_REPEAT', 1.375, 0.125, 'nearest, mirrored repeat: s->0.625 col 2')
tcase('near_clamp_neg', 'NEAREST', 'CLAMP_TO_EDGE', -0.5, 2.0, 'nearest clamp-to-edge: col 0 row 3')
case('tex_proj3', dict(tex=(0,), u=(0.6, 0.2, 2.0, 0)), 'uniform sampler2D tex; uniform vec4 u;', 'gl_FragColor = texture2DProj(tex, vec3(u.x, u.y, u.z));',
     lambda: tex2d(TEX, .3, .1, 'NEAREST', 'CLAMP_TO_EDGE'), 1, 'texture2DProj vec3: (s,t)/p = (0.3,0.1)', tex=T4('NEAREST', 'CLAMP_TO_EDGE'), kind='stock_limitation')
case('tex_proj4', dict(tex=(0,), u=(1.5, 2.5, 0.0, 2.0)), 'uniform sampler2D tex; uniform vec4 u;', 'gl_FragColor = texture2DProj(tex, u);',
     lambda: tex2d(TEX, .75, 1.25, 'NEAREST', 'CLAMP_TO_EDGE'), 1, 'texture2DProj vec4: (s,t)/q = (0.75,1.25) clamps to row 3 col 3', tex=T4('NEAREST', 'CLAMP_TO_EDGE'))
case('tex_proj_linear', dict(tex=(0,), u=(0.9, 0.45, 0.0, 1.5)), 'uniform sampler2D tex; uniform vec4 u;', 'gl_FragColor = texture2DProj(tex, u);',
     lambda: tex2d(TEX, .6, .3, 'LINEAR', 'CLAMP_TO_EDGE'), 4, 'texture2DProj vec4 with LINEAR: (0.6,0.3)', tex=T4('LINEAR', 'CLAMP_TO_EDGE'))
# mipmapped 8x8: each level solid; lambda = log2(8 texels / 32 px) = -2 + bias (quad 32x32, tc0 0..1)
MIPT = lambda f: 'unit0=2d:mip8.txt:%s:CLAMP_TO_EDGE' % f
def mcase(name, bias, filt, lv, note, tol=1, kind='value'):
    ref = lambda: [MIP[lv[0]][c]/255 if isinstance(lv, tuple) else 0 for c in range(4)]
    if isinstance(lv, tuple) and len(lv) == 3:
        ref = lambda: [(MIP[lv[0]][c]*(1-lv[2])+MIP[lv[1]][c]*lv[2])/255 for c in range(4)]
    case('mip_%s' % name, dict(tex=(0,), u=(bias, 0, 0, 0)), 'uniform sampler2D tex; uniform vec4 u;', 'gl_FragColor = texture2D(tex, gl_TexCoord[0].st, u.x);', ref, tol, note + ' (lambda=-2+bias=%g)' % (bias-2), tex=MIPT(filt))
mcase('bias0_L0', 0.0, 'NEAREST_MIPMAP_NEAREST', (0,), 'magnification: base level 0 (200,0,0)')
mcase('bias2_L0', 2.0, 'NEAREST_MIPMAP_NEAREST', (0,), 'lambda 0 -> level 0')
mcase('bias3_L1', 3.0, 'NEAREST_MIPMAP_NEAREST', (1,), 'level 1 (0,200,0)')
mcase('bias4_L2', 4.0, 'NEAREST_MIPMAP_NEAREST', (2,), 'level 2 (0,0,200)')
mcase('bias5_L3', 5.0, 'NEAREST_MIPMAP_NEAREST', (3,), 'level 3 1x1 (200,200,0)')
mcase('bias9_clampL3', 9.0, 'NEAREST_MIPMAP_NEAREST', (3,), 'lambda past last level clamps to level 3')
mcase('lin_bias25_L0L1', 2.5, 'LINEAR_MIPMAP_LINEAR', (0, 1, 0.5), 'trilinear lambda 0.5 = (100,100,0)', tol=12)
mcase('lin_bias45_L2L3', 4.5, 'LINEAR_MIPMAP_LINEAR', (2, 3, 0.5), 'trilinear lambda 2.5 = (100,100,100)', tol=12)
mcase('neg_bias', -4.0, 'NEAREST_MIPMAP_NEAREST', (0,), 'negative bias stays at level 0')
case('mip_no_bias_arg', dict(tex=(0,)), 'uniform sampler2D tex;', 'gl_FragColor = texture2D(tex, gl_TexCoord[0].st*vec2(4.0,4.0));',
     lambda: [200/255, 0, 0, 1], 1, 'no bias arg, tc*4 -> lambda = log2(1)=0 -> level 0 (texels/pixel = 32*4... 8*4/32 = 1)', tex=MIPT('NEAREST_MIPMAP_NEAREST'))
case('mip_lod_frag', dict(tex=(0,)), 'uniform sampler2D tex;', 'gl_FragColor = texture2DLod(tex, gl_TexCoord[0].st, 2.0);',
     lambda: [MIP[2][c]/255 for c in range(4)], 1, 'texture2DLod in a FRAGMENT shader: not in GLSL 1.10/1.20 (vertex only) -> expect compile error; values if accepted: level 2', tex=MIPT('NEAREST_MIPMAP_NEAREST'), kind='compile_reject_expected')
case('mip_lod_arb', dict(tex=(0,)), 'uniform sampler2D tex;', 'gl_FragColor = texture2DLodARB(tex, gl_TexCoord[0].st, 3.0);',
     lambda: [MIP[3][c]/255 for c in range(4)], 1, 'GL_ARB_shader_texture_lod texture2DLodARB (extension line in source); expect compile error if unsupported; level 3', tex=MIPT('NEAREST_MIPMAP_NEAREST'), kind='compile_reject_expected')
C[-1]['decl'] = '#extension GL_ARB_shader_texture_lod : enable\nuniform sampler2D tex;'
case('mip_projlod_frag', dict(tex=(0,)), 'uniform sampler2D tex;', 'gl_FragColor = texture2DProjLod(tex, vec3(gl_TexCoord[0].st*2.0, 2.0), 1.0);',
     lambda: [MIP[1][c]/255 for c in range(4)], 1, 'texture2DProjLod in fragment: expect compile error; level 1 if accepted', tex=MIPT('NEAREST_MIPMAP_NEAREST'), kind='compile_reject_expected')
# 1D / 3D / cube
case('tex1d_nearest', dict(tex1=(0,), u=(0.6, 0, 0, 0)), 'uniform sampler1D tex1; uniform vec4 u;', 'gl_FragColor = texture1D(tex1, u.x);',
     lambda: [v/255 for v in T1D[2]], 1, '1D nearest s=0.6 -> texel 2 (0,0,255)', tex='unit0=1d:tex1d_4.txt:NEAREST:CLAMP_TO_EDGE')
case('tex1d_linear', dict(tex1=(0,), u=(0.5, 0, 0, 0)), 'uniform sampler1D tex1; uniform vec4 u;', 'gl_FragColor = texture1D(tex1, u.x);',
     lambda: [(T1D[1][c]+T1D[2][c])/2/255 for c in range(4)], 3, '1D linear s=0.5 -> halfway texels 1,2 = (0,.5,.5)', tex='unit0=1d:tex1d_4.txt:LINEAR:CLAMP_TO_EDGE')
case('tex1d_repeat', dict(tex1=(0,), u=(1.1, 0, 0, 0)), 'uniform sampler1D tex1; uniform vec4 u;', 'gl_FragColor = texture1D(tex1, u.x);',
     lambda: [v/255 for v in T1D[0]], 1, '1D nearest repeat s=1.1 -> 0.1 -> texel 0', tex='unit0=1d:tex1d_4.txt:NEAREST:REPEAT')
case('tex1d_proj', dict(tex1=(0,), u=(1.8, 0, 0, 2.0)), 'uniform sampler1D tex1; uniform vec4 u;', 'gl_FragColor = texture1DProj(tex1, u.xw);',
     lambda: [v/255 for v in T1D[3]], 1, 'texture1DProj vec2: 1.8/2.0 = 0.9 -> texel 3 (255,255,0)', tex='unit0=1d:tex1d_4.txt:NEAREST:CLAMP_TO_EDGE')
case('tex3d_nearest', dict(tex3=(0,), u=(0.25, 0.75, 0.75, 0)), 'uniform sampler3D tex3; uniform vec4 u;', 'gl_FragColor = texture3D(tex3, u.xyz);',
     lambda: [v/255 for v in T3D[1][1][0]], 1, '3D nearest (0.25,0.75,0.75) -> texel x=0 y=1 z=1 = (0,255,255)', tex='unit0=3d:tex3d_2.txt:NEAREST:CLAMP_TO_EDGE')
case('tex3d_linear_centre', dict(tex3=(0,), u=(0.5, 0.5, 0.5, 0)), 'uniform sampler3D tex3; uniform vec4 u;', 'gl_FragColor = texture3D(tex3, u.xyz);',
     lambda: [.5, .5, .5, 1], 3, '3D trilinear at centre = mean of 8 texels = (127.5,127.5,127.5)', tex='unit0=3d:tex3d_2.txt:LINEAR:CLAMP_TO_EDGE')
case('tex3d_linear_x', dict(tex3=(0,), u=(0.375, 0.25, 0.25, 0)), 'uniform sampler3D tex3; uniform vec4 u;', 'gl_FragColor = texture3D(tex3, u.xyz);',
     lambda: [0.25, 0.0, 0.0, 1], 4, '3D linear: s=0.375 -> u=0.25 (weight .25 on x=1) ; t,r=.25 -> y,z clamp to 0 => (0.25,0,0)', tex='unit0=3d:tex3d_2.txt:LINEAR:CLAMP_TO_EDGE')
for (nm, d, fi) in (('posx', (1, .2, .1), 0), ('negx', (-1, .1, -.2), 1), ('posy', (.1, 1, .3), 2), ('negy', (-.1, -1, .3), 3), ('posz', (.2, -.3, 1), 4), ('negz', (.2, .3, -1), 5)):
    case('cube_%s' % nm, dict(cube=(0,), u=d+(0,)), 'uniform samplerCube cube; uniform vec4 u;', 'gl_FragColor = textureCube(cube, u.xyz);',
         (lambda fi=fi: [v/255 for v in CUBE[fi][1]]), 1, 'cube map, dominant axis %s (solid face colour)' % CUBE[fi][0], tex='unit0=cube:cube.txt:NEAREST:CLAMP_TO_EDGE')
case('cube_linear_face_centre', dict(cube=(0,), u=(0.05, 1.0, 0.05, 0)), 'uniform samplerCube cube; uniform vec4 u;', 'gl_FragColor = textureCube(cube, u.xyz);',
     lambda: [0, 1, 0, 1], 2, 'cube LINEAR near centre of +Y face (solid -> unchanged)', tex='unit0=cube:cube.txt:LINEAR:CLAMP_TO_EDGE')
case('tex_two_units', dict(t0=(0,), t1=(1,), u=(0.125, 0.375, 0.625, 0.875)), 'uniform sampler2D t0; uniform sampler2D t1; uniform vec4 u;',
     'gl_FragColor = texture2D(t0, u.xy)*0.5 + texture2D(t1, u.zw)*0.5;',
     lambda: add(sc(tex2d(TEX, .125, .375, 'NEAREST', 'CLAMP_TO_EDGE'), .5), sc(tex2d(TEXB, .625, .875, 'NEAREST', 'CLAMP_TO_EDGE'), .5)), 2, 'two units, two different textures (tex_4x4 / tex_4x4b), nearest',
     tex='unit0=2d:tex_4x4.txt:NEAREST:CLAMP_TO_EDGE;unit1=2d:tex_4x4b.txt:NEAREST:CLAMP_TO_EDGE')
case('tex_two_units_swapped', dict(t0=(1,), t1=(0,), u=(0.125, 0.375, 0.625, 0.875)), 'uniform sampler2D t0; uniform sampler2D t1; uniform vec4 u;',
     'gl_FragColor = texture2D(t0, u.xy)*0.5 + texture2D(t1, u.zw)*0.5;',
     lambda: add(sc(tex2d(TEXB, .125, .375, 'NEAREST', 'CLAMP_TO_EDGE'), .5), sc(tex2d(TEX, .625, .875, 'NEAREST', 'CLAMP_TO_EDGE'), .5)), 2, 'same shader, sampler uniforms swapped (t0=1,t1=0)',
     tex='unit0=2d:tex_4x4.txt:NEAREST:CLAMP_TO_EDGE;unit1=2d:tex_4x4b.txt:NEAREST:CLAMP_TO_EDGE')
case('tex_unit_mixed_targets', dict(a=(0,), b=(1,), u=(0.3, 0.6, 0, 0)), 'uniform sampler2D a; uniform sampler1D b; uniform vec4 u;',
     'gl_FragColor = texture2D(a, u.xy)*0.5 + texture1D(b, u.y)*0.5;',
     lambda: add(sc(tex2d(TEX, .3, .6, 'NEAREST', 'CLAMP_TO_EDGE'), .5), sc([v/255 for v in T1D[2]], .5)), 2, '2D on unit 0 and 1D on unit 1 in one shader',
     tex='unit0=2d:tex_4x4.txt:NEAREST:CLAMP_TO_EDGE;unit1=1d:tex1d_4.txt:NEAREST:CLAMP_TO_EDGE')
case('tex_in_loop', dict(tex=(0,), u=(0.25, 0, 0, 0)), 'uniform sampler2D tex; uniform vec4 u;',
     'float s = 0.0; for (int i = 0; i < 4; i++) s += texture2D(tex, vec2((float(i)+0.5)*u.x, 0.125)).x; gl_FragColor = vec4(s*0.25, 0.0, 0.0, 1.0);',
     lambda: [sum(TEX[0][i][0] for i in range(4))/255*.25, 0, 0, 1], 2, 'sampler in an unrolled loop, coord from the counter (row 0 reds 0,16,32,48)', tex=T4('NEAREST', 'CLAMP_TO_EDGE'))
case('tex_in_loop_const_coord', dict(tex=(0,), u=(0.5, 0, 0, 0)), 'uniform sampler2D tex; uniform vec4 u;',
     'vec4 s = vec4(0.0); for (int i = 0; i < 4; i++) s += texture2D(tex, vec2(0.625, 0.375))*u.x; gl_FragColor = s*0.5;',
     lambda: sc(px(TEX, 1, 2), .5*.5*4), 2, 'sampler in loop with loop-invariant coordinate, accumulate 4x', tex=T4('NEAREST', 'CLAMP_TO_EDGE'))
case('tex_in_loop_2d', dict(tex=(0,)), 'uniform sampler2D tex;',
     'float s = 0.0; for (int j = 0; j < 4; j++) for (int i = 0; i < 4; i++) s += texture2D(tex, vec2((float(i)+0.5)*0.25, (float(j)+0.5)*0.25)).y; gl_FragColor = vec4(s*0.0625, 0.0, 0.0, 1.0);',
     lambda: [sum(TEX[j][i][1] for j in range(4) for i in range(4))/255*.0625, 0, 0, 1], 2, 'nested loops sampling all 16 texels, mean of green channel', tex=T4('NEAREST', 'CLAMP_TO_EDGE'))
# ---------- 2. derivatives (tc0 = 0..1 over 32 px => 1/32 per pixel; quad 2x2 differences, pixel 16 even so pair (16,17)) ----------
S = 16.5/32
case('dfdx_texcoord', dict(u=(0, 0, 0, 0), w=(0, 0, 0, 0)), U,
     'float s = gl_TexCoord[0].s; float t = gl_TexCoord[0].t; gl_FragColor = vec4(dFdx(s)*16.0, dFdy(t)*16.0, dFdy(s)*16.0+0.25, dFdx(t)*16.0+0.75);',
     lambda: [.5, .5, .25, .75], 6, 'dFdx(s)=1/32 -> .5; dFdy(t) -> .5; cross terms 0')
case('fwidth_texcoord', dict(u=(0, 0, 0, 0), w=(0, 0, 0, 0)), U,
     'gl_FragColor = vec4(fwidth(gl_TexCoord[0].s)*16.0, fwidth(gl_TexCoord[0].t)*16.0, fwidth(gl_TexCoord[0].st).x*16.0, 1.0);',
     lambda: [.5, .5, .5, 1], 6, 'fwidth(s)=|dx|+|dy|=1/32; vec2 version vec2 form, .x component shown')
case('dfdx_computed_linear', dict(u=(3.0, 5.0, 0, 0), w=(0, 0, 0, 0)), U,
     'float v = gl_TexCoord[0].s*u.x + gl_TexCoord[0].t*u.y; gl_FragColor = vec4(dFdx(v)*4.0, dFdy(v)*4.0, fwidth(v)*2.0, 1.0);',
     lambda: [3/32*4, 5/32*4, 8/32*2, 1], 6, 'computed value 3s+5t: dFdx=3/32 dFdy=5/32 fwidth=8/32')
case('dfdx_computed_nonlinear', dict(u=(0, 0, 0, 0), w=(0, 0, 0, 0)), U,
     'float s = gl_TexCoord[0].s; float t = gl_TexCoord[0].t; gl_FragColor = vec4(dFdx(s*s)*16.0, dFdy(t*t)*16.0, 0.0, 1.0);',
     lambda: [(17.5**2-16.5**2)/1024*16]*2 + [0, 1], 12, 'quad forward difference of s*s between pixels 16 and 17: (17.5^2-16.5^2)/1024=0.0332 (analytic derivative 0.0322; both ~within tolerance)')
case('dfdx_after_texture', dict(tex=(0,), u=(0, 0, 0, 0)), 'uniform sampler2D tex; uniform vec4 u;',
     'vec4 c = texture2D(tex, gl_TexCoord[0].st); gl_FragColor = vec4(dFdx(c.x)*0.0 + 0.5, fwidth(gl_TexCoord[0].s)*16.0, 0.25, 1.0);',
     lambda: [.5, .5, .25, 1], 6, 'derivative taken after a texture fetch in the same shader (tex nearest; value-only check of fwidth)', tex=T4('NEAREST', 'CLAMP_TO_EDGE'))
case('dfdx_in_branch', dict(u=(0.0, 0, 0, 0), w=(0, 0, 0, 0)), U,
     'float r = 0.0; if (gl_TexCoord[0].s > 0.25) r = dFdx(gl_TexCoord[0].s)*16.0; gl_FragColor = vec4(r, 0.0, 0.0, 1.0);',
     lambda: [.5, 0, 0, 1], 6, 'dFdx inside a (non-uniform) branch; pixel 16 takes the branch and its quad is all inside it')
# ---------- 3. discard ----------
def dcase(name, decl, body, rows, note, tex='-', unif=None):
    case(name, unif or dict(u=(0, 0, 0, 0), w=(0, 0, 0, 0)), decl, body, rows, 1, note, tex=tex)
CLEAR = [0.1, 0.2, 0.3, 0.4]; RED = [1, 0, 0, 1]
def drows(fn):   # one manifest row per (pixel, expected)
    return fn
dcase('discard_fragcoord_x', U, 'if (gl_FragCoord.x < 8.0) discard; gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0);',
      [('4,16', CLEAR), ('24,16', RED), ('7,16', CLEAR), ('8,16', RED)], 'discard when x<8: pixel x=7 (fragcoord 7.5) discarded, x=8 (8.5) kept')
dcase('discard_fragcoord_y', U, 'if (gl_FragCoord.y >= 20.0) discard; gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0);',
      [('16,19', RED), ('16,20', CLEAR), ('16,31', CLEAR), ('16,0', RED)], 'discard when y>=20: pixel y=19 (19.5) kept, y=20 (20.5) discarded')
dcase('discard_texcoord_uniform', U, 'if (gl_TexCoord[0].s < u.x) discard; gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0);',
      [('4,16', CLEAR), ('28,16', RED)], 'discard by interpolated texcoord against uniform u.x=0.5 (tc.s at x=4 is 0.14; at x=28 is 0.89)', unif=dict(u=(0.5, 0, 0, 0), w=(0, 0, 0, 0)))
dcase('discard_after_write', U, 'gl_FragColor = vec4(0.0, 1.0, 0.0, 1.0); if (gl_FragCoord.x < 16.0) discard;',
      [('8,16', CLEAR), ('24,16', [0, 1, 0, 1])], 'colour written BEFORE the discard must not appear for discarded fragments')
dcase('discard_loop', U, 'float s = 0.0; for (int i = 0; i < 4; i++) s += 0.25; if (s > 0.9 && gl_FragCoord.x < 16.0) discard; gl_FragColor = vec4(s, 0.0, 0.0, 1.0);',
      [('8,16', CLEAR), ('24,16', RED)], 'discard after a loop, depends on loop result (s=1.0) and x')
dcase('discard_alpha_texture', 'uniform sampler2D tex; uniform vec4 u;', 'vec4 c = texture2D(tex, gl_TexCoord[0].st); if (c.b > 0.1 && gl_FragCoord.x < 16.0) discard; gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0);',
      [('8,16', CLEAR), ('24,16', RED)], 'discard depends on a texture read (blue of texel (row 1..,col 1..) > 0.1 for x=8 -> check per-pixel sample is >0.1: tex_4x4 blue = 5 -> 0.0196 at (r,c)=(0..,0..)); NOTE blue>0.1 only true where r*c*13+5>25.5 i.e. r*c>=2; at (8,16) texel col 1 row 2 -> 31 > 25.5 yes',
      tex=T4('NEAREST', 'CLAMP_TO_EDGE'), unif=dict(tex=(0,), u=(0, 0, 0, 0)))
dcase('discard_nested_branch', U, 'if (gl_FragCoord.x > 8.0) { if (gl_FragCoord.y > 8.0) discard; } gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0);',
      [('16,16', CLEAR), ('4,16', RED), ('16,4', RED), ('4,4', RED)], 'discard in nested branch: only x>8 && y>8 discarded')
dcase('discard_all', U, 'discard;', [('16,16', CLEAR), ('0,0', CLEAR)], 'unconditional discard: whole quad stays at the clear colour (stock #366: leaves 0,0,0,0)')
dcase('discard_none_uniform', U, 'if (u.x > 0.5) discard; gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0);',
      [('16,16', RED)], 'uniform false condition: no fragment discarded', unif=dict(u=(0.1, 0, 0, 0), w=(0, 0, 0, 0)))
# ---------- 4. varying interpolation ----------
p = 16.5/32
def bil(c00, c10, c11, c01):
    return [(1-p)*(1-p)*a + p*(1-p)*b + p*p*c + (1-p)*p*d for a, b, c, d in zip(c00, c10, c11, c01)]
# attributes are PLANAR (c11 = c10 + c01 - c00): the hardware draws the quad as two triangles, so only planar corner attributes interpolate bilinear-equivalently (G, Dec 19)
def planar(c00, c10, c01): return [c00, c10, tuple(round(a+b-c, 6) for a, b, c in zip(c10, c01, c00)), c01]
VC = planar((0.5, 0.2, 0.1, 0.8), (0.9, 0.3, 0.1, 0.6), (0.4, 0.7, 0.5, 0.9))
TC = [planar((0.0, 0.1, 0.5, 1.0), (0.6, 0.2, 0.4, 1.0), (0.1, 0.7, 0.6, 1.0)),
      planar((0.1, 0.2, 0.3, 0.4), (0.5, 0.4, 0.3, 0.5), (0.2, 0.6, 0.4, 0.3)),
      planar((0.5, 0.0, 0.6, 0.0), (0.3, 0.2, 0.4, 0.3), (0.4, 0.3, 0.2, 0.2)),
      planar((0.0, 0.5, 0.0, 0.5), (0.4, 0.3, 0.2, 0.1), (0.2, 0.3, 0.5, 0.4))]
def vs(**k): return ';'.join('%s=%s' % (a, '|'.join(','.join('%g' % x for x in c) for c in b)) if not isinstance(b, str) else '%s=%s' % (a, b) for a, b in k.items())
case('vary_color', dict(), 'void main_dummy();', 'gl_FragColor = gl_Color;', lambda: bil(*VC), 3, 'gl_Color interpolated from 4 corner colours; centre pixel bilinear weights ((1-p)^2, p(1-p), p^2, (1-p)p), p=0.515625', vtx=vs(color=VC))
case('vary_color_scaled', dict(u=(0.5, 0.25, 0, 0)), 'uniform vec4 u;', 'gl_FragColor = gl_Color*u.x + vec4(u.y);', lambda: [x*.5+.25 for x in bil(*VC)], 3, 'gl_Color arithmetic', vtx=vs(color=VC))
case('vary_texcoord_all', dict(), '', 'gl_FragColor = vec4(gl_TexCoord[0].s, gl_TexCoord[1].t, gl_TexCoord[2].p, gl_TexCoord[3].q);',
     lambda: [bil(*TC[0])[0], bil(*TC[1])[1], bil(*TC[2])[2], bil(*TC[3])[3]], 3, 'one component from each of gl_TexCoord[0..3] (4 interpolators live)', vtx=vs(tc0=TC[0], tc1=TC[1], tc2=TC[2], tc3=TC[3]))
case('vary_texcoord_swizzle', dict(), '', 'gl_FragColor = gl_TexCoord[1].wzyx*0.5 + gl_TexCoord[2].xyzw*0.5;',
     lambda: [.5*a+.5*b for a, b in zip(bil(*TC[1])[::-1], bil(*TC[2]))], 3, 'two full texcoord vec4s with swizzle', vtx=vs(tc1=TC[1], tc2=TC[2]))
case('vary_texcoord0_default', dict(), '', 'gl_FragColor = vec4(gl_TexCoord[0].st, 0.0, 1.0);', lambda: [S, S, 0, 1], 2, 'harness default tc0=(x,y): centre pixel = (0.515625,0.515625)')
NR = planar((1.0, 0.0, 0.0), (0.6, 0.4, 0.0), (0.6, 0.0, 0.4))
case('vary_normal', dict(), 'varying vec3 nrm;', 'vec3 n = normalize(nrm); gl_FragColor = vec4(n*0.5+0.5, length(nrm)*0.5);',
     lambda: (lambda v: (lambda l: [v[0]/l*.5+.5, v[1]/l*.5+.5, v[2]/l*.5+.5, l*.5])(math.sqrt(sum(x*x for x in v))))(bil(*[n+(0,) for n in NR])[:3]), 4,
     'user varying vec3 nrm = gl_Normal from vs v_nrm.vert (interpolated, then normalized in the fragment shader)', vtx='vs=v_nrm.vert;' + vs(n=[n+(0,) for n in NR]))
case('vary_user_pair', dict(), 'varying vec4 va; varying float vb;', 'gl_FragColor = vec4(va.xy, vb*0.5, va.w*0.25);',
     lambda: (lambda a, c: [a[0]*2, a[1]*2, (c[0]+c[1])*.5, a[3]*2*.25])(bil(*TC[1]), bil(*VC)), 4,
     'two user varyings from v_user.vert (va = tc1; vb = color.r+color.g) -> out (va.x, va.y, vb*.5, va.w*.25)', vtx='vs=v_user.vert;' + vs(color=VC, tc1=TC[1]))
C[-1]['ref'] = lambda: (lambda a, c: [a[0], a[1], (c[0]+c[1])*.5, a[3]*.25])(bil(*TC[1]), bil(*VC))
case('vary_color_and_tc_loop', dict(), '', 'vec4 s = vec4(0.0); for (int i = 0; i < 4; i++) s += gl_Color*0.25; gl_FragColor = s*gl_TexCoord[1].x;',
     lambda: [c*bil(*TC[1])[0] for c in bil(*VC)], 4, 'varyings used inside an unrolled loop', vtx=vs(color=VC, tc1=TC[1]))
# ---------- 5. loops with non-unrollable bounds / data-dependent exits ----------
case('lp_uniform_bound_for', dict(u=(8.0, 0.1, 0, 0), w=(0, 0, 0, 0)), U, 'float s = 0.0; for (int i = 0; i < int(u.x); i++) s += u.y; gl_FragColor = vec4(s*0.5, 0.0, 0.0, 1.0);',
     lambda: [.4, 0, 0, 1], 2, 'for-loop with uniform bound: not allowed by 1.10 Appendix A (constant trip count required) -> expect compile error; report text', kind='compile_reject_expected')
case('lp_uniform_bound_float', dict(u=(8.0, 0.1, 0, 0), w=(0, 0, 0, 0)), U, 'float s = 0.0; for (float f = 0.0; f < u.x; f += 1.0) s += u.y; gl_FragColor = vec4(s*0.5, 0.0, 0.0, 1.0);',
     lambda: [.4, 0, 0, 1], 2, 'float counter vs uniform bound: expect compile error', kind='compile_reject_expected')
case('lp_while_uniform', dict(u=(8.0, 0.1, 0, 0), w=(0, 0, 0, 0)), U, 'float s = 0.0; float k = 0.0; while (k < u.x) { s += u.y; k += 1.0; } gl_FragColor = vec4(s*0.5, 0.0, 0.0, 1.0);',
     lambda: [.4, 0, 0, 1], 2, 'while with uniform condition: expect compile error (while not required on 1.1x hardware)', kind='compile_reject_expected')
case('lp_dowhile', dict(u=(8.0, 0.1, 0, 0), w=(0, 0, 0, 0)), U, 'float s = 0.0; int k = 0; do { s += u.y; k++; } while (k < 4); gl_FragColor = vec4(s*0.5, 0.0, 0.0, 1.0);',
     lambda: [.2, 0, 0, 1], 2, 'do-while with constant bound: may be accepted (constant trip) or rejected; report which', kind='compile_reject_expected')
case('lp_step_uniform', dict(u=(2.0, 0.1, 0, 0), w=(0, 0, 0, 0)), U, 'float s = 0.0; for (int i = 0; i < 8; i += int(u.x)) s += u.y; gl_FragColor = vec4(s*0.5, 0.0, 0.0, 1.0);',
     lambda: [.2, 0, 0, 1], 2, 'step from a uniform: expect compile error', kind='compile_reject_expected')
case('lp_const_bound_var', dict(u=(0.0, 0.1, 0, 0), w=(0, 0, 0, 0)), U, 'const int N = 5; float s = 0.0; for (int i = 0; i < N; i++) s += u.y; gl_FragColor = vec4(s*0.5, 0.0, 0.0, 1.0);',
     lambda: [.25, 0, 0, 1], 2, 'bound from a const int variable (constant expression): must compile')
case('lp_break_data', dict(u=(0.0, 0.1, 0, 0), w=(0.35, 0, 0, 0)), U, 'float s = 0.0; for (int i = 0; i < 8; i++) { s += u.y; if (s >= w.x) break; } gl_FragColor = vec4(s, 0.0, 0.0, 1.0);',
     lambda: [.4, 0, 0, 1], 2, 'data-dependent break: stops after 4 iterations (0.3 < 0.35 <= 0.4)')
case('lp_break_counter_uniform', dict(u=(3.0, 0.1, 0, 0), w=(0, 0, 0, 0)), U, 'float s = 0.0; for (int i = 0; i < 8; i++) { if (float(i) >= u.x) break; s += u.y; } gl_FragColor = vec4(s, 0.0, 0.0, 1.0);',
     lambda: [.3, 0, 0, 1], 2, 'break compares counter with a uniform (3 iterations)')
case('lp_break_nested_inner', dict(u=(0.0, 0.1, 0, 0), w=(0.25, 0, 0, 0)), U, 'float s = 0.0; for (int i = 0; i < 3; i++) { float t = 0.0; for (int j = 0; j < 8; j++) { t += u.y; if (t >= w.x) break; } s += t; } gl_FragColor = vec4(s, 0.0, 0.0, 1.0);',
     lambda: [.9, 0, 0, 1], 2, 'break in inner loop only: inner stops at t=0.3 (3 iters of 0.1: .1,.2,.3>=.25) x3 outer = 0.9')
case('lp_break_texture', dict(tex=(0,), u=(0.0, 0.1, 0, 0)), 'uniform sampler2D tex; uniform vec4 u;',
     'float s = 0.0; for (int i = 0; i < 4; i++) { s += texture2D(tex, vec2((float(i)+0.5)*0.25, 0.125)).x; if (s > 0.15) break; } gl_FragColor = vec4(s, 0.0, 0.0, 1.0);',
     lambda: (lambda: [(lambda xs: next((sum(xs[:k+1]) for k in range(4) if sum(xs[:k+1]) > 0.15), sum(xs)))([TEX[0][i][0]/255 for i in range(4)]), 0, 0, 1])(), 3,
     'break on a texture-derived value (reds 0,16,32,48 /255: cumulative 0, .0627, .1882>0.15 -> stops after 3rd)', tex=T4('NEAREST', 'CLAMP_TO_EDGE'))
case('lp_break_early_trip1', dict(u=(0.0, 0.1, 0, 0), w=(0.05, 0, 0, 0)), U, 'float s = 0.0; for (int i = 0; i < 8; i++) { s += u.y; if (s >= w.x) break; } gl_FragColor = vec4(s*2.0, 0.0, 0.0, 1.0);',
     lambda: [.2, 0, 0, 1], 2, 'breaks on the first iteration')
# ---------- 6. arrays ----------
case('arr_local_loop', dict(u=(0.1, 0, 0, 0), w=(0.5, 0, 0, 0)), U,
     'float a[4]; for (int i = 0; i < 4; i++) a[i] = u.x*float(i+1); float s = 0.0; for (int i = 0; i < 4; i++) s += a[i]*w.x; gl_FragColor = vec4(s, a[3], a[1], 1.0);',
     lambda: [.5*(.1+.2+.3+.4), .4, .2, 1], 2, 'local float[4] written and read with the loop counter')
case('arr_local_reverse', dict(u=(0.1, 0, 0, 0), w=(0, 0, 0, 0)), U,
     'float a[4]; for (int i = 0; i < 4; i++) a[i] = u.x*float(i+1); float s = 0.0; for (int i = 0; i < 4; i++) s += a[3-i]*float(i); gl_FragColor = vec4(s*0.5, 0.0, 0.0, 1.0);',
     lambda: [(.4*0+.3*1+.2*2+.1*3)*.5, 0, 0, 1], 2, 'index computed from the counter (3-i): .3+.4+.3=1.0*0.5')
case('arr_local_half', dict(u=(0.1, 0, 0, 0), w=(0, 0, 0, 0)), U,
     'float a[4]; for (int i = 0; i < 4; i++) a[i] = u.x*float(i+1); float s = 0.0; for (int i = 0; i < 8; i++) s += a[i/2]; gl_FragColor = vec4(s*0.25, 0.0, 0.0, 1.0);',
     lambda: [sum(.1*(i//2+1) for i in range(8))*.25, 0, 0, 1], 2, 'index i/2 (int division of the counter), 8 iterations')
case('arr_vec4_local', dict(u=(0.1, 0.2, 0.3, 0.4), w=(0, 0, 0, 0)), U,
     'vec4 a[3]; for (int i = 0; i < 3; i++) a[i] = u*float(i+1); vec4 s = vec4(0.0); for (int i = 0; i < 3; i++) s += a[i]; gl_FragColor = s*0.25;',
     lambda: [.1*6*.25, .2*6*.25, .3*6*.25, .4*6*.25], 2, 'local vec4[3] filled and summed in loops')
case('arr_uniform_loop', dict(ua=tuple(0.01*(i+1) for i in range(8))), 'uniform float ua[8];',
     'float s = 0.0; for (int i = 0; i < 8; i++) s += ua[i]; gl_FragColor = vec4(s*2.0, ua[7]*5.0, ua[0]*10.0, 1.0);',
     lambda: [.36*2, .4, .1, 1], 2, 'uniform float[8] summed in a loop (set via glUniform1fv count 8)')
case('arr_uniform_vec4_loop', dict(uv4=tuple(0.05*(k+1) for k in range(16))), 'uniform vec4 uv4[4];',
     'vec4 s = vec4(0.0); for (int i = 0; i < 4; i++) s += uv4[i]; gl_FragColor = s*0.25;',
     lambda: [sum(0.05*(4*i+c+1) for i in range(4))*.25 for c in range(4)], 2, 'uniform vec4[4] (16 floats 0.05..0.8) summed in a loop')
case('arr_uniform_dyn_nonloop', dict(ua=tuple(0.1*(i+1) for i in range(4)), k=(2,)), 'uniform float ua[4]; uniform int k;',
     'gl_FragColor = vec4(ua[k], ua[k+1], ua[3-k], 1.0);', lambda: [.3, .4, .2, 1], 1, 'uniform array indexed by a uniform int (not a loop counter); may be rejected on some hardware: report')
case('arr_uniform_loop_weighted', dict(ua=(0.5, 0.25, 0.125, 0.0625), u=(1.0, 0, 0, 0)), 'uniform float ua[4]; uniform vec4 u;',
     'float s = 0.0; for (int i = 0; i < 4; i++) s += ua[i]*float(i+1)*u.x; gl_FragColor = vec4(s*0.5, 0.0, 0.0, 1.0);',
     lambda: [(.5*1+.25*2+.125*3+.0625*4)*.5, 0, 0, 1], 2, 'uniform array element times counter')
case('arr_const_120', dict(), '', 'const float c[4] = float[4](0.1, 0.2, 0.3, 0.4); float s = 0.0; for (int i = 0; i < 4; i++) s += c[i]*float(i); gl_FragColor = vec4(s*0.5, c[3], c[0]*2.0, 1.0);',
     lambda: [(0*.1+1*.2+2*.3+3*.4)*.5, .4, .2, 1], 2, '#version 120: const float array from constructor indexed in a loop', ver='120')
case('arr_const_vec4_120', dict(), '', 'const vec4 c[2] = vec4[2](vec4(0.1, 0.2, 0.3, 0.4), vec4(0.4, 0.3, 0.2, 0.1)); vec4 s = vec4(0.0); for (int i = 0; i < 2; i++) s += c[i]; gl_FragColor = s*0.5;',
     lambda: [.25, .25, .25, .25], 2, '#version 120: const vec4[2] summed', ver='120')
case('arr_local_init_120', dict(u=(0.5, 0, 0, 0)), 'uniform vec4 u;', 'float a[3] = float[3](0.1, 0.2, 0.3); float s = 0.0; for (int i = 0; i < 3; i++) s += a[i]*u.x; gl_FragColor = vec4(s, a[1], 0.0, 1.0);',
     lambda: [.3, .2, 0, 1], 2, '#version 120: non-const local array initialiser then loop', ver='120')
case('arr_2arrays', dict(u=(0.1, 0, 0, 0), w=(0, 0, 0, 0)), U,
     'float a[4]; float b[4]; for (int i = 0; i < 4; i++) { a[i] = u.x*float(i+1); b[3-i] = a[i]; } gl_FragColor = vec4(b[0], b[1], b[2], b[3]);',
     lambda: [.4, .3, .2, .1], 2, 'two local arrays, copy reversed in the loop')
# ---------- 7. precision ----------
def f(x): return f32(x)
def madchain(x, y):
    s = f(f(x*1e4)+y); s = f(s*1e-4); s = f(s-x); return f(s*1e4)
case('mad_wide_range', dict(u=(0.3, 0.7, 0, 0), w=(0, 0, 0, 0)), U, 'float s = u.x*10000.0 + u.y; s = s*0.0001; s = s - u.x; gl_FragColor = vec4(s*10000.0, 0.0, 0.0, 1.0);',
     lambda: [madchain(f(.3), f(.7)), 0, 0, 1], 6, 'MAD chain with 1e4 dynamic range then cancellation; float32 sequence emulated (non-fused). exact math gives 0.7000; error beyond tol = reduced intermediate precision')
case('big_plus_small', dict(u=(0.3, 0.0, 0.0, 0.0), w=(10000000.0, 0, 0, 0)), U, 'float big = w.x; float r = (big + u.x) - big; gl_FragColor = vec4(r, 0.0, 0.0, 1.0);',
     lambda: [f(f(1e7+f(.3))-1e7), 0, 0, 1], 3, '(1e7 + 0.3) - 1e7 in float32: spacing at 1e7 is 1 so IEEE gives 0; a wider intermediate would give 0.3 (f32 emulated expected 0)')
case('big_plus_small_x5', dict(u=(0.3, 0.0, 0.0, 0.0), w=(8388608.0, 0, 0, 0)), U, 'float big = w.x; float r = ((big + u.x) - big)*2.0; gl_FragColor = vec4(r, 0.0, 0.0, 1.0);',
     lambda: [f(f(8388608.0+f(.3))-8388608.0)*2, 0, 0, 1], 3, '(2^23 + 0.3) - 2^23: spacing 1 below 2^24 -> IEEE rounds to 2^23 -> 0')
case('mad_accum_10', dict(u=(0.1, 0.0, 0.0, 0.0), w=(0, 0, 0, 0)), U, 'float s = 0.0; for (int i = 0; i < 10; i++) s = s*0.9 + u.x; gl_FragColor = vec4(s, 0.0, 0.0, 1.0);',
     lambda: [functools.reduce(lambda s, _: f(f(s*f(.9))+f(.1)), range(10), 0.0), 0, 0, 1], 3, 'recurrence s = 0.9 s + 0.1, 10 steps (float32 emulated, non-fused)')
case('pow_consts_a', dict(u=(0.3, 0.7, 0.9, 0.6), w=(0, 0, 0, 0)), U, 'gl_FragColor = vec4(pow(u.x, 1.0), pow(u.y, 2.0), pow(u.x, 3.0), pow(u.y, 0.25));',
     lambda: [.3, .49, .027, .7**.25], 8, 'pow with constant exponents 1, 2, 3, 0.25 (not 0.5: #361)')
case('pow_consts_b', dict(u=(0.3, 0.7, 0.9, 0.6), w=(0, 0, 0, 0)), U, 'gl_FragColor = vec4(pow(u.w, 1.5), pow(u.y, 4.0), pow(u.z, -1.0)*0.5, pow(u.x, 0.3));',
     lambda: [.6**1.5, .7**4, .9**-1*.5, .3**.3], 8, 'pow constant exponents 1.5, 4, -1, 0.3')
case('pow_consts_c', dict(u=(0.3, 0.7, 0.9, 0.6), w=(0, 0, 0, 0)), U, 'gl_FragColor = vec4(pow(u.y, 0.75), pow(u.z, 8.0), pow(u.w, 2.5), pow(u.z, 0.1));',
     lambda: [.7**.75, .9**8, .6**2.5, .9**.1], 8, 'pow constant exponents 0.75, 8, 2.5, 0.1')
case('pow_var_exp', dict(u=(0.3, 0.7, 0.9, 0.6), w=(2.0, 0.3, 3.0, 1.25)), U, 'gl_FragColor = vec4(pow(u.x, w.x), pow(u.y, w.y), pow(u.z, w.z), pow(u.w, w.w));',
     lambda: [.3**2, .7**.3, .9**3, .6**1.25], 8, 'pow with uniform (non-constant) exponents')
case('exp2_range', dict(u=(-3.0, -1.0, 1.5, 2.5), w=(0, 0, 0, 0)), U, 'gl_FragColor = vec4(exp2(u.x), exp2(u.y), exp2(u.z)*0.25, exp2(u.w)*0.1);',
     lambda: [2**-3, 2**-1, 2**1.5*.25, 2**2.5*.1], 8, 'exp2 over -3..2.5')
case('exp2_range_b', dict(u=(-10.0, 0.0, 0.25, -0.75), w=(0, 0, 0, 0)), U, 'gl_FragColor = vec4(exp2(u.x)*500.0, exp2(u.y)*0.5, exp2(u.z)*0.5, exp2(u.w));',
     lambda: [2**-10*500, .5, 2**.25*.5, 2**-.75], 8, 'exp2 of -10, 0, 0.25, -0.75')
case('log2_range', dict(u=(0.01, 0.5, 3.0, 100.0), w=(0, 0, 0, 0)), U, 'gl_FragColor = vec4(log2(u.x)*0.05+0.5, log2(u.y)*0.05+0.5, log2(u.z)*0.05+0.5, log2(u.w)*0.05+0.5);',
     lambda: [math.log2(.01)*.05+.5, math.log2(.5)*.05+.5, math.log2(3)*.05+.5, math.log2(100)*.05+.5], 8, 'log2 over 0.01..100 scaled to [0,1]')
case('log2_exp2_roundtrip', dict(u=(0.01, 0.5, 3.0, 100.0), w=(0, 0, 0, 0)), U, 'gl_FragColor = vec4(exp2(log2(u.x))*10.0, exp2(log2(u.y)), exp2(log2(u.z))*0.3, exp2(log2(u.w))*0.01);',
     lambda: [.1, .5, .9, 1.0], 12, 'exp2(log2(x)) round trip (accumulated error of both builtins)')
case('exp_log_natural', dict(u=(0.5, 2.0, 5.0, -2.0), w=(0, 0, 0, 0)), U, 'gl_FragColor = vec4(exp(u.x)*0.5, log(u.y), log(u.z)*0.5, exp(u.w));',
     lambda: [math.exp(.5)*.5, math.log(2), math.log(5)*.5, math.exp(-2)], 8, 'exp/log natural over a range')
case('mad_dot_chain', dict(u=(0.3, 0.7, 0.5, 0.2), w=(0.6, 0.25, 0.8, 0.1)), U, 'float s = 0.0; s += dot(u, w); s += dot(u.xyz, w.zyx); s = s*s + u.x*w.x - w.y; gl_FragColor = vec4(s*0.25, 0.0, 0.0, 1.0);',
     lambda: (lambda s1: [(((s1+(.3*.8+.7*.25+.5*.6))**2 + .3*.6 - .25)*.25), 0, 0, 1])(.3*.6+.7*.25+.5*.8+.2*.1), 3, 'dot products + MAD')
STOCK_LIMIT = {'tex_proj3': '#365', 'discard_all': '#366', 'arr_uniform_dyn_nonloop': '#367', 'pow_consts_a': '#361 (pow exponent 0.25)'}
for c_ in C:
    if c_['name'] in STOCK_LIMIT:
        c_['kind'] = 'stock_limitation'; c_['note'] += ' [stock bug %s: stock result is expected to be off tolerance]' % STOCK_LIMIT[c_['name']]
# ---------- emit ----------
os.makedirs('.', exist_ok=True)
VS = {'v_nrm.vert': 'varying vec3 nrm;\nvoid main(){ gl_Position = ftransform(); gl_TexCoord[0] = gl_MultiTexCoord0; nrm = gl_Normal; }\n',
      'v_user.vert': 'varying vec4 va; varying float vb;\nvoid main(){ gl_Position = ftransform(); gl_TexCoord[0] = gl_MultiTexCoord0; va = gl_MultiTexCoord1; vb = gl_Color.r + gl_Color.g; }\n'}
for k, v in VS.items(): open(k, 'w').write(v)
rows = []
for c in C:
    ref = c['ref']
    variants = ref if isinstance(ref, list) else [(c['pixel'], ref())]
    d = c['decl'] if c['decl'] is not None else ''
    if d == 'void main_dummy();': d = ''
    src = ('#version 120\n' if c['ver'] == '120' else '') + d + '\nvoid main(){ ' + c['body'] + ' }\n'
    fn = 'b_%s.frag' % c['name']
    open(fn, 'w').write(src)
    for (pix, r) in variants:
        assert len(r) == 4, c['name']
        r8 = [int(math.floor(clamp(x)*255+0.5)) for x in r]
        rows.append('arith2/%s\t%s\t%s\t%s\t%d\t%s\t%s\t%s\t%s\t%s\n' % (fn, U2S(c['unif']), ','.join('%.6f' % x for x in r), ','.join(map(str, r8)), c['tol'], c['note'].replace('\t', ' '), pix, c['tex'], c['vtx'], c['kind']))
with open('manifest.tsv', 'w') as m:
    m.write('#file\tuniforms\texpected_rgba\texpected_rgba8\ttolerance_8bit\tnote\tpixel\ttextures\tvertex\tkind\n'); m.writelines(rows)
def wtex(fn, hdr, lines): open(fn, 'w').write('# ' + hdr + '\n' + '\n'.join(lines) + '\n')
fmt = lambda p: ','.join(map(str, p))
wtex('tex_4x4.txt', '4x4 RGBA8, one row per line, texels r,g,b,a separated by spaces; row 0 first uploaded', [' '.join(fmt(p) for p in row) for row in TEX])
wtex('tex_4x4b.txt', '4x4 RGBA8 second texture (same layout)', [' '.join(fmt(p) for p in row) for row in TEXB])
wtex('tex1d_4.txt', '1D RGBA8 width 4, one line', [' '.join(fmt(p) for p in T1D)])
wtex('tex3d_2.txt', '3D RGBA8 2x2x2: slice z=0 rows y=0,1 then slice z=1; texels x=0,1 per row', [' '.join(fmt(p) for p in T3D[z][y]) for z in range(2) for y in range(2)])
wtex('cube.txt', 'cube map, each face solid 2x2 (upload 2x2 per face, no mips); order +X -X +Y -Y +Z -Z', ['%s %s' % (n, fmt(p)) for n, p in CUBE])
wtex('mip8.txt', '8x8 RGBA8 with explicit mip chain, every level a solid colour: level0 8x8, level1 4x4, level2 2x2, level3 1x1', ['level%d %s' % (i, fmt(p)) for i, p in enumerate(MIP)])
print(len(C), 'cases', len(rows), 'rows')
