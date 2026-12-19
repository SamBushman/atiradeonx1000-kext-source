uniform vec4 u; float f(float x) { if (x > 0.5) { if (x > 0.75) return 1.0; return 0.75; } return 0.25; }
void main(){ gl_FragColor = vec4(f(u.x), f(0.9), f(0.1), 1.0); }
