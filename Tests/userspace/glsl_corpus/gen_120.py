#!/usr/bin/env python3
# GLSL 1.20 corpus additions (fork F, Dec 19): (1) '#version 120' variants of the 6 snippets whose head result differed from the manifest (011 012 034 055 124 153);
# (2) 1.20 feature shaders with expected output computed on the CPU here (python, float arithmetic): glsl120_tests.tsv.
import os, re, math
man = open('manifest.tsv').read().splitlines()
add = []
for n in ('011', '012', '026', '034', '055', '124', '153'):
    f = [x for x in os.listdir('.') if x.startswith(n + '_') and x.endswith('.frag') and 'v120' not in x][0]
    src = open(f).read()
    nf = f.replace('.frag', '_v120.frag')
    open(nf, 'w').write('#version 120\n' + src)
    add.append('\t'.join((nf, 'fragment', 'ERROR', 'OK', 'v120', 'same snippet as %s with #version 120: compiles on a GLSL 1.20 compiler (head/GL 2.1); a 1.10 compiler (stock) rejects the version directive' % f)))
set_ = [l for l in man if not any(l.startswith(a.split('\t')[0]) for a in add)]
open('manifest.tsv', 'w').write('\n'.join(set_ + add) + '\n')
# ---- feature shaders: (name, source, uniforms{name:value-list}, expected rgba or None (compile only), note)
T = []
def t(name, body, exp, unif=None, note='', pre=''):
    T.append((name, '#version 120\n' + pre + 'void main(){ ' + body + ' }\n', unif or {}, exp, note))
