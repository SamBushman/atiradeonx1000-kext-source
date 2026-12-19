uniform vec4 u; uniform vec4 w;
void main(){ float s = 0.0; for (int i = 0; i < 8; i++) { if (float(i) >= u.x) break; s += u.y; } gl_FragColor = vec4(s, 0.0, 0.0, 1.0); }
