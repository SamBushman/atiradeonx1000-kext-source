#version 120
uniform mat3 m; uniform vec4 u;
void main(){ vec3 v = transpose(m)*u.xyz; gl_FragColor = vec4(v, 1.0); }
