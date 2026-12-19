uniform vec4 u; uniform vec4 w;
void main(){ float a[4]; for (int i = 0; i < 4; i++) a[i] = u.x*float(i+1); float s = 0.0; for (int i = 0; i < 8; i++) s += a[i/2]; gl_FragColor = vec4(s*0.25, 0.0, 0.0, 1.0); }
