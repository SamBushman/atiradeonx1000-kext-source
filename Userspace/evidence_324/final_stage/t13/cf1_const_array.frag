#version 120
const float a[3]=float[3](1.0,2.0,3.0);
void main(){ gl_FragColor=vec4(a[0]*0.1,a[1]*0.1,a[2]*0.1,1.0);}
