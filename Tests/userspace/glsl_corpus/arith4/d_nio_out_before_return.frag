uniform vec4 u; float f(float x, out float y) { y = x * 2.0; if (x > 0.5) return 1.0; y = 0.0; return 0.25; }
void main(){ float y; float r = f(u.x, y); gl_FragColor = vec4(r, y * 0.5, 0.0, 1.0); }