a = [0.25, 0.5, 0.75]
t('t01_array_ctor_index', 'float a[3] = float[3](0.25,0.5,0.75); gl_FragColor = vec4(a[0],a[1],a[2],1.0);', (0.25, 0.5, 0.75, 1.0), note='array constructor + initializer (GLSL 1.20 4.1.9)')
t('t02_array_length', 'gl_FragColor = vec4(float(w.length())/10.0, float(v.length())/10.0, 0.0, 1.0);', (0.5, 0.3, 0.0, 1.0), note='.length() on arrays: uniform float w[5] (5), varying-free local via uniform vec4 v[3] (3)', pre='uniform float w[5]; uniform vec4 v[3];\n')
t('t03_implicit_int_float', 'int i = 2; float f = 0.25; float g = i * f; float h = 3; gl_FragColor = vec4(g, h/6.0, 0.0, 1.0);', (0.5, 0.5, 0.0, 1.0), note='implicit int->float in operators, initializers')
t('t04_mat4_from_mat3', 'mat3 a = mat3(2.0); mat4 b = mat4(a); gl_FragColor = vec4(b[0].x/4.0, b[3].w, b[2].z/4.0, b[1].x);', (0.5, 1.0, 0.5, 0.0), note='mat4(mat3): upper-left copy, rest identity')
# mat2x3 m = columns (1,2,3),(4,5,6)
m = [(1, 2, 3), (4, 5, 6)]
r = tuple(sum(m[j][i] * (1.0, 2.0)[j] for j in range(2)) for i in range(3))
t('t05_nonsquare_mat_vec', 'mat2x3 m = mat2x3(1.0,2.0,3.0, 4.0,5.0,6.0); vec3 r = m * vec2(1.0,2.0); gl_FragColor = vec4(r/16.0, 1.0);', tuple(x / 16 for x in r) + (1.0,), note='mat2x3 (2 columns, 3 rows) * vec2 -> vec3 = (9,12,15)')
v = (1.0, 0.0, 2.0)
r2 = tuple(sum(v[i] * m[j][i] for i in range(3)) for j in range(2))
t('t06_vec_nonsquare_mat', 'mat2x3 m = mat2x3(1.0,2.0,3.0, 4.0,5.0,6.0); vec2 r = vec3(1.0,0.0,2.0) * m; gl_FragColor = vec4(r/16.0, 0.0, 1.0);', (r2[0] / 16, r2[1] / 16, 0.0, 1.0), note='vec3 * mat2x3 -> vec2 = (7,16)')
t('t07_transpose', 'mat2 a = mat2(1.0,2.0,3.0,4.0); mat2 t = transpose(a); gl_FragColor = vec4(t[0], t[1]) / 4.0;', (1 / 4, 3 / 4, 2 / 4, 4 / 4), note='transpose: columns (1,3),(2,4)')
c, rr = (1.0, 2.0, 3.0), (0.5, 0.25)
op = [tuple(ci * rj for ci in c) for rj in rr]   # outerProduct(vec3 c, vec2 r): mat2x3, column j = c * r[j]
t('t08_outerProduct', 'mat2x3 m = outerProduct(vec3(1.0,2.0,3.0), vec2(0.5,0.25)); gl_FragColor = vec4(m[0].y, m[1].z, m[0].z/2.0, m[1].x*4.0);', (op[0][1], op[1][2], op[0][2] / 2, op[1][0] * 4), note='outerProduct(c, r): column j = c * r[j]')
t('t09_nonsquare_scalar_ctor', 'mat3x2 m = mat3x2(0.5); gl_FragColor = vec4(m[0].x, m[1].y, m[2].x, m[2].y);', (0.5, 0.5, 0.0, 0.0), note='scalar constructor fills the diagonal of a non-square matrix')
t('t10_invariant_builtin', 'gl_FragColor = vec4(0.2,0.4,0.6,0.8);', (0.2, 0.4, 0.6, 0.8), pre='invariant gl_FragColor;\n', note='invariant on a built-in output (1.20)')
t('t11_const_array_global', 'gl_FragColor = vec4(tab[0],tab[1],tab[2],tab[3]);', (0.1, 0.2, 0.3, 0.4), pre='const float tab[4] = float[4](0.1,0.2,0.3,0.4);\n', note='const global array initializer')
t('t12_length_loop', 'float s = 0.0; for (int i = 0; i < w.length(); i++) s += w[i]; gl_FragColor = vec4(s, s/2.0, 0.0, 1.0);', (0.6, 0.3, 0.0, 1.0), unif={'w': [0.1, 0.2, 0.3]}, pre='uniform float w[3];\n', note='loop bound from .length()')
t('t13_ternary_mixed', 'float x = true ? 1 : 0.5; gl_FragColor = vec4(x*0.5, 0.0, 0.0, 1.0);', (0.5, 0.0, 0.0, 1.0), note='implicit conversion of the int operand of ?:')
t('t14_builtin_int_args', 'gl_FragColor = vec4(sin(0), cos(0), max(1, 0)*0.5, pow(2, 3)/8.0);', (0.0, 1.0, 0.5, 1.0), note='built-ins called with int arguments (implicit int->float)')
t('t15_matNxN_aliases', 'mat3x3 m = mat3x3(1.0); mat4x4 n = mat4x4(2.0); gl_FragColor = vec4(m[2].z, n[3].w/2.0, m[0].y, 1.0);', (1.0, 1.0, 0.0, 1.0), note='mat3x3/mat4x4 are aliases of mat3/mat4')
tab = [0.1, 0.2, 0.3, 0.4]
t('t16_array_dynamic_index', 'float a[4] = float[4](0.1,0.2,0.3,0.4); gl_FragColor = vec4(a[k], a[3-k], 0.0, 1.0);', (tab[2], tab[1], 0.0, 1.0), unif={'k': [2]}, pre='uniform int k;\n', note='dynamic index of a local array initialised by constructor (k=2)')
t('t21_mat_idx_ctor_mix', 'mat2 a = mat2(vec2(1.0,0.0), vec2(0.0,2.0)); vec2 r = a * vec2(0.5, 0.25); gl_FragColor = vec4(r, 0.0, 1.0);', (0.5, 0.5, 0.0, 1.0), note='mat2 from vec2 columns times vec2')
mc = [[1.0*(1+i+2*j)*0.1 for i in range(2)] for j in range(2)]
t('t17_matrixCompMult', 'mat2 a = mat2(1.0,2.0,3.0,4.0); mat2 b = mat2(0.5,0.25,0.125,0.0625); mat2 c = matrixCompMult(a, b); gl_FragColor = vec4(c[0], c[1]);', (0.5, 0.5, 0.375, 0.25), note='component-wise product: (0.5,0.5),(0.375,0.25)')
t('t18_uniform_matrix_nonsquare', 'vec3 r = m * vec2(1.0, 2.0); gl_FragColor = vec4(r, 1.0);', (0.1+2*0.4, 0.2+2*0.5, 0.3+2*0.6, 1.0), unif={'m': [0.1,0.2,0.3,0.4,0.5,0.6]}, pre='uniform mat2x3 m;\n', note='uniform mat2x3 (glUniformMatrix2x3fv, column-major 6 floats): m*(1,2) = col0 + 2*col1')
t('t19_ternary_select', 'float a = k > 1 ? 0.25 : 0.75; vec2 b = k > 1 ? vec2(0.5) : vec2(1.0); gl_FragColor = vec4(a, b, 1.0);', (0.25, 0.5, 0.5, 1.0), unif={'k': [2]}, pre='uniform int k;\n', note='?: with k=2 selects the first operand; vector operands')
t('t20_int_ctor_conv', 'ivec2 i = ivec2(3, 4); vec2 f = vec2(i) / 8.0; float s = float(i.x + i.y) / 14.0; gl_FragColor = vec4(f, s, 1.0);', (3/8, 4/8, 0.5, 1.0), note='integer vector converted by constructor')
os.makedirs('glsl120', exist_ok=True)
rows = ['#file\tuniforms\texpected_rgba\texpected_rgba8\ttolerance_8bit\tnote']
for name, src, unif, exp, note in T:
    open('glsl120/' + name + '.frag', 'w').write(src)
    us = ';'.join('%s=%s' % (k, ','.join(repr(x) for x in v)) for k, v in unif.items()) or '-'
    rows.append('\t'.join(('glsl120/' + name + '.frag', us, ','.join('%.6f' % x for x in exp), ','.join(str(int(math.floor(min(1.0, max(0.0, x)) * 255 + 0.5))) for x in exp), '1', note)))
