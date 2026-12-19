#!/usr/bin/env python3
"""arith4 = layer 4 (fork F, Dec 19; request: G, coordinator).  Same manifest format as ../arith2 (read its docstring for the harness contract; sequence/expected_depth columns as ../arith3).
Categories (G's priority order): sa_* struct arrays (uniform struct arrays/nested/array members: stock mis-sets struct uniforms #370 -> kind stock_limitation, the head row is the pass criterion),
tl_* texture sampling in loops (every loop bound < 8; bias, texture2DLodARB, Proj(vec3) #365, continue #362, 1D/3D/cube, dependent reads), dv_* derivatives, nio_* nested calls with out/inout,
er_* early returns, ml_* matrices in loops, mx_* vec/ivec/bvec mixing, dl_* discard in loops (discarded pixel = clear colour), gv_* built-in varyings (gl_FragCoord/FrontFacing/PointCoord).
A shader that needs #version 120 has ver='120': stock reports GLSL 1.10, so on stock these rows are HEAD-ONLY (compile failure expected; note starts with [head-only]); rows without #version are 1.10 and comparable on both.
Expected values are CPU double precision (float32 emulated only where noted); not hardware-verified.  Uniform struct/array members are given in declaration order per element, matrices column-major."""
import os, sys, math, functools
src = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'arith2', 'gen_arith2.py')).read()
exec(src[:src.index('# ---------- 1. texture sampling')])   # helpers: case(), tex2d(), TEX/TEXB/T1D/T3D/MIP/CUBE, U, ...
CLEAR = [0.1, 0.2, 0.3, 0.4]
RED = [1, 0, 0, 1]
HO = '[head-only: #version 120, stock compile failure expected] '
SL = ' [stock_limitation #370: stock mis-sets struct-typed uniform members]'
def rows(*pairs): return list(pairs)
# ====================================================================== 1. struct arrays
S1 = 'struct S { float a; }; uniform S s[3];'
case('sa_float', dict(s=(0.1, 0.4, 0.7)), S1, 'gl_FragColor = vec4(s[0].a, s[1].a, s[2].a, 1.0);', lambda: [0.1, 0.4, 0.7, 1], 1, 'uniform struct array of 3, one float member' + SL, kind='stock_limitation')
S2 = 'struct S { float a; vec3 b; }; uniform S s[2];'
SV = (0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8)
case('sa_vec3', dict(s=SV), S2, 'gl_FragColor = vec4(s[1].a, s[1].b.y, s[0].b.z, s[0].a + s[1].b.x);', lambda: [0.5, 0.7, 0.4, 0.7], 1, 'struct {float; vec3} x2: elements in declaration order' + SL, kind='stock_limitation')
case('sa_loop', dict(s=(0.2, 0.5, 0.4, 0.25, 0.6, 1.0)), 'struct S { float a; float w; }; uniform S s[3];',
     'float t = 0.0; for (int i = 0; i < 3; i++) t += s[i].a * s[i].w; gl_FragColor = vec4(t, 0.0, 0.0, 1.0);', lambda: [0.2*0.5 + 0.4*0.25 + 0.6*1.0, 0, 0, 1], 1, 'weighted sum over a uniform struct array in a loop' + SL, kind='stock_limitation')
case('sa_dynindex', dict(s=(0.1, 0.4, 0.7), k=(2,)), S1 + ' uniform int k;', 'gl_FragColor = vec4(s[k].a, 0.0, 0.0, 1.0);', lambda: [0.7, 0, 0, 1], 1, 'uniform struct array indexed by a uniform int' + SL, kind='stock_limitation')
case('sa_nested', dict(o=(0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8)), 'struct I { float x; vec2 y; }; struct O { I i; float z; }; uniform O o[2];',
     'gl_FragColor = vec4(o[1].i.x, o[1].i.y.y, o[0].i.y.x, o[1].z);', lambda: [0.5, 0.7, 0.2, 0.8], 1, 'array of struct containing a struct' + SL, kind='stock_limitation')
case('sa_array_member', dict(w=(0.1, 0.2, 0.3, 0.4, 0.5, 0.6)), 'struct W { float v[2]; float k; }; uniform W w[2];', 'gl_FragColor = vec4(w[1].v[1], w[0].v[0], w[1].k, w[0].k);', lambda: [0.5, 0.1, 0.6, 0.3], 1, 'array of struct with an array member' + SL, kind='stock_limitation')
case('sa_mat_member', dict(q=(0.5, 0.6, 0.7, 0.8, 0.9, 0.1, 0.2, 0.3, 0.4, 0.7)), 'struct M { mat2 m; float s; }; uniform M q[2];', 'vec2 r = q[1].m * vec2(1.0, 1.0); gl_FragColor = vec4(r, q[1].s, q[0].s);',
     lambda: [0.1+0.3, 0.2+0.4, 0.7, 0.9], 1, 'array of struct with a mat2 member: q[0]=(m .5 .6 .7 .8, s .9), q[1]=(m .1 .2 .3 .4, s .7)' + SL, kind='stock_limitation')
