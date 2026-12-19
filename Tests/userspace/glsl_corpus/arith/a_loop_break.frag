uniform vec4 u; uniform vec4 w;
void main(){ float s = 0.0; for (int i = 0; i < 16; i++) { s += u.x; if (s > w.x) break; } gl_FragColor = vec4(s, 0.0, 0.0, 1.0); }
