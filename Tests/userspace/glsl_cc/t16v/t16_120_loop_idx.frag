#version 120
void main(){ float a[4] = float[4](0.1,0.2,0.3,0.4); float s = 0.0; for (int i = 0; i < 4; i++) s += a[i]; gl_FragColor = vec4(s*0.5, 0.0, 0.0, 1.0); }