case('sa_elem_copy', dict(s=SV), S2, 'S t = s[1]; gl_FragColor = vec4(t.a, t.b);', lambda: [0.5, 0.6, 0.7, 0.8], 1, 'copy one element of a uniform struct array into a local struct' + SL, kind='stock_limitation')
case('sa_param', dict(s=(0.1, 0.4, 0.7)), S1 + ' float pick(S x[3], int i) { return x[i].a; }', 'gl_FragColor = vec4(pick(s, 0), pick(s, 1), pick(s, 2), 1.0);', lambda: [0.1, 0.4, 0.7, 1], 1, 'struct array passed as a function argument' + SL, kind='stock_limitation')
case('sa_local', dict(u=(0.25, 0.5, 0.75, 1.0)), 'struct S { float a; vec3 b; }; uniform vec4 u;',
     'S l[2]; l[0].a = u.x; l[1].a = u.y; l[0].b = vec3(u.z); l[1].b = vec3(u.w, 0.0, 0.5); gl_FragColor = vec4(l[0].a + l[1].a, l[0].b.x, l[1].b.x, l[1].b.z);', lambda: [0.75, 0.75, 1.0, 0.5], 1, 'LOCAL struct array written member by member (no struct uniforms involved)')
case('sa_local_loop', dict(u=(0.1, 0.2, 0.3, 0.4)), 'struct S { float a; vec2 b; }; uniform vec4 u;',
     'S l[3]; for (int i = 0; i < 3; i++) { l[i].a = float(i) * u.x; l[i].b = vec2(u.y, float(i)); } float t = 0.0; for (int i = 0; i < 3; i++) t += l[i].a + l[i].b.y; gl_FragColor = vec4(t * 0.25, l[2].b.x, l[1].a, 1.0);',
     lambda: [((0+1+2)*0.1 + (0+1+2))*0.25, 0.2, 0.1, 1], 1, 'local struct array filled and summed in loops')
case('sa_const_ctor_120', dict(), 'struct S { float a; vec2 b; }; const S c[2] = S[2](S(0.25, vec2(0.5, 0.75)), S(0.125, vec2(0.375, 0.625)));', 'gl_FragColor = vec4(c[0].a, c[1].b.y, c[0].b.x, c[1].a);', lambda: [0.25, 0.625, 0.5, 0.125], 1, HO + 'const struct array from an array constructor', ver='120')
# ====================================================================== 2. texture sampling in loops (bounds < 8)
T4F = 'unit0=2d:tex_4x4.txt:NEAREST:CLAMP_TO_EDGE'
MIPT = 'unit0=2d:mip8.txt:NEAREST_MIPMAP_NEAREST:CLAMP_TO_EDGE'
def mipavg(levels): return [sum(MIP[l][c] for l in levels) / len(levels) / 255 for c in range(4)]
case('tl_bias_loop', dict(tex=(0,)), 'uniform sampler2D tex;', 'vec4 s = vec4(0.0); for (int i = 0; i < 4; i++) s += texture2D(tex, gl_TexCoord[0].st, float(i) + 2.0); gl_FragColor = s * 0.25;', lambda: mipavg([0, 1, 2, 3]), 2,
     'bias = i+2 (lambda -2): levels 0..3 averaged (solid levels, mip8.txt)', tex=MIPT)
case('tl_lod_arb_loop', dict(tex=(0,)), '#extension GL_ARB_shader_texture_lod : enable\nuniform sampler2D tex;', 'vec4 s = vec4(0.0); for (int i = 0; i < 4; i++) s += texture2DLodARB(tex, gl_TexCoord[0].st, float(i)); gl_FragColor = s * 0.25;', lambda: mipavg([0, 1, 2, 3]), 2,
     'GL_ARB_shader_texture_lod texture2DLodARB(lod = i) in a loop: levels 0..3 averaged; compile reject allowed (as arith2 b_mip_lod_arb)', tex=MIPT, kind='compile_reject_expected')
case('tl_lod_vertexonly_loop', dict(tex=(0,)), 'uniform sampler2D tex;', 'vec4 s = vec4(0.0); for (int i = 0; i < 3; i++) s += texture2DLod(tex, gl_TexCoord[0].st, float(i)); gl_FragColor = s / 3.0;', lambda: mipavg([0, 1, 2]), 2,
     'texture2DLod in a FRAGMENT shader inside a loop: not in GLSL 1.10/1.20 -> compile error expected; values if accepted: levels 0..2', tex=MIPT, kind='compile_reject_expected')
def proj3():
    out = [0, 0, 0, 0]
    for i in range(3):
        p = tex2d(TEX, (i + 0.5) * 0.25, 0.625, 'NEAREST', 'CLAMP_TO_EDGE'); out = [o + x / 3 for o, x in zip(out, p)]
    return out
case('tl_proj3_loop', dict(tex=(0,)), 'uniform sampler2D tex;', 'vec4 s = vec4(0.0); for (int i = 0; i < 3; i++) s += texture2DProj(tex, vec3((float(i) + 0.5) * 0.5, 1.25, 2.0)); gl_FragColor = s / 3.0;', proj3, 2,
     'texture2DProj with a vec3 (q = z = 2) in a 3-iteration loop: samples (i+.5)/4, .625 (stock #365: vec3 projective form wrong)', tex=T4F, kind='stock_limitation')
