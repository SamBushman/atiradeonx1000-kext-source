#version 120
uniform vec4 c; uniform vec4 r;
void main(){ mat3 o = outerProduct(c.xyz, r.xyz); gl_FragColor = vec4(o[1][2], o[2][0], o[0][1], 1.0); }
