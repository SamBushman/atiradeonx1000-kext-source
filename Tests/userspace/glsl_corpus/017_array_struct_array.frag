struct S{ float a; }; void main(){ S s[2]; s[1].a=3.0; gl_FragColor=vec4(s[1].a); }