def contref():
    s = sum(TEX[0][c][0] for c in (0, 2, 3)) / 255; return [s, 0, 0, 1]
case('tl_continue', dict(tex=(0,)), 'uniform sampler2D tex;', 'float s = 0.0; for (int i = 0; i < 4; i++) { if (i == 1) continue; s += texture2D(tex, vec2((float(i) + 0.5) * 0.25, 0.125)).x; } gl_FragColor = vec4(s, 0.0, 0.0, 1.0);', contref, 2,
     'continue skipping iteration 1 around a texture fetch (stock #362: loop continue)', tex=T4F, kind='stock_limitation')
case('tl_two_textures', dict(t0=(0,), t1=(1,)), 'uniform sampler2D t0; uniform sampler2D t1;', 'vec4 s = vec4(0.0); for (int i = 0; i < 2; i++) { float c = (float(i) + 0.5) * 0.25; s += texture2D(t0, vec2(c, 0.125)) + texture2D(t1, vec2(c, 0.625)); } gl_FragColor = s * 0.25;',
     lambda: [sum(tex2d(T, (i + 0.5) * .25, y, 'NEAREST', 'CLAMP_TO_EDGE')[c] for i in range(2) for T, y in ((TEX, .125), (TEXB, .625))) * .25 for c in range(4)], 2, 'two units sampled in one loop',
     tex='unit0=2d:tex_4x4.txt:NEAREST:CLAMP_TO_EDGE;unit1=2d:tex_4x4b.txt:NEAREST:CLAMP_TO_EDGE')
case('tl_1d', dict(tex1=(0,)), 'uniform sampler1D tex1;', 'vec4 s = vec4(0.0); for (int i = 0; i < 4; i++) s += texture1D(tex1, (float(i) + 0.5) * 0.25); gl_FragColor = s * 0.25;', lambda: [sum(T1D[i][c] for i in range(4)) / 4 / 255 for c in range(4)], 2, '1D texture, four texels averaged', tex='unit0=1d:tex1d_4.txt:NEAREST:CLAMP_TO_EDGE')
case('tl_3d', dict(tex3=(0,)), 'uniform sampler3D tex3;', 'vec4 s = vec4(0.0); for (int i = 0; i < 2; i++) s += texture3D(tex3, vec3(0.25, 0.75, (float(i) + 0.5) * 0.5)); gl_FragColor = s * 0.5;', lambda: [sum(T3D[i][1][0][c] for i in range(2)) / 2 / 255 for c in range(4)], 2, '3D texture, two z slices at (x=.25,y=.75)', tex='unit0=3d:tex3d_2.txt:NEAREST:CLAMP_TO_EDGE')
case('tl_cube', dict(cm=(0,)), 'uniform samplerCube cm;', 'vec4 s = vec4(0.0); for (int i = 0; i < 3; i++) { vec3 d = vec3(0.0); d[i] = 1.0; s += textureCube(cm, d); } gl_FragColor = s / 3.0;', lambda: [sum(CUBE[2 * k][1][c] for k in range(3)) / 3 / 255 for c in range(4)], 2,
     'cube map +X,+Y,+Z in a loop (dynamic component write d[i])', tex='unit0=cube:cube.txt:NEAREST:CLAMP_TO_EDGE')
def chain():
    c = 0.125
    for i in range(3): c = tex2d(TEX, c, 0.125, 'NEAREST', 'CLAMP_TO_EDGE')[0]
    return [c, 0, 0, 1]
case('tl_dependent', dict(tex=(0,)), 'uniform sampler2D tex;', 'float c = 0.125; for (int i = 0; i < 3; i++) c = texture2D(tex, vec2(c, 0.125)).x; gl_FragColor = vec4(c, 0.0, 0.0, 1.0);', chain, 2, 'dependent reads: each fetch uses the previous red value as s', tex=T4F)
case('tl_array_of_samples', dict(tex=(0,), u=(0.1, 0.3, 0.5, 0.7)), 'uniform sampler2D tex; uniform vec4 u;', 'float k[4]; k[0] = u.x; k[1] = u.y; k[2] = u.z; k[3] = u.w; vec3 s = vec3(0.0); for (int i = 0; i < 4; i++) s += texture2D(tex, vec2(k[i], k[3 - i])).xyz; gl_FragColor = vec4(s * 0.25, 1.0);',
     lambda: [sum(tex2d(TEX, (.1, .3, .5, .7)[i], (.1, .3, .5, .7)[3 - i], 'NEAREST', 'CLAMP_TO_EDGE')[c] for i in range(4)) * .25 for c in range(3)] + [1.0], 2, 'sample coordinates from a local float array in a loop', tex=T4F)
def brk():
    t = 0.0
    for i in range(4):
        t += TEX[0][i][0] / 255
        if t > 0.3: break
    return [t, 0, 0, 1]
