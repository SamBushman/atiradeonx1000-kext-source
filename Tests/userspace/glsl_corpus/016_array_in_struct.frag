struct S{ float a[2]; vec2 b; }; void main(){ S s; s.a[1]=1.0; gl_FragColor=vec4(s.a[1]); }
