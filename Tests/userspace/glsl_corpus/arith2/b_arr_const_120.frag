#version 120

void main(){ const float c[4] = float[4](0.1, 0.2, 0.3, 0.4); float s = 0.0; for (int i = 0; i < 4; i++) s += c[i]*float(i); gl_FragColor = vec4(s*0.5, c[3], c[0]*2.0, 1.0); }