case('tl_break_sampled', dict(tex=(0,), u=(0.3, 0, 0, 0)), 'uniform sampler2D tex; uniform vec4 u;', 'float s = 0.0; for (int i = 0; i < 4; i++) { s += texture2D(tex, vec2((float(i) + 0.5) * 0.25, 0.125)).x; if (s > u.x) break; } gl_FragColor = vec4(s, 0.0, 0.0, 1.0);',
     brk, 2, 'break when the running sum exceeds u.x', tex=T4F)
# ====================================================================== 3. derivatives (stock supports dFdx/dFdy/fwidth: arith2 rows 43-48 ran and matched)
case('dv_fragcoord', dict(), '', 'gl_FragColor = vec4(dFdx(gl_FragCoord.x) * 0.5, dFdy(gl_FragCoord.y) * 0.5, fwidth(gl_FragCoord.x) * 0.25, 1.0);', lambda: [0.5, 0.5, 0.25, 1], 2, 'dFdx(fragcoord.x) = 1, dFdy(fragcoord.y) = 1, fwidth = 1')
case('dv_loop', dict(), '', 'float s = 0.0; for (int i = 0; i < 3; i++) s += dFdx(float(i) * gl_TexCoord[0].s); gl_FragColor = vec4(s * 8.0, 0.0, 0.0, 1.0);', lambda: [(0 + 1 + 2) / 32 * 8, 0, 0, 1], 2, 'derivative of i*s accumulated in a loop: sum(i)/32')
case('dv_function', dict(), 'float g(float v) { return dFdx(v); }', 'gl_FragColor = vec4(g(gl_TexCoord[0].s * 32.0) * 0.5, 0.0, 0.0, 1.0);', lambda: [0.5, 0, 0, 1], 2, 'dFdx evaluated inside a called function')
case('dv_dy_texcoord_t', dict(), '', 'gl_FragColor = vec4(dFdy(gl_TexCoord[0].t) * 16.0, dFdx(gl_TexCoord[0].t) * 16.0, 0.0, 1.0);', lambda: [0.5, 0, 0, 1], 2, 'dFdy(t) = 1/32 -> .5; dFdx(t) = 0')
case('dv_fwidth_sum', dict(u=(3, 5, 0, 0)), 'uniform vec4 u;', 'float v = u.x * gl_TexCoord[0].s + u.y * gl_TexCoord[0].t; gl_FragColor = vec4(fwidth(v) * 4.0, abs(dFdx(v)) * 4.0, abs(dFdy(v)) * 4.0, 1.0);', lambda: [8 / 32 * 4, 3 / 32 * 4, 5 / 32 * 4, 1], 3, 'fwidth(3s+5t) = |3/32|+|5/32|')
case('dv_texture_value', dict(tex=(0,)), 'uniform sampler2D tex;', 'float v = texture2D(tex, gl_TexCoord[0].st).x; gl_FragColor = vec4(abs(dFdx(v)) + abs(dFdy(v)), 0.0, 0.0, 1.0);',
     lambda: [abs(tex2d(TEX, 17.5 / 32, 16.5 / 32, 'NEAREST', 'CLAMP_TO_EDGE')[0] - tex2d(TEX, 16.5 / 32, 16.5 / 32, 'NEAREST', 'CLAMP_TO_EDGE')[0]) + abs(tex2d(TEX, 16.5 / 32, 17.5 / 32, 'NEAREST', 'CLAMP_TO_EDGE')[0] - tex2d(TEX, 16.5 / 32, 16.5 / 32, 'NEAREST', 'CLAMP_TO_EDGE')[0]), 0, 0, 1], 4,
     'derivative of a fetched value across the 2x2 quad: pixel 16,16 and its +x/+y neighbours are in the same texel (0 at this pixel); expected computed from the texture (same-texel => 0)', tex=T4F)
# ====================================================================== 4. nested calls with out/inout
case('nio_out_chain', dict(), 'void f(out float a, out vec2 b) { a = 0.25; b = vec2(0.5, 0.75); } void g(inout vec4 c) { f(c.x, c.yz); }', 'vec4 c = vec4(0.1, 0.2, 0.3, 0.4); g(c); gl_FragColor = c;', lambda: [0.25, 0.5, 0.75, 0.4], 1, 'swizzle lvalues (c.x, c.yz) passed as out arguments through an inout')
case('nio_inout_twice', dict(), 'void scale(inout float x, float k) { x *= k; } void twice(inout float x) { scale(x, 2.0); scale(x, 3.0); }', 'float x = 0.1; twice(x); gl_FragColor = vec4(x, 0.0, 0.0, 1.0);', lambda: [0.6, 0, 0, 1], 1, 'inout through two nested calls: 0.1*2*3')
case('nio_out_array_elem', dict(), 'void setv(out float v, float i) { v = i * 0.1; }', 'float a[3]; for (int i = 0; i < 3; i++) setv(a[i], float(i)); gl_FragColor = vec4(a[0], a[1], a[2], 1.0);', lambda: [0, 0.1, 0.2, 1], 1, 'out parameter bound to an array element selected by the loop index')
case('nio_expr_chain', dict(u=(0.5, 0, 0, 0)), 'uniform vec4 u; float h(float x) { return x * 0.5; } float g(float x) { return h(x) + h(x + 0.5); } float f(float x) { return g(h(x)); }', 'gl_FragColor = vec4(f(u.x), g(u.x), h(u.x), 1.0);',
     lambda: [0.5, 0.75, 0.25, 1], 1, 'f(g(h(x))) call chain: h=x/2, g=h(x)+h(x+.5), f=g(h(x)); x = .5')
