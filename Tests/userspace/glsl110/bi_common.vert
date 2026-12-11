uniform float x, y, z; uniform vec4 v, w;
void main() {
  float a = abs(x) + sign(x) + floor(x) + ceil(x) + fract(x) + mod(x, y) + min(x, y) + max(x, y) + clamp(x, y, z) + mix(x, y, z) + step(x, y) + smoothstep(x, y, z);
  vec4 b = abs(v) + sign(v) + floor(v) + ceil(v) + fract(v) + mod(v, w) + mod(v, x) + min(v, w) + min(v, x) + max(v, w) + max(v, x) + clamp(v, w, w) + clamp(v, x, y) + mix(v, w, v) + mix(v, w, x) + step(v, w) + step(x, v) + smoothstep(v, w, v) + smoothstep(x, y, v);
  gl_Position = b + vec4(a);
}
