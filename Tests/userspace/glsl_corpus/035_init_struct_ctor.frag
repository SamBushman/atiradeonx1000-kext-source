struct S{ float a; vec2 b; }; void main(){ S s = S(1.0, vec2(2.0)); gl_FragColor=vec4(s.a,s.b,0.0); }
