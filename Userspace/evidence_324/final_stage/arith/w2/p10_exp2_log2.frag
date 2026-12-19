uniform vec4 u;
void main(){ gl_FragColor=vec4(exp2(0.5*log2(u.z))*0.25,0.0,0.0,1.0);}
