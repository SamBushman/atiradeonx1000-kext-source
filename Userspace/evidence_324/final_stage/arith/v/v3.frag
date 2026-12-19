uniform vec4 u;
void main(){ float s=0.0; for (float f=1.0; f<=8.0; f+=1.0) s+=u.y*f; gl_FragColor = vec4(s*0.1, 0.0, 0.0, 1.0); }
