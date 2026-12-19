#version 120
uniform mat3x2 m; uniform vec4 u;
void main(){ vec2 v = m*u.xyz; gl_FragColor = vec4(v, 0.0, 1.0); }
