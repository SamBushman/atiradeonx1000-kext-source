uniform vec4 u;
void main() {
  vec4 v = u; v.xy = u.zw; v.zw = v.xy; v.x += 1.0; v.wzyx = u.xyzw; v.rgba = v.abgr; v.stpq = u;
  vec2 w; w.x = 1.0; w.y = v.z; ivec3 i = ivec3(v.xyz); bvec2 b = bvec2(i.xy); i.yx = ivec2(1, 2);
  gl_Position = vec4(w, float(i.x), float(b.y)) + v.zzzz + v.xxyy;
}
