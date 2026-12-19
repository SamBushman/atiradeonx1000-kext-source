#version 120
const vec3 v=vec3(1,0.5,0); const mat2 m=mat2(1,0,0,1);
void main(){ gl_FragColor=vec4(v*m[0][0],1.0);}
