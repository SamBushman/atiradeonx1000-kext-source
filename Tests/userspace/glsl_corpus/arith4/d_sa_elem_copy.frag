struct S { float a; vec3 b; }; uniform S s[2];
void main(){ S t = s[1]; gl_FragColor = vec4(t.a, t.b); }
