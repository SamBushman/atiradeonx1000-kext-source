uniform vec4 u; uniform vec4 w;
void main(){ float s = 0.0; for (int i = 0; i < 3; i++) { float t = 0.0; for (int j = 0; j < 8; j++) { t += u.y; if (t >= w.x) break; } s += t; } gl_FragColor = vec4(s, 0.0, 0.0, 1.0); }
