#version 120
uniform mat2x3 m; uniform vec4 u;
void main(){ vec3 v = m*u.xy; gl_FragColor = vec4(v, 1.0); }
