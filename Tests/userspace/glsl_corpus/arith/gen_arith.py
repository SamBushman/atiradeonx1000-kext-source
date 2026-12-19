#!/usr/bin/env python3
"""Arithmetic-heavy fragment shaders with CPU reference values (fork F, Dec 19; request: G/coordinator).
manifest.tsv (same columns as ../glsl120/manifest.tsv): file, uniforms (`name=v1,v2,..;name2=..`, matrices column-major, ints plain), expected_rgba, expected_rgba8 (=round(clamp(x)*255)), tolerance_8bit (per channel, per case), note.
GLSL 1.10 source (no #version line) unless the case needs 1.20. Inputs come from uniforms so the compiler cannot constant-fold the math; the CPU reference is double precision math.
tolerance_8bit: 1 exact arithmetic (+ - * / compare/select), 3 for sqrt/inversesqrt/normalize/length/dot chains/loops/matrices, 8 for sin/cos/exp/log/pow (X1900 reduced-precision builtins, see skill ati-x1900-driver-quirks), 24 for compound transcendental chains, noise=expected 0 (spec allows 0).
Texture cases need sampler2D `tex` bound to texture.txt (4x4 RGBA8, nearest, clamp) -- see tex_4x4.txt; uniform `tex=0`."""
import math, os
os.makedirs('.', exist_ok=True)
C = []
def case(name, unif, body, ref, tol, note, ver=None, decl=''):
    C.append((name, unif, body, ref, tol, note, ver, decl))
import struct
def f32(x): return struct.unpack('f', struct.pack('f', x))[0]
def clamp(x): return max(0.0, min(1.0, x))
def fract(x): return x - math.floor(x)
def mix(a, b, t): return a * (1 - t) + b * t
def sstep(e0, e1, x):
    t = clamp((x - e0) / (e1 - e0)); return t * t * (3 - 2 * t)
def sign(x): return 1.0 if x > 0 else (-1.0 if x < 0 else 0.0)
def glmod(x, y): return x - y * math.floor(x / y)
U = 'uniform vec4 u; uniform vec4 w;'
uv = dict(u=(0.3, 0.7, 1.5, 2.0), w=(0.6, 0.25, 0.8, 0.1))
u0, u1, u2, u3 = uv['u']; w0, w1, w2, w3 = uv['w']
def mk(f):  # unary builtin on u.xyz -> rgb scaled
    return f
