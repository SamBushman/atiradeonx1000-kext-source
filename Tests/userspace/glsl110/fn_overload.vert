float f(float x) { return x * 2.0; } vec2 f(vec2 x) { return x * 3.0; } vec3 f(vec3 x) { return x; } int f(int x) { return x + 1; }
float g(float a, float b); float g(float a, float b) { return a - b; }
void main() { gl_Position = vec4(f(1.0), f(vec2(1.0)), f(vec3(2.0)).x, float(f(2)) + g(1.0, 2.0)); }
