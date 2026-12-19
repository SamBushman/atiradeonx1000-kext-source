#version 120
void main(){ int i = 2; float f = 0.25; float g = i * f; float h = 3; gl_FragColor = vec4(g, h/6.0, 0.0, 1.0); }
