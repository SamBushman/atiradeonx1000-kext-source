struct S{ float a; }; const S s = S(2.0); void main(){ gl_FragColor=vec4(s.a); }
