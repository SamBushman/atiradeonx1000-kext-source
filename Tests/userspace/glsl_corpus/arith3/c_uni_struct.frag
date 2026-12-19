struct S { float a; vec3 b; }; uniform S s;
void main(){ gl_FragColor = vec4(s.a, s.b.x, s.b.y, s.b.z*0.5); }
