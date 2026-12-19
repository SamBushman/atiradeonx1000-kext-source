uniform vec4 u;
void main(){ float s=0.0; int i=0; while(i<8){ s+=u.y; i++; } gl_FragColor = vec4(s*0.1, 0.0, 0.0, 1.0); }
