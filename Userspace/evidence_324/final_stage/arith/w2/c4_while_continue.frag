uniform vec4 u;
void main(){ float s=0.0; int i=0; while(i<10){ i++; if (i>5) continue; s+=u.x; } gl_FragColor=vec4(s,0.0,0.0,1.0);}
