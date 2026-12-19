#version 120
uniform vec4 u;
void main(){ float a[3] = float[3](0.1, 0.2, 0.3); float s = 0.0; for (int i = 0; i < 3; i++) s += a[i]*u.x; gl_FragColor = vec4(s, a[1], 0.0, 1.0); }
