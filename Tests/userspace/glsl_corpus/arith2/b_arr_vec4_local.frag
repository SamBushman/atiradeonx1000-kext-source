uniform vec4 u; uniform vec4 w;
void main(){ vec4 a[3]; for (int i = 0; i < 3; i++) a[i] = u*float(i+1); vec4 s = vec4(0.0); for (int i = 0; i < 3; i++) s += a[i]; gl_FragColor = s*0.25; }
