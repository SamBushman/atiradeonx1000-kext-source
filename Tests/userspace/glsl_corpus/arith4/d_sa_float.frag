struct S { float a; }; uniform S s[3];
void main(){ gl_FragColor = vec4(s[0].a, s[1].a, s[2].a, 1.0); }
