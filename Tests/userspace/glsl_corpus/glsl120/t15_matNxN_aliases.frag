#version 120
void main(){ mat3x3 m = mat3x3(1.0); mat4x4 n = mat4x4(2.0); gl_FragColor = vec4(m[2].z, n[3].w/2.0, m[0].y, 1.0); }
