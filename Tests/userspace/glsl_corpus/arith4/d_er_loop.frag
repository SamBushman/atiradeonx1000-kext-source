uniform vec4 u; float find(float k) { for (int i = 0; i < 4; i++) { if (float(i) >= k) return float(i) * 0.25; } return 1.0; }
void main(){ gl_FragColor = vec4(find(u.x), find(9.0), find(0.0), 1.0); }
