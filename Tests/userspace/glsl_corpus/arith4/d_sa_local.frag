struct S { float a; vec3 b; }; uniform vec4 u;
void main(){ S l[2]; l[0].a = u.x; l[1].a = u.y; l[0].b = vec3(u.z); l[1].b = vec3(u.w, 0.0, 0.5); gl_FragColor = vec4(l[0].a + l[1].a, l[0].b.x, l[1].b.x, l[1].b.z); }
