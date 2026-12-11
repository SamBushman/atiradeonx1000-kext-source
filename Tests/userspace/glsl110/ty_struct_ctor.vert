struct S { float a; vec3 b; };
struct T { S s; int n; bool f; };
void main() { T t = T(S(1.0, vec3(2.0)), 3, true); S s = S(4.0, vec3(5.0, 6.0, 7.0)); gl_Position = vec4(t.s.a + s.b.y, float(t.n), float(t.f), s.a); }
