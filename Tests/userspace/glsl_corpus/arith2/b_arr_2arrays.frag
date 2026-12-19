uniform vec4 u; uniform vec4 w;
void main(){ float a[4]; float b[4]; for (int i = 0; i < 4; i++) { a[i] = u.x*float(i+1); b[3-i] = a[i]; } gl_FragColor = vec4(b[0], b[1], b[2], b[3]); }
