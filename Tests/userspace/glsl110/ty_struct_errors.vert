struct A { float x; A y; }; struct B { float x; float x; }; struct { float z; } anon; struct C { const float k; attribute float q; uniform float w; };
struct D { sampler2D s; }; struct E { float f[]; }; struct F { float a; } ff = F(1.0, 2.0);
void main() { gl_Position = vec4(1.0); }