case('nio_out_struct_member', dict(), 'struct P { vec3 p; float w; }; void setm(out vec3 v) { v = vec3(0.1, 0.2, 0.3); }', 'P a; a.w = 0.5; setm(a.p); gl_FragColor = vec4(a.p.xy, a.p.z + a.w, 1.0);', lambda: [0.1, 0.2, 0.8, 1], 1, 'struct member passed as out argument')
case('nio_inout_loop_acc', dict(u=(0.1, 0, 0, 0)), 'uniform vec4 u; void acc(inout vec3 s, float k) { s += vec3(k, k * 0.5, 0.0); }', 'vec3 s = vec3(0.0); for (int i = 0; i < 4; i++) acc(s, u.x * float(i)); gl_FragColor = vec4(s, 1.0);', lambda: [0.1 * 6, 0.1 * 3, 0, 1], 2, 'inout vec3 accumulated by a call per iteration: k = .1*i, sum = (.6, .3, 0)')
case('nio_out_before_return', dict(u=(0.7, 0, 0, 0)), 'uniform vec4 u; float f(float x, out float y) { y = x * 2.0; if (x > 0.5) return 1.0; y = 0.0; return 0.25; }', 'float y; float r = f(u.x, y); gl_FragColor = vec4(r, y * 0.5, 0.0, 1.0);', lambda: [1.0, 0.7, 0, 1], 1, 'out parameter written before an early return: y = 1.4 survives, then not overwritten')
case('nio_const_in_struct_ret', dict(), 'struct R { float a; vec2 b; }; R mk(const in float k) { R r; r.a = k; r.b = vec2(k * 2.0, k * 3.0); return r; }', 'R r = mk(0.1); gl_FragColor = vec4(r.a, r.b, 1.0);', lambda: [0.1, 0.2, 0.3, 1], 1, 'struct returned by value from a function taking const in')
# ====================================================================== 5. early returns
case('er_loop', dict(u=(2.5, 0, 0, 0)), 'uniform vec4 u; float find(float k) { for (int i = 0; i < 4; i++) { if (float(i) >= k) return float(i) * 0.25; } return 1.0; }', 'gl_FragColor = vec4(find(u.x), find(9.0), find(0.0), 1.0);', lambda: [0.75, 1.0, 0.0, 1], 1, 'return from inside a loop; and the fall-through return')
case('er_nested_branch', dict(u=(0.6, 0, 0, 0)), 'uniform vec4 u; float f(float x) { if (x > 0.5) { if (x > 0.75) return 1.0; return 0.75; } return 0.25; }', 'gl_FragColor = vec4(f(u.x), f(0.9), f(0.1), 1.0);', lambda: [0.75, 1.0, 0.25, 1], 1, 'nested-branch returns')
case('er_main_taken', dict(u=(1.0, 0, 0, 0)), 'uniform vec4 u;', 'gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0); if (u.x > 0.5) return; gl_FragColor = vec4(0.0, 1.0, 0.0, 1.0);', lambda: RED, 1, 'return in main after the first write: colour stays red')
case('er_main_not_taken', dict(u=(0.0, 0, 0, 0)), 'uniform vec4 u;', 'gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0); if (u.x > 0.5) return; gl_FragColor = vec4(0.0, 1.0, 0.0, 1.0);', lambda: [0, 1, 0, 1], 1, 'return in main not taken: colour becomes green')
case('er_loop_in_loop', dict(u=(0.5, 0, 0, 0)), 'uniform vec4 u; float scan(float k) { for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) if (float(i * 3 + j) * 0.125 > k) return float(i) * 0.5 + float(j) * 0.125; return 9.0; }', 'gl_FragColor = vec4(scan(u.x), scan(2.0) * 0.1, 0.0, 1.0);', lambda: [0.5 * 1 + 0.125 * 2, 0.9, 0, 1], 1, 'return from the inner of two nested loops: first i*3+j with (i*3+j)/8 > .5 is 5 (i=1, j=2)')
case('er_vec_ret', dict(u=(0.2, 0, 0, 0)), 'uniform vec4 u; vec3 f(float x) { if (x < 0.5) return vec3(x, 0.5, 1.0); return vec3(1.0); }', 'gl_FragColor = vec4(f(u.x), f(0.9).y);', lambda: [0.2, 0.5, 1.0, 1.0], 1, 'vec3 early return')
case('er_discard_then_return', dict(u=(1.0, 0, 0, 0)), 'uniform vec4 u; void maybe(float v) { if (v > 0.5) discard; }', 'maybe(u.x); gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0);', [('16,16', CLEAR)], 1, 'discard inside a called function: pixel keeps the clear colour')
# ====================================================================== 6. matrices in loops
def mm2(a, b): return [a[0]*b[0] + a[2]*b[1], a[1]*b[0] + a[3]*b[1], a[0]*b[2] + a[2]*b[3], a[1]*b[2] + a[3]*b[3]]   # column-major 2x2
def shear3():
    m = [1, 0, 0, 1]
    for i in range(3): m = mm2(m, [1, 0.5, 0, 1])
    return m
