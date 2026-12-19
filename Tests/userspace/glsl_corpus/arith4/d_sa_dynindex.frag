struct S { float a; }; uniform S s[3]; uniform int k;
void main(){ gl_FragColor = vec4(s[k].a, 0.0, 0.0, 1.0); }
