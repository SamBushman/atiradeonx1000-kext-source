const float PI = 3.14159; const vec3 AXIS = vec3(0.0, 1.0, 0.0); const int N = 4; const bool T = true; const float E = PI * 2.0 + float(N);
void f(const in float a) { a = 1.0; } void g(const out float b) { }
void main() { PI = 3.0; float t = E; gl_Position = vec4(AXIS * t, float(T)); }
