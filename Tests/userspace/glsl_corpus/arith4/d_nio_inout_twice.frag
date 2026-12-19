void scale(inout float x, float k) { x *= k; } void twice(inout float x) { scale(x, 2.0); scale(x, 3.0); }
void main(){ float x = 0.1; twice(x); gl_FragColor = vec4(x, 0.0, 0.0, 1.0); }
