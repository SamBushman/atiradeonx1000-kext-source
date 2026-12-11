uniform mat2 m2; uniform mat3 m3; uniform mat4 m4; uniform vec2 v2; uniform vec3 v3; uniform vec4 v4; uniform float f;
void main() {
  mat2 a = m2 * m2 + m2 - m2; mat3 b = m3 * f + (m3 / f); mat4 c = -m4 * m4;
  vec2 x = m2 * v2 + v2 * m2; vec3 y = m3 * v3 + v3 * m3; vec4 z = m4 * v4 + v4 * m4;
  a += m2; b -= m3; c *= m4; a *= f; b /= f;
  mat2 d = mat2(1.0); mat3 e = mat3(v3, v3, v3); mat4 g = mat4(m2, m2); mat3 h = mat3(m4);
  gl_Position = vec4(x, y.xy) + z + c[1] + vec4(a[0][1] + b[2][0] + d[1].x + e[0].z + g[3][3] + h[1][1]);
}
