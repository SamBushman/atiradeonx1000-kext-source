#version 120
void main(){ mat3 a = mat3(1.0); mat4 b = mat4(a); gl_FragColor=b[0]; }
