uniform vec4 u; void maybe(float v) { if (v > 0.5) discard; }
void main(){ maybe(u.x); gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0); }
