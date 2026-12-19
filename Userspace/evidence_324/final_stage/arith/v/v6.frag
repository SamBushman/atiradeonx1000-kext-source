uniform vec4 u;
void main(){ float s=0.0; for (int i=0;i<4;i++) s+=u.y; gl_FragColor = vec4(s*0.1, 0.0, 0.0, 1.0); }
