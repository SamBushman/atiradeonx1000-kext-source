#version 120
uniform float a[4]; uniform int k;
void main(){ gl_FragColor = vec4(a[k], a[3-k], 0.0, 1.0); }
