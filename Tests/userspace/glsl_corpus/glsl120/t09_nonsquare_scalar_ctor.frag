#version 120
void main(){ mat3x2 m = mat3x2(0.5); gl_FragColor = vec4(m[0].x, m[1].y, m[2].x, m[2].y); }
