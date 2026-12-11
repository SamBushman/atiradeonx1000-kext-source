uniform float u; uniform bool b1, b2;
void main() {
  float r = 0.0;
  if (b1) { if (b2) r = 1.0; else r = 2.0; } else if (u > 1.0) { r = 3.0; } else { if (u < 0.0) r = 4.0; }
  r = b1 ? (b2 ? 1.0 : 2.0) : (u > 0.5 ? 3.0 : 4.0);
  gl_Position = vec4(r);
}
