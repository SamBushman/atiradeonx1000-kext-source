#version 120
uniform mat2x3 m;
void main(){ mat3x2 t = transpose(m); vec2 s = vec2(0.0); for (int i = 0; i < 3; i++) s += t[i]; gl_FragColor = vec4(s, 0.0, 1.0); }
