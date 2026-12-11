uniform float u; uniform ivec2 iv;
void main() {
  vec4 a = vec4(1.0); vec4 b = vec4(vec2(1.0), 2.0, 3.0); vec4 c = vec4(vec3(1.0), 2.0); vec4 d = vec4(iv, true, 1.5);
  ivec3 e = ivec3(a); bvec2 f = bvec2(0.0, 1.0); float g = float(true) + float(3) + float(f.x);
  int h = int(2.7) + int(true); bool i = bool(0) || bool(2.0) || bool(a.x);
  mat2 m = mat2(a); vec3 s = vec3(m[0], m[1].x);
  gl_Position = d + b + c + vec4(e, g) + vec4(float(h), float(i), s.xy) + vec4(s, u);
}
