struct A{ float x; }; struct B{ A a; float y; }; void main(){ B b = B(A(1.0), 2.0); gl_FragColor=vec4(b.a.x+b.y); }
