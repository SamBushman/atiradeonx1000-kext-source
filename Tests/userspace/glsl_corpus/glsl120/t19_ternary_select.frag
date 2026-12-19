#version 120
uniform int k;
void main(){ float a = k > 1 ? 0.25 : 0.75; vec2 b = k > 1 ? vec2(0.5) : vec2(1.0); gl_FragColor = vec4(a, b, 1.0); }
