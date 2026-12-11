attribute vec4 a0,a1,a2,a3,a4,a5,a6,a7,a8,a9,a10,a11,a12,a13,a14,a15,a16; attribute mat4 am; attribute mat3 am3; attribute float af; attribute vec2 av; attribute int ai; attribute bool ab;
void main() { gl_Position = a0+a1+a2+a3+a4+a5+a6+a7+a8+a9+a10+a11+a12+a13+a14+a15+a16+am[0]+vec4(am3[0],af)+vec4(av,0.0,0.0); }
