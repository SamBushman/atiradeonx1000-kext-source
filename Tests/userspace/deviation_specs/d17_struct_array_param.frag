struct S { float a; }; uniform S s[3]; float pick(S x[3], int i) { return x[i].a; }
void main(){ gl_FragColor = vec4(pick(s, 0), pick(s, 1), pick(s, 2), 1.0); }
