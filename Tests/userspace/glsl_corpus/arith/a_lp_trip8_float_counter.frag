uniform vec4 u; uniform vec4 w;
void main(){ float s = 0.0; for (float f = 0.0; f < 8.0; f += 1.0) s += u.y*(f+1.0); gl_FragColor = vec4(s*0.25, 0.0, 0.0, 1.0); }
