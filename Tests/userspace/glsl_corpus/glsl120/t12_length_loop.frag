#version 120
uniform float w[3];
void main(){ float s = 0.0; for (int i = 0; i < w.length(); i++) s += w[i]; gl_FragColor = vec4(s, s/2.0, 0.0, 1.0); }
