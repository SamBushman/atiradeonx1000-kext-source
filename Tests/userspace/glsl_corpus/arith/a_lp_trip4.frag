uniform vec4 u; uniform vec4 w;
void main(){ float s = 0.0; for (int i = 0; i < 4; i++) s += u.y*float(i+1); gl_FragColor = vec4(s*0.5, 0.0, 0.0, 1.0); }
