uniform vec4 u; float scan(float k) { for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) if (float(i * 3 + j) * 0.125 > k) return float(i) * 0.5 + float(j) * 0.125; return 9.0; }
void main(){ gl_FragColor = vec4(scan(u.x), scan(2.0) * 0.1, 0.0, 1.0); }
