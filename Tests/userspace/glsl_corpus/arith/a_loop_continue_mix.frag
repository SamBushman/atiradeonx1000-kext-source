uniform vec4 u; uniform vec4 w;
void main(){ float s = 0.0; for (int i = 0; i < 10; i++) { if (mod(float(i), 2.0) < 0.5) continue; s += u.x; } gl_FragColor = vec4(s, 0.0, 0.0, 1.0); }
