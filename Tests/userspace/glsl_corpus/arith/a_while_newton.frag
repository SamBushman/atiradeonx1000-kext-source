uniform vec4 u; uniform vec4 w;
void main(){ float x = 1.0; for (int i = 0; i < 6; i++) x = 0.5*(x + u.x/x); gl_FragColor = vec4(x*0.5, 0.0, 0.0, 1.0); }
