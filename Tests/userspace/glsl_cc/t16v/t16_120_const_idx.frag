#version 120
void main(){ float a[4] = float[4](0.1,0.2,0.3,0.4); gl_FragColor = vec4(a[2], a[1], 0.0, 1.0); }
