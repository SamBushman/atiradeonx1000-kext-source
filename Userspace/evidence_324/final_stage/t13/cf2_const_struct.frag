#version 120
struct S{float a; vec2 b;};
const S s=S(0.5,vec2(0.25,0.75));
void main(){ gl_FragColor=vec4(s.a,s.b,1.0);}