case('ml_mat2_loop', dict(), '', 'mat2 m = mat2(1.0); for (int i = 0; i < 3; i++) m = m * mat2(1.0, 0.5, 0.0, 1.0); gl_FragColor = vec4(m[0], m[1]) * 0.5;', lambda: [x * 0.5 for x in shear3()], 1, 'mat2 shear applied 3 times: columns (1,1.5),(0,1), scaled by .5')
def rot3():
    th = 30 * math.pi / 180; c = f32(math.cos(th)); s = f32(math.sin(th)); v = [1, 0]
    for i in range(3): v = [c * v[0] - s * v[1], s * v[0] + c * v[1]]
    return [v[0] * 0.5 + 0.5, v[1], 0.0, 1.0]
case('ml_mat3_rotate', dict(u=(math.cos(30 * math.pi / 180), math.sin(30 * math.pi / 180), 0, 0)), 'uniform vec4 u;', 'mat3 r = mat3(u.x, u.y, 0.0, -u.y, u.x, 0.0, 0.0, 0.0, 1.0); vec3 v = vec3(1.0, 0.0, 0.0); for (int i = 0; i < 3; i++) v = r * v; gl_FragColor = vec4(v.x * 0.5 + 0.5, v.y, v.z, 1.0);', rot3, 2, 'rotate (1,0,0) by 30 degrees three times = (0,1,0)')
case('ml_mat4_translate', dict(m=(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0.1, 0.2, 0.3, 1)), 'uniform mat4 m;', 'vec4 v = vec4(0.0, 0.0, 0.0, 1.0); for (int i = 0; i < 3; i++) v = m * v; gl_FragColor = v;', lambda: [0.3, 0.6, 0.9, 1], 2, 'uniform mat4 translation applied 3 times to (0,0,0,1)')
MC = [0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 1.0, 0.1, 0.2, 0.3, 0.4, 0.5, 0.6]
case('ml_column_index', dict(m=tuple(MC)), 'uniform mat4 m;', 'vec4 s = vec4(0.0); for (int i = 0; i < 4; i++) s += m[i]; gl_FragColor = s * 0.25;', lambda: [sum(MC[c * 4 + r] for c in range(4)) * 0.25 for r in range(4)], 2, 'uniform mat4 columns indexed by the loop counter')
MA = [(0.5, 0.1, 0.2, 0.9), (1.0, 0.0, 0.5, 1.0), (0.8, 0.3, 0.0, 0.6)]
def marr():
    m = [1, 0, 0, 1]
    for a in MA: m = mm2(m, list(a))
    return m
