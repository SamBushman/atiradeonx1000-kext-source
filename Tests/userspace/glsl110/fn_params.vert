void sw(inout float a, inout float b) { float t = a; a = b; b = t; }
void split(in vec4 v, out vec2 a, out vec2 b) { a = v.xy; b = v.zw; }
float cs(const in float x) { return x; }
void noop() { }
void main() { float a = 1.0, b = 2.0; sw(a, b); vec2 p, q; split(vec4(a, b, 3.0, 4.0), p, q); noop(); gl_Position = vec4(p + q, cs(a), b); }