def U2S(d): return ';'.join('%s=%s' % (k, ','.join('%g' % x for x in v)) for k, v in d.items())
# ---- builtin math ----
case('sin', uv, 'gl_FragColor = vec4(sin(u.x)*0.5+0.5, sin(u.y)*0.5+0.5, sin(u.z)*0.5+0.5, 1.0);', lambda: [math.sin(u0)*.5+.5, math.sin(u1)*.5+.5, math.sin(u2)*.5+.5, 1], 8, 'sin')
case('cos', uv, 'gl_FragColor = vec4(cos(u.x)*0.5+0.5, cos(u.y)*0.5+0.5, cos(u.z)*0.5+0.5, 1.0);', lambda: [math.cos(u0)*.5+.5, math.cos(u1)*.5+.5, math.cos(u2)*.5+.5, 1], 8, 'cos')
case('sin_large', dict(u=(10.0, 20.5, 31.4, 1.0), w=(0, 0, 0, 0)), 'gl_FragColor = vec4(sin(u.x)*0.5+0.5, sin(u.y)*0.5+0.5, cos(u.z)*0.5+0.5, 1.0);', lambda: [math.sin(10.0)*.5+.5, math.sin(20.5)*.5+.5, math.cos(31.4)*.5+.5, 1], 24, 'sin/cos of large arguments (range reduction)')
case('tan', uv, 'gl_FragColor = vec4(tan(u.x)*0.5, tan(u.y)*0.25, tan(w.x)*0.5, 1.0);', lambda: [math.tan(u0)*.5, math.tan(u1)*.25, math.tan(w0)*.5, 1], 12, 'tan')
case('asin_acos_atan', uv, 'gl_FragColor = vec4(asin(w.x)/3.14159265, acos(w.y)/3.14159265, atan(u.z)/3.14159265, atan(u.y, u.x)/3.14159265);', lambda: [math.asin(w0)/math.pi, math.acos(w1)/math.pi, math.atan(u2)/math.pi, math.atan2(u1, u0)/math.pi], 12, 'asin acos atan atan2')
case('pow', uv, 'gl_FragColor = vec4(pow(u.x, 2.0), pow(w.x, w.y), pow(w.z, 3.0), pow(2.0, -u.y));', lambda: [u0**2, w0**w1, w2**3, 2**(-u1)], 8, 'pow')
case('exp_log', uv, 'gl_FragColor = vec4(exp(-u.x), exp2(-w.x), log(u.z)*0.5, log2(u.w)*0.5);', lambda: [math.exp(-u0), 2**(-w0), math.log(u2)*.5, math.log2(u3)*.5], 8, 'exp exp2 log log2')
case('sqrt_inversesqrt', uv, 'gl_FragColor = vec4(sqrt(w.x), sqrt(u.z)*0.5, inversesqrt(u.w)*0.5, 1.0/sqrt(u.x)*0.25);', lambda: [math.sqrt(w0), math.sqrt(u2)*.5, 1/math.sqrt(u3)*.5, 1/math.sqrt(u0)*.25], 4, 'sqrt inversesqrt')
case('mod_floor_fract', uv, 'gl_FragColor = vec4(mod(u.z, 0.4)*2.0, floor(u.z*2.0)*0.25, fract(u.w*u.x*1.5), ceil(u.x*3.0)*0.2);', lambda: [glmod(u2, .4)*2, math.floor(u2*2)*.25, fract(u3*u0*1.5), math.ceil(u0*3)*.2], 3, 'mod floor fract ceil')
case('mod_negative', dict(u=(-0.7, 0.3, 1.0, 0.0), w=(0, 0, 0, 0)), 'gl_FragColor = vec4(mod(u.x, 0.5)*2.0, fract(u.x), mod(-u.y, 0.25)*4.0, floor(u.x)*-0.5);', lambda: [glmod(-.7, .5)*2, fract(-.7), glmod(-.3, .25)*4, math.floor(-.7)*-.5], 3, 'mod/fract/floor with negative arguments (GLSL: x - y*floor(x/y))')
case('abs_sign', dict(u=(-0.3, 0.6, -2.0, 0.0), w=(0, 0, 0, 0)), 'gl_FragColor = vec4(abs(u.x), abs(u.z)*0.25, sign(u.x)*-0.5+0.5, sign(u.w)+0.5);', lambda: [.3, .5, .5+.5, .5], 1, 'abs sign (sign(0)=0)')
case('min_max_clamp', uv, 'gl_FragColor = vec4(min(u.x, w.x), max(u.x, w.y), clamp(u.z, 0.2, 0.9), clamp(u.y, w.y, w.z));', lambda: [min(u0, w0), max(u0, w1), clamp(u2) if False else max(.2, min(.9, u2)), max(w1, min(w2, u1))], 1, 'min max clamp')
case('mix_step_smoothstep', uv, 'gl_FragColor = vec4(mix(u.x, u.y, w.x), step(w.y, u.x), smoothstep(0.1, 0.9, u.y), smoothstep(w.w, w.z, u.x));', lambda: [mix(u0, u1, w0), 1.0 if u0 >= w1 else 0.0, sstep(.1, .9, u1), sstep(w3, w2, u0)], 3, 'mix step smoothstep')
case('smoothstep_edges', dict(u=(0.0, 0.5, 1.0, 1.5), w=(0.2, 0.8, 0, 0)), 'gl_FragColor = vec4(smoothstep(w.x, w.y, u.x), smoothstep(w.x, w.y, u.y), smoothstep(w.x, w.y, u.z), smoothstep(w.x, w.y, u.w));', lambda: [sstep(.2, .8, 0), sstep(.2, .8, .5), sstep(.2, .8, 1), sstep(.2, .8, 1.5)], 2, 'smoothstep at/below/above edges (0,0.5,1,1)')
case('vec_dot_cross', dict(u=(0.3, 0.7, 0.5, 0.0), w=(0.6, 0.25, 0.8, 0.0)), 'vec3 a = u.xyz; vec3 b = w.xyz; vec3 c = cross(a, b); gl_FragColor = vec4(dot(a, b)*0.5, abs(c.x), abs(c.y), abs(c.z));', lambda: (lambda a, b: [(sum(x*y for x, y in zip(a, b)))*.5, abs(a[1]*b[2]-a[2]*b[1]), abs(a[2]*b[0]-a[0]*b[2]), abs(a[0]*b[1]-a[1]*b[0])])((.3, .7, .5), (.6, .25, .8)), 3, 'dot cross')
case('normalize_length_distance', dict(u=(0.3, 0.7, 0.5, 0.0), w=(0.6, 0.25, 0.8, 0.0)), 'vec3 n = normalize(u.xyz); gl_FragColor = vec4(n.x, n.y, length(w.xyz)*0.5, distance(u.xyz, w.xyz));', lambda: (lambda n: [.3/n, .7/n, math.sqrt(.36+.0625+.64)*.5, math.sqrt(.09+.2025+.09)])(math.sqrt(.09+.49+.25)), 3, 'normalize length distance')
case('reflect_refract_faceforward', dict(u=(0.6, -0.8, 0.0, 0.0), w=(0.0, 1.0, 0.0, 0.0)), 'vec3 r = reflect(u.xyz, w.xyz); vec3 t = refract(u.xyz, w.xyz, 0.75); gl_FragColor = vec4(r.x, r.y, t.x, abs(t.y));', lambda: (lambda: (lambda r, k: [r[0], r[1], .75*.6, abs(.75*-.8 - (.75*(-.8)+math.sqrt(k)))])([.6, .8], 1-.75*.75*(1-.64)))(), 8, 'reflect refract (incident (0.6,-0.8,0) normal (0,1,0), eta 0.75)')
case('mix_vec', uv, 'gl_FragColor = mix(u, w, 0.25)*0.5;', lambda: [.5*mix(a, b, .25) for a, b in zip(uv['u'], uv['w'])], 2, 'mix on vec4')
case('trig_identity', dict(u=(0.7, 1.1, 2.3, 0.4), w=(0, 0, 0, 0)), 'gl_FragColor = vec4(sin(u.x)*sin(u.x)+cos(u.x)*cos(u.x), sin(u.y+u.z)-(sin(u.y)*cos(u.z)+cos(u.y)*sin(u.z))+0.5, exp(log(u.w))*2.0, pow(u.z, 0.5)-sqrt(u.z)+0.5);', lambda: [1.0, .5, .8, .5], 12, 'identities that should land on constants (accumulated builtin error)')
# ---- loops and branches ----
case('loop_sum', dict(u=(8.0, 0.1, 0.0, 0.0), w=(0, 0, 0, 0)), 'float s = 0.0; for (int i = 0; i < 8; i++) s += u.y*float(i+1); gl_FragColor = vec4(s*0.1, 0.0, 0.0, 1.0);', lambda: [sum(.1*(i+1) for i in range(8))*.1, 0, 0, 1], 2, 'constant-trip for loop accumulation (36*0.1*0.1)')
case('loop_nested', dict(u=(0.02, 0.0, 0.0, 0.0), w=(0, 0, 0, 0)), 'float s = 0.0; for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) s += u.x*float(i*j); gl_FragColor = vec4(s, 0.0, 0.0, 1.0);', lambda: [sum(.02*i*j for i in range(4) for j in range(4)), 0, 0, 1], 2, 'nested loops (sum i*j = 36)')
case('loop_break', dict(u=(0.125, 0.0, 0.0, 0.0), w=(0.5, 0, 0, 0)), 'float s = 0.0; for (int i = 0; i < 16; i++) { s += u.x; if (s > w.x) break; } gl_FragColor = vec4(s, 0.0, 0.0, 1.0);', lambda: [0.625, 0, 0, 1], 2, 'break on data-dependent condition (stops at 0.625)')
case('branch_nested', uv, 'float r; if (u.x > w.x) { if (u.y > w.y) r = 0.9; else r = 0.6; } else { r = 0.3; } float g = (u.z < 1.0) ? 0.2 : 0.8; gl_FragColor = vec4(r, g, w.x > u.x ? 1.0 : 0.0, 1.0);', lambda: [.6 if False else .9 if (u0 > w0) is False else 0, 0, 0, 1], 1, '__PLACEHOLDER__')
case('while_newton', dict(u=(2.0, 0.0, 0.0, 0.0), w=(0, 0, 0, 0)), 'float x = 1.0; for (int i = 0; i < 6; i++) x = 0.5*(x + u.x/x); gl_FragColor = vec4(x*0.5, 0.0, 0.0, 1.0);', lambda: [math.sqrt(2)*.5, 0, 0, 1], 3, 'Newton iteration for sqrt(2) (6 steps)')
case('loop_continue_mix', dict(u=(0.1, 0.0, 0.0, 0.0), w=(0, 0, 0, 0)), 'float s = 0.0; for (int i = 0; i < 10; i++) { if (mod(float(i), 2.0) < 0.5) continue; s += u.x; } gl_FragColor = vec4(s, 0.0, 0.0, 1.0);', lambda: [.5, 0, 0, 1], 2, 'continue skipping even i (5 iterations)')
# ---- derivatives ----
case('dfdx_fragcoord', dict(u=(0.5, 0, 0, 0), w=(0, 0, 0, 0)), 'gl_FragColor = vec4(dFdx(gl_FragCoord.x)*u.x, dFdy(gl_FragCoord.y)*u.x, fwidth(gl_FragCoord.x+gl_FragCoord.y)*0.25, 1.0);', lambda: [.5, .5, 2*.25 if False else (2.0)*.25, 1], 3, 'dFdx/dFdy/fwidth of gl_FragCoord (1,1,2); fwidth uses |dx|+|dy| = 2', ver='110')
case('dfdx_constant', dict(u=(0.7, 0, 0, 0), w=(0, 0, 0, 0)), 'gl_FragColor = vec4(dFdx(u.x)+0.25, dFdy(u.x)+0.5, fwidth(u.x)+0.75, 1.0);', lambda: [.25, .5, .75, 1], 1, 'derivatives of a uniform are 0')
# ---- matrices ----
case('mat2_mul', dict(m=(1.0, 0.5, 0.25, 2.0), u=(0.3, 0.7, 0, 0)), 'gl_FragColor = vec4(m*u.xy*0.5, 0.0, 1.0);', lambda: [(1*.3+.25*.7)*.5, (.5*.3+2*.7)*.5, 0, 1], 2, 'mat2 (column-major 1,0.5 | 0.25,2) times vec2', decl='uniform mat2 m; uniform vec4 u;')
case('mat3_mul_transpose', dict(m=(0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9), u=(1.0, 0.5, 0.25, 0)), 'vec3 v = m*u.xyz; vec3 t = u.xyz*m; gl_FragColor = vec4(v.x*0.25, v.y*0.25, t.x*0.25, t.z*0.25);', lambda: (lambda m, v: [(m[0]*v[0]+m[3]*v[1]+m[6]*v[2])*.25, (m[1]*v[0]+m[4]*v[1]+m[7]*v[2])*.25, (v[0]*m[0]+v[1]*m[1]+v[2]*m[2])*.25, (v[0]*m[6]+v[1]*m[7]+v[2]*m[8])*.25])((.1, .2, .3, .4, .5, .6, .7, .8, .9), (1, .5, .25)), 3, 'mat3*vec3 and vec3*mat3 (column-major)', decl='uniform mat3 m; uniform vec4 u;')
case('mat4_mul', dict(m=tuple(0.05*(i+1) for i in range(16)), u=(1.0, 0.5, 0.25, 0.125)), 'vec4 v = m*u; gl_FragColor = v*0.5;', lambda: [sum(0.05*((c*4+r)+1)*x for c, x in enumerate((1, .5, .25, .125)))*.5 for r in range(4)], 3, 'mat4*vec4', decl='uniform mat4 m; uniform vec4 u;')
case('mat4_mat4', dict(m=tuple(0.1*(i%5+1) for i in range(16)), n=tuple(0.05*((i*3)%7+1) for i in range(16)), u=(1.0, 0.5, 0.25, 0.125)), 'mat4 p = m*n; vec4 v = p*u; gl_FragColor = v*0.4;', lambda: (lambda M, N, u: (lambda P: [sum(P[c*4+r]*u[c] for c in range(4))*.4 for r in range(4)])([sum(M[k*4+r]*N[c*4+k] for k in range(4)) for c in range(4) for r in range(4)]))(tuple(0.1*(i%5+1) for i in range(16)), tuple(0.05*((i*3)%7+1) for i in range(16)), (1, .5, .25, .125)), 4, 'mat4*mat4 then *vec4', decl='uniform mat4 m; uniform mat4 n; uniform vec4 u;')
case('matrixCompMult_outer', dict(u=(0.5, 0.25, 0, 0), w=(2.0, 4.0, 0, 0)), 'mat2 a = mat2(u.x, u.y, u.y, u.x); mat2 b = mat2(w.x, w.y, w.y, w.x); mat2 c = matrixCompMult(a, b); gl_FragColor = vec4(c[0][0], c[0][1], c[1][0], c[1][1]);', lambda: [1.0, 1.0, 1.0, 1.0], 1, 'matrixCompMult', ver='110')
# ---- noise ----
case('noise1', dict(u=(0.3, 0.7, 0.5, 0.1), w=(0, 0, 0, 0)), 'gl_FragColor = vec4(noise1(u.x)*0.5+0.5, noise1(u.xy)*0.5+0.5 , noise1(u.xyz)*0.5+0.5, 1.0);', lambda: [.5, .5, .5, 1], 130, 'noise1 -- on this driver may return 0 (spec allows); expected 0.5 (noise 0), tolerance covers [-1,1]*0.5. Report the value; a non-zero noise() is a driver choice', decl=U)
# ---- composite / precision ----
case('horner_poly', dict(u=(0.3, 0.7, 1.5, 2.0), w=(0.6, 0.25, 0.8, 0.1)), 'float x = u.x; float p = ((((w.x*x + w.y)*x + w.z)*x + w.w)*x + u.y)*x + u.z; gl_FragColor = vec4(p*0.1, 0.0, 0.0, 1.0);', lambda: (lambda x: [(((((w0*x+w1)*x+w2)*x+w3)*x+u1)*x+u2)*.1, 0, 0, 1])(u0), 2, 'degree-5 Horner polynomial')
case('long_chain_mul', dict(u=(1.01, 0.99, 1.003, 0.997), w=(0, 0, 0, 0)), 'float x = 0.5; for (int i = 0; i < 20; i++) { x *= u.x; x *= u.y; x *= u.z; x *= u.w; } gl_FragColor = vec4(x, 0.0, 0.0, 1.0);', lambda: [0.5*(1.01*.99*1.003*.997)**20, 0, 0, 1], 3, '80 dependent multiplies: float32 rounding accumulation')
case('cancellation', dict(u=(0.123456, 0.123457, 0, 0), w=(0, 0, 0, 0)), 'gl_FragColor = vec4((u.y-u.x)*100000.0, 0.0, 0.0, 1.0);', lambda: [(f32(0.123457)-f32(0.123456))*100000, 0, 0, 1], 6, 'catastrophic cancellation: (a-b)*1e4 with a-b ~1e-6; float32 spacing near 0.12 is 7.5e-9, so ~1% relative; larger error means reduced-precision subtract')
case('div_rcp', dict(u=(3.0, 7.0, 0.3, 0.9), w=(0, 0, 0, 0)), 'gl_FragColor = vec4(1.0/u.x, u.x/u.y, u.z/u.w, 1.0/(u.y*u.y)*5.0);', lambda: [1/3, 3/7, .3/.9, 5/49], 3, 'division / reciprocal')
case('int_ops', dict(u=(0.0, 0.0, 0.0, 0.0), w=(0, 0, 0, 0)), 'int a = 7; int b = 2; gl_FragColor = vec4(float(a/b)*0.25, float(a - b*(a/b))*0.25, float(a*b)*0.05, float(a+b)*0.1);', lambda: [.75, .25, .7, .9], 1, 'int ops: 7/2=3, 7-2*3=1, 14, 9 (constant folded; included for the front end)', decl='')
# ---- texture sampling ----
case('tex_texel', dict(tex=(0,)), 'gl_FragColor = texture2D(tex, vec2(0.125, 0.125));', lambda: [TEX[0][0][0] / 255, TEX[0][0][1] / 255, TEX[0][0][2] / 255, TEX[0][0][3] / 255], 1, 'nearest sample of texel (0,0) (see tex_4x4.txt)', decl='uniform sampler2D tex;')
case('tex_texel_far', dict(tex=(0,)), 'gl_FragColor = texture2D(tex, vec2(0.875, 0.875));', lambda: [TEX[3][3][0] / 255, TEX[3][3][1] / 255, TEX[3][3][2] / 255, TEX[3][3][3] / 255], 1, 'nearest sample of texel (3,3)', decl='uniform sampler2D tex;')
case('tex_scale_bias', dict(tex=(0,), u=(0.5, 0.25, 0, 0)), 'vec4 t = texture2D(tex, vec2(0.375, 0.125)); gl_FragColor = t*u.x + vec4(u.y);', lambda: [TEX[0][1][c] / 255 * .5 + .25 for c in range(4)], 2, 'sample then arithmetic', decl='uniform sampler2D tex; uniform vec4 u;')
case('tex_lod_bias', dict(tex=(0,)), 'gl_FragColor = texture2D(tex, vec2(0.125, 0.625), 0.0);', lambda: [TEX[2][0][c] / 255 for c in range(4)], 1, 'texture2D with bias argument 0', decl='uniform sampler2D tex;')
# ---- compile-limit probes (G reports these as compile/link failures if the 1.1x limits are exceeded) ----
case('big_alu_chain', dict(u=(0.3, 0.7, 1.5, 2.0), w=(0.6, 0.25, 0.8, 0.1)), 'vec4 a = u; for (int i = 0; i < 60; i++) { a = a*w + u*0.5; a = vec4(a.y, a.z, a.w, a.x); } gl_FragColor = clamp(a, 0.0, 1.0);', lambda: (lambda: (lambda a: [clamp(v) for v in a])(__import__('functools').reduce(lambda a, _: (lambda t: (t[1], t[2], t[3], t[0]))([a[k]*uv['w'][k]+uv['u'][k]*.5 for k in range(4)]), range(60), list(uv['u']))))(), 8, 'unrolled 60-iteration ALU chain (instruction-count limit probe)')
case('texture_chain_deps', dict(tex=(0,), u=(0.3, 0.3, 0, 0)), 'vec2 p = u.xy; for (int i = 0; i < 4; i++) p = texture2D(tex, p).xy; gl_FragColor = vec4(p, 0.0, 1.0);', lambda: __import__('functools').reduce(lambda p, _: [TEX[min(3, int(p[1]*4))][min(3, int(p[0]*4))][0]/255, TEX[min(3, int(p[1]*4))][min(3, int(p[0]*4))][1]/255], range(4), [.3, .3]) + [0, 1], 1, 'dependent texture reads x4 (indirection limit probe on 1.1x)', decl='uniform sampler2D tex; uniform vec4 u;')

