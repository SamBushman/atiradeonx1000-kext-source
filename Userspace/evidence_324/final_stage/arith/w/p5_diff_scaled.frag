uniform vec4 u;
void main(){ float d=pow(u.z,0.5)-sqrt(u.z); gl_FragColor=vec4(d+0.5,abs(d)*100.0,0.0,1.0);}
