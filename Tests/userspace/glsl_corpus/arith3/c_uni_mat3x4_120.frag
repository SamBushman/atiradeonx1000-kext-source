#version 120
uniform mat3x4 m; uniform vec4 u;
void main(){ gl_FragColor = m*u.xyz; }