# ---- int-counter loop probes (added after G's fixed-trip loop finding: for(int i=0;i<8;i++) s+=u.y*float(i+1) gave 8 vs 92) ----
LU = dict(u=(8.0, 0.1, 0.0, 0.0), w=(0, 0, 0, 0))
case('lp_trip1', LU, 'float s = 0.0; for (int i = 0; i < 1; i++) s += u.y*float(i+1); gl_FragColor = vec4(s*2.0, 0.0, 0.0, 1.0);', lambda: [.2, 0, 0, 1], 2, 'trip count 1')
case('lp_trip2', LU, 'float s = 0.0; for (int i = 0; i < 2; i++) s += u.y*float(i+1); gl_FragColor = vec4(s*2.0, 0.0, 0.0, 1.0);', lambda: [.6, 0, 0, 1], 2, 'trip count 2 (0.1+0.2)*2')
case('lp_trip4', LU, 'float s = 0.0; for (int i = 0; i < 4; i++) s += u.y*float(i+1); gl_FragColor = vec4(s*0.5, 0.0, 0.0, 1.0);', lambda: [.5, 0, 0, 1], 2, 'trip count 4 (sum 1..4 = 10 *0.1, *0.5)')
case('lp_trip8_counter_only', LU, 'float s = 0.0; for (int i = 0; i < 8; i++) s += 0.05; gl_FragColor = vec4(s, 0.0, 0.0, 1.0);', lambda: [.4, 0, 0, 1], 2, 'trip count 8, body does not use the counter')
case('lp_trip8_counter_int', LU, 'int n = 0; for (int i = 0; i < 8; i++) n += i; gl_FragColor = vec4(float(n)*0.01, 0.0, 0.0, 1.0);', lambda: [.28, 0, 0, 1], 1, 'int accumulation of the counter (0..7 = 28)')
case('lp_trip8_float_counter', LU, 'float s = 0.0; for (float f = 0.0; f < 8.0; f += 1.0) s += u.y*(f+1.0); gl_FragColor = vec4(s*0.25, 0.0, 0.0, 1.0);', lambda: [3.6*.25, 0, 0, 1], 2, 'float loop counter, same sum 3.6')
case('lp_trip8_down', LU, 'float s = 0.0; for (int i = 8; i > 0; i--) s += u.y*float(i); gl_FragColor = vec4(s*0.25, 0.0, 0.0, 1.0);', lambda: [3.6*.25, 0, 0, 1], 2, 'decrementing int counter')
case('lp_trip8_step2', LU, 'float s = 0.0; for (int i = 0; i < 16; i += 2) s += u.y*float(i+1); gl_FragColor = vec4(s*0.125, 0.0, 0.0, 1.0);', lambda: [sum(.1*(i+1) for i in range(0,16,2))*.125, 0, 0, 1], 2, 'step 2 (sum of 1,3,..,15 = 64 *0.1)')
case('lp_trip16', LU, 'float s = 0.0; for (int i = 0; i < 16; i++) s += u.y*float(i+1); gl_FragColor = vec4(s*0.05, 0.0, 0.0, 1.0);', lambda: [sum(.1*(i+1) for i in range(16))*.05, 0, 0, 1], 3, 'trip count 16 (13.6*0.05)')
case('lp_uniform_bound', dict(u=(8.0, 0.1, 0.0, 0.0), w=(0, 0, 0, 0)), 'float s = 0.0; for (int i = 0; i < int(u.x); i++) s += u.y*float(i+1); gl_FragColor = vec4(s*0.25, 0.0, 0.0, 1.0);', lambda: [3.6*.25, 0, 0, 1], 2, 'uniform-dependent trip count (may be rejected by 1.10 loop rules; report compile failure)')
case('lp_two_counters', LU, 'float s = 0.0; for (int i = 0; i < 4; i++) { for (int j = 0; j < 2; j++) s += u.y*float(i+j); } gl_FragColor = vec4(s*0.5, 0.0, 0.0, 1.0);', lambda: [sum(.1*(i+j) for i in range(4) for j in range(2))*.5, 0, 0, 1], 2, 'nested counters inner trip 2')
# 4x4 texture: TEX[row][col] = (r,g,b,a)
TEX = [[((r*64+c*16) % 256, (c*64+r*16+7) % 256, (r*c*13+5) % 256, 255) for c in range(4)] for r in range(4)]
# fix up the placeholder: nested branch
C = [x for x in C if x[0] != 'branch_nested']
case('branch_nested', uv, 'float r; if (u.x > w.x) { r = 0.9; } else { if (u.y > w.y) r = 0.6; else r = 0.3; } float g = (u.z < 1.0) ? 0.2 : 0.8; gl_FragColor = vec4(r, g, w.x > u.x ? 1.0 : 0.0, 1.0);', lambda: [.3 if not (u0 > w0) and not (u1 > w1) else (.6 if not (u0 > w0) else .9), .2 if u2 < 1 else .8, 1.0 if w0 > u0 else 0.0, 1], 1, 'nested if/else + ternary: u.x=0.3 <= w.x=0.6 -> else, u.y 0.7 > 0.25 -> 0.6')
with open('manifest.tsv', 'w') as m:
    m.write('#file\tuniforms\texpected_rgba\texpected_rgba8\ttolerance_8bit\tnote\n')
    for name, unif, body, ref, tol, note, ver, decl in C:
        r = ref(); assert len(r) == 4, name
        r8 = [int(math.floor(clamp(x) * 255 + 0.5)) for x in r]
        d = decl or U
        src = ('#version 120\n' if ver == '120' else '') + d + '\nvoid main(){ ' + body + ' }\n'
        fn = 'a_%s.frag' % name
        open(fn, 'w').write(src)
        m.write('arith/%s\t%s\t%s\t%s\t%d\t%s\n' % (fn, U2S(unif) if unif else '-', ','.join('%.6f' % clamp(x) if False else '%.6f' % x for x in r), ','.join(map(str, r8)), tol, note))
with open('tex_4x4.txt', 'w') as t:
    t.write('# 4x4 RGBA8 texture, row 0 = t in [0,0.25) (GL row 0), nearest filter, clamp-to-edge; TEX[row][col] = r g b a\n')
    for row in TEX: t.write(' '.join('%d,%d,%d,%d' % px for px in row) + '\n')
print(len(C), 'cases')
