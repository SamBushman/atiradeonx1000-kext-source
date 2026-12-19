uniform vec4 u; uniform vec4 w;
void main(){ float r; if (u.x > w.x) { r = 0.9; } else { if (u.y > w.y) r = 0.6; else r = 0.3; } float g = (u.z < 1.0) ? 0.2 : 0.8; gl_FragColor = vec4(r, g, w.x > u.x ? 1.0 : 0.0, 1.0); }