case('ml_mat_array', dict(ma=tuple(x for a in MA for x in a)), 'uniform mat2 ma[3];', 'mat2 m = mat2(1.0); for (int i = 0; i < 3; i++) m = m * ma[i]; gl_FragColor = vec4(m[0], m[1]);', marr, 2, 'product of a uniform mat2 array in a loop')
case('ml_compmult', dict(m=(0.9, 0.8, 0.7, 0.6)), 'uniform mat2 m;', 'mat2 a = m; for (int i = 0; i < 3; i++) a = matrixCompMult(a, m); gl_FragColor = vec4(a[0], a[1]);', lambda: [x ** 4 for x in (0.9, 0.8, 0.7, 0.6)], 2, 'matrixCompMult applied 3 times = component^4')
case('ml_transpose_120', dict(m=tuple(MC[:6])), 'uniform mat2x3 m;', 'mat3x2 t = transpose(m); vec2 s = vec2(0.0); for (int i = 0; i < 3; i++) s += t[i]; gl_FragColor = vec4(s, 0.0, 1.0);', lambda: [MC[0] + MC[1] + MC[2], MC[3] + MC[4] + MC[5], 0, 1], 2, HO + 'transpose of a non-square matrix, columns summed: m is mat2x3 (2 columns of 3): t[i] = (m[0][i], m[1][i])', ver='120')
case('ml_vec_mat_loop', dict(m=tuple(MC[:4])), 'uniform mat2 m;', 'vec2 v = vec2(1.0, 0.5); for (int i = 0; i < 3; i++) v = v * m; gl_FragColor = vec4(v, 0.0, 1.0);', lambda: (lambda v: [v[0], v[1], 0, 1])(functools.reduce(lambda v, _: [v[0] * MC[0] + v[1] * MC[1], v[0] * MC[2] + v[1] * MC[3]], range(3), [1.0, 0.5])), 2, 'row-vector times mat2 three times: (v*m)[j] = dot(v, column j)')
# ====================================================================== 7. vec/ivec/bvec mixing
case('mx_ivec_loop', dict(), '', 'ivec3 iv = ivec3(1, 2, 3); for (int i = 0; i < 3; i++) iv += ivec3(i); gl_FragColor = vec4(vec3(iv) * 0.1, 1.0);', lambda: [0.4, 0.5, 0.6, 1], 1, 'ivec3 incremented by ivec3(i): (1,2,3)+(0+1+2)')
case('mx_bvec_lessthan', dict(u=(0.2, 0.5, 0.8, 0.5)), 'uniform vec4 u;', 'bvec4 b = lessThan(u, vec4(0.5)); gl_FragColor = vec4(b);', lambda: [1, 0, 0, 0], 1, 'bvec4 from lessThan, converted with vec4(bvec4): (.2<.5, .5<.5, .8<.5, .5<.5)')
case('mx_bvec_any_all_not', dict(u=(0.2, 0.5, 0.8, 0.5)), 'uniform vec4 u;', 'bvec4 b = lessThan(u, vec4(0.6)); gl_FragColor = vec4(float(any(b)), float(all(b)), float(any(not(b))), float(all(not(b))));', lambda: [1, 0, 1, 0], 1, 'any/all/not over a bvec4 (T,T,F,T)')
case('mx_ivec_compare', dict(), '', 'ivec2 a = ivec2(3, 4); ivec2 b = ivec2(3, 5); gl_FragColor = vec4(equal(a, b), notEqual(a, b));', lambda: [1, 0, 0, 1], 1, 'equal/notEqual on ivec2 packed into one vec4: equal=(T,F), notEqual=(F,T)')
case('mx_ctor_mixed', dict(), '', 'gl_FragColor = vec4(ivec2(1, 2), bvec2(true, false)) * 0.5;', lambda: [0.5, 1.0, 0.5, 0.0], 1, 'vec4(ivec2, bvec2) constructor mixing types')
case('mx_int_div', dict(), '', 'int a = 7; int b = 2; gl_FragColor = vec4(float(a / b), float(a / b + 1), float((a - 1) / b), float(b / a)) * 0.25;', lambda: [0.75, 1.0, 0.75, 0.0], 1, 'integer division truncates: 7/2=3, 4, 6/2=3, 2/7=0')
case('mx_bool_float_ctor', dict(u=(0.0, 1.0, 0.5, 0.0)), 'uniform vec4 u;', 'gl_FragColor = vec4(float(bool(u.x)), float(bool(u.y)), float(bool(u.z)), float(true) * 0.5);', lambda: [0, 1, 1, 0.5], 1, 'float->bool->float: 0 -> false, nonzero -> true')
case('mx_ivec_index_loop', dict(), '', 'ivec4 iv = ivec4(3, 1, 2, 0); float a[4]; a[0] = 0.1; a[1] = 0.2; a[2] = 0.3; a[3] = 0.4; vec4 r = vec4(0.0); for (int i = 0; i < 4; i++) r[i] = a[iv[i]]; gl_FragColor = r;', lambda: [0.4, 0.2, 0.3, 0.1], 1, 'array element chosen by an ivec4 component, vec component written by loop index')
case('mx_ivec_sw_assign', dict(), '', 'ivec4 v = ivec4(1, 2, 3, 4); v.yz = ivec2(7, 8); v.w += 1; gl_FragColor = vec4(v) * 0.1;', lambda: [0.1, 0.7, 0.8, 0.5], 1, 'ivec swizzle assignment and compound op')
case('mx_bvec_select', dict(u=(0.3, 0.9, 0, 0)), 'uniform vec4 u;', 'bvec2 b = greaterThan(u.xy, vec2(0.5)); vec2 r = vec2(b.x ? 1.0 : 0.25, b.y ? 1.0 : 0.25); gl_FragColor = vec4(r, 0.0, 1.0);', lambda: [0.25, 1.0, 0, 1], 1, 'bvec2 components used as ternary conditions')
case('mx_ivec_to_vec', dict(), '', 'ivec3 a = ivec3(5, 6, 7); vec3 f = vec3(a) * 0.125; int k = 3; gl_FragColor = vec4(f.xy, float(k) * 0.125, 1.0);', lambda: [0.625, 0.75, 0.375, 1], 1, 'ivec -> vec constructor and int -> float')
# ====================================================================== 8. discard in loops
def dc(name, decl, body, results, note, **kw): case(name, kw.pop('unif', dict()), decl, body, results, 1, note, **kw)
dc('dl_nested', 'uniform vec4 u;', 'for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) if (i == 2 && j == 1 && u.x > 0.5) discard; gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0);', [('16,16', CLEAR)], 'discard in the inner of two nested loops (taken): clear colour', unif=dict(u=(1, 0, 0, 0)))
dc('dl_not_taken', 'uniform vec4 u;', 'for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) if (i == 2 && j == 1 && u.x > 0.5) discard; gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0);', [('16,16', RED)], 'same shader, discard not taken (u.x = 0): red', unif=dict(u=(0, 0, 0, 0)))
dc('dl_in_function', 'void kill(float v) { if (v > 0.5) discard; }', 'float s = 0.0; for (int i = 0; i < 4; i++) { s += 0.25; kill(s); } gl_FragColor = vec4(s, 0.0, 0.0, 1.0);', [('16,16', CLEAR)], 'discard inside a function called per iteration: s reaches .75 at i=2 -> discarded')
dc('dl_after_texture', 'uniform sampler2D tex;', 'float a = 0.0; for (int i = 0; i < 4; i++) a += texture2D(tex, vec2((float(i) + 0.5) * 0.25, 0.125)).x; if (a > 0.4) discard; gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0);',
   [('16,16', CLEAR if sum(TEX[0][c][0] for c in range(4)) / 255 > 0.4 else RED)], 'discard after a texture-sampling loop on the accumulated value (row 0 red sum/255 = %.3f)' % (sum(TEX[0][c][0] for c in range(4)) / 255), tex=T4F, unif=dict(tex=(0,)))
