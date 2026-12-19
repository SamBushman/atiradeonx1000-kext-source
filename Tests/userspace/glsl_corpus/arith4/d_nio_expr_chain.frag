uniform vec4 u; float h(float x) { return x * 0.5; } float g(float x) { return h(x) + h(x + 0.5); } float f(float x) { return g(h(x)); }
void main(){ gl_FragColor = vec4(f(u.x), g(u.x), h(u.x), 1.0); }
