struct S { float a; vec3 b; }; uniform S s[2];
void main(){ gl_FragColor = vec4(s[1].a, s[1].b.y, s[0].b.z, s[0].a + s[1].b.x); }
