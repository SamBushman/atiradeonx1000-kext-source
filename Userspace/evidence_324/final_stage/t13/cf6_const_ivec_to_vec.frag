#version 120
const ivec2 iv=ivec2(1,2); const vec2 fv=iv;
void main(){ gl_FragColor=vec4(fv*0.25,0.0,1.0);}
