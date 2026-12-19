#version 120
void main(){ mat3 a = mat3(2.0); mat4 b = mat4(a); gl_FragColor = vec4(b[0].x/4.0, b[3].w, b[2].z/4.0, b[1].x); }
