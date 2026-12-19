uniform float ua[8];
void main(){ float s = 0.0; for (int i = 0; i < 8; i++) s += ua[i]; gl_FragColor = vec4(s*2.0, ua[7]*5.0, ua[0]*10.0, 1.0); }
