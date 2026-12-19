uniform vec4 u; uniform vec4 w;
void main(){ float s = 0.0; for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) s += u.x*float(i*j); gl_FragColor = vec4(s, 0.0, 0.0, 1.0); }
