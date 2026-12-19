struct S { float a; float w; }; uniform S s[3];
void main(){ float t = 0.0; for (int i = 0; i < 3; i++) t += s[i].a * s[i].w; gl_FragColor = vec4(t, 0.0, 0.0, 1.0); }
