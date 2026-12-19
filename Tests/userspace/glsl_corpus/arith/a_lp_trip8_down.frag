uniform vec4 u; uniform vec4 w;
void main(){ float s = 0.0; for (int i = 8; i > 0; i--) s += u.y*float(i); gl_FragColor = vec4(s*0.25, 0.0, 0.0, 1.0); }
