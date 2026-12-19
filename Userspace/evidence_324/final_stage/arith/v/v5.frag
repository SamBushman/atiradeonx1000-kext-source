uniform vec4 u;
void main(){ int j=3; float s=float(j+1)*u.y; gl_FragColor = vec4(s*0.1, 0.0, 0.0, 1.0); }
