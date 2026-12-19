#version 120
void main(){ float x = true ? 1 : 0.5; gl_FragColor = vec4(x*0.5, 0.0, 0.0, 1.0); }
