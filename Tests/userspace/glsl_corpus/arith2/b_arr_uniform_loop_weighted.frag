uniform float ua[4]; uniform vec4 u;
void main(){ float s = 0.0; for (int i = 0; i < 4; i++) s += ua[i]*float(i+1)*u.x; gl_FragColor = vec4(s*0.5, 0.0, 0.0, 1.0); }