open('glsl120/manifest.tsv', 'w').write('\n'.join(rows) + '\n')
# compile/link-only 1.20 snippets (need a vertex shader or a varying, so not part of the pixel set): expect OK on 1.20
CO = [('c01_centroid_varying.vert', '#version 120\ncentroid varying vec2 uv; void main(){ uv = gl_MultiTexCoord0.xy; gl_Position = ftransform(); }'),
      ('c02_centroid_varying.frag', '#version 120\ncentroid varying vec2 uv; void main(){ gl_FragColor = vec4(uv, 0.0, 1.0); }'),
      ('c03_invariant_varying.vert', '#version 120\nvarying vec4 c; invariant c; void main(){ c = gl_Color; gl_Position = ftransform(); }'),
      ('c04_pragma_invariant_all.vert', '#version 120\n#pragma STDGL invariant(all)\nvarying vec4 c; void main(){ c = gl_Color; gl_Position = ftransform(); }'),
      ('c05_clipvertex.vert', '#version 120\nvoid main(){ gl_ClipVertex = gl_ModelViewMatrix * gl_Vertex; gl_Position = ftransform(); }'),
      ('c06_pointcoord.frag', '#version 120\nvoid main(){ gl_FragColor = vec4(gl_PointCoord, 0.0, 1.0); }'),
      ('c07_pointsize.vert', '#version 120\nvoid main(){ gl_PointSize = 4.0; gl_Position = ftransform(); }'),
      ('c08_nonsquare_attribute.vert', '#version 120\nattribute mat2x3 m; void main(){ gl_Position = vec4(m * vec2(1.0), 1.0); }'),
      ('c09_array_varying_ctor.vert', '#version 120\nvarying float v[2]; void main(){ float t[2] = float[2](0.5, 0.25); v[0] = t[0]; v[1] = t[1]; gl_Position = ftransform(); }'),
      ('c10_invariant_gl_position.vert', '#version 120\ninvariant gl_Position; void main(){ gl_Position = ftransform(); }')]
os.makedirs('glsl120/compile_only', exist_ok=True)
co = ['#file\tstage\texpect_on_1.20\tnote']
for fn, s in CO:
    open('glsl120/compile_only/' + fn, 'w').write(s + '\n'); co.append('\t'.join(('glsl120/compile_only/' + fn, 'vertex' if fn.endswith('.vert') else 'fragment', 'OK', 'GLSL 1.20 feature, compile only (needs ftransform/varying/point sprite state)')))
open('glsl120/compile_only.tsv', 'w').write('\n'.join(co) + '\n')
print(len(T), 'feature shaders', len(add), 'v120 variants')
