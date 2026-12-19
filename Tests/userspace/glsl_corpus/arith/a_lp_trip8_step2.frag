uniform vec4 u; uniform vec4 w;
void main(){ float s = 0.0; for (int i = 0; i < 16; i += 2) s += u.y*float(i+1); gl_FragColor = vec4(s*0.125, 0.0, 0.0, 1.0); }
