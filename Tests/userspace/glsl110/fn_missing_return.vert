float f(float x) { if (x > 0.0) return 1.0; }
void f2(float x) { return x; }
float f3() { return; }
void main() { gl_Position = vec4(f(1.0)); }
