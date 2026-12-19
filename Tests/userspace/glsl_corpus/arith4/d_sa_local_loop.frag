struct S { float a; vec2 b; }; uniform vec4 u;
void main(){ S l[3]; for (int i = 0; i < 3; i++) { l[i].a = float(i) * u.x; l[i].b = vec2(u.y, float(i)); } float t = 0.0; for (int i = 0; i < 3; i++) t += l[i].a + l[i].b.y; gl_FragColor = vec4(t * 0.25, l[2].b.x, l[1].a, 1.0); }
