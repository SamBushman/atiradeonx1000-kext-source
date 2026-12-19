uniform vec4 u; uniform vec4 w;
void main(){ int n = 0; for (int i = 0; i < 8; i++) n += i; gl_FragColor = vec4(float(n)*0.01, 0.0, 0.0, 1.0); }
