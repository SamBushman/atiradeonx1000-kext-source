uniform float fa[5]; uniform vec3 va[3]; attribute vec4 pos;
varying vec2 vv[2];
void main() {
  float s = 0.0; for (int i = 0; i < 5; i++) s += fa[i]; vec3 t = va[0] + va[1] + va[2];
  float loc[4]; loc[0] = 1.0; loc[3] = loc[0] + s; vv[0] = t.xy; vv[1] = vec2(loc[3]);
  gl_Position = pos + vec4(t, s);
}
