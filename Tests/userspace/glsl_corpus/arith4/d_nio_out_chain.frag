void f(out float a, out vec2 b) { a = 0.25; b = vec2(0.5, 0.75); } void g(inout vec4 c) { f(c.x, c.yz); }
void main(){ vec4 c = vec4(0.1, 0.2, 0.3, 0.4); g(c); gl_FragColor = c; }