dc('dl_loop_break_first', 'uniform vec4 u;', 'for (int i = 0; i < 4; i++) { if (i == 2) break; if (gl_FragCoord.x < 8.0 && i == 1) discard; } gl_FragColor = vec4(0.0, 1.0, 0.0, 1.0);', [('4,16', CLEAR), ('24,16', [0, 1, 0, 1])], 'discard in iteration 1 for x<8 only; break at 2 for the rest', unif=dict(u=(0, 0, 0, 0)))
dc('dl_counter', '', 'int n = 0; for (int i = 0; i < 6; i++) { if (gl_FragCoord.x > float(i) * 6.0) n++; } if (n < 3) discard; gl_FragColor = vec4(float(n) * 0.125, 0.0, 0.0, 1.0);', [('2,16', CLEAR), ('16,16', [3 * 0.125, 0, 0, 1]), ('30,16', [6 * 0.125, 0, 0, 1])], 'per-pixel count of thresholds crossed; fewer than 3 discards (x=2.5 crosses 1; 16.5 crosses 3 (0,6,12); 30.5 crosses 6)')
# ====================================================================== 9. built-in varyings
case('gv_fragcoord_func', dict(), 'float f(vec4 c) { return c.x / 32.0; }', 'gl_FragColor = vec4(f(gl_FragCoord), gl_FragCoord.y / 32.0, gl_FragCoord.z, 1.0);', lambda: [16.5 / 32, 16.5 / 32, 0.5, 1], 2, 'gl_FragCoord passed to a function by value')
case('gv_fragcoord_loop', dict(), '', 'float s = 0.0; for (int i = 0; i < 4; i++) s += gl_FragCoord.x * 0.25 + float(i); gl_FragColor = vec4(s / 64.0, 0.0, 0.0, 1.0);', lambda: [(16.5 + 6.0) / 64, 0, 0, 1], 2, 'gl_FragCoord read in a loop: 4*(16.5/4) + 0+1+2+3')
case('gv_frontfacing_branch', dict(), '', 'if (!gl_FrontFacing) discard; gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0);', lambda: RED, 1, 'front facing quad: not discarded')
case('gv_frontfacing_loop', dict(), '', 'float s = 0.0; for (int i = 0; i < 3; i++) s += gl_FrontFacing ? 0.25 : 0.5; gl_FragColor = vec4(s, 0.0, 0.0, 1.0);', lambda: [0.75, 0, 0, 1], 1, 'gl_FrontFacing in a loop, front face: 3*.25')
case('gv_frontfacing_loop_back', dict(), '', 'float s = 0.0; for (int i = 0; i < 3; i++) s += gl_FrontFacing ? 0.25 : 0.5; gl_FragColor = vec4(s * 0.5, 0.0, 0.0, 1.0);', lambda: [0.75, 0, 0, 1], 1, 'same loop with reversed winding (kind=backface): 3*.5*.5', kind='backface')
case('gv_pointcoord_loop_120', dict(), '', 'float s = 0.0; for (int i = 0; i < 2; i++) s += gl_PointCoord.x * 0.5; gl_FragColor = vec4(s, gl_PointCoord.y, 0.0, 1.0);', lambda: [0.53125, 0.53125, 0, 1], 6, HO + 'gl_PointCoord in a loop; 16-pixel point at (16,16): (16.5-8)/16 = 0.53125; kind=point,size=16', ver='120', kind='point,size=16')
case('gv_texcoord_loop', dict(), '', 'vec2 t = vec2(0.0); for (int i = 0; i < 4; i++) t += gl_TexCoord[0].st * 0.25; gl_FragColor = vec4(t, 0.0, 1.0);', lambda: [0.515625, 0.515625, 0, 1], 2, 'interpolated texcoord accumulated in a loop = tc')
case('gv_color_branch', dict(), '', 'if (gl_Color.r > 0.5) gl_FragColor = vec4(gl_Color.rgb * 0.5, 1.0); else gl_FragColor = vec4(0.0, 0.0, 1.0, 1.0);', lambda: [0.5, 0.5, 0.5, 1], 1, 'default colour white: gl_Color.rgb*.5 in a branch')
# ====================================================================== emit
exec(src[src.index("# ---------- emit ----------"):].replace("'arith2/%s","'arith4/%s").replace("fn = 'b_%s.frag'", "fn = 'd_%s.frag'"))
