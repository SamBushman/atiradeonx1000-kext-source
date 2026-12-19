#version 120
uniform mat2x3 m;
void main(){ vec3 r = m * vec2(1.0, 2.0); gl_FragColor = vec4(r, 1.0); }
