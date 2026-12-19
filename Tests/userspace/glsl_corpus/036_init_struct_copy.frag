struct S{ float a; }; void main(){ S s = S(1.0); S t = s; gl_FragColor=vec4(t.a); }
