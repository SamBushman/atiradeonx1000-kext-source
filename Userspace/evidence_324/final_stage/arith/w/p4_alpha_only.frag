uniform vec4 u;
void main(){ gl_FragColor=vec4(0.0,0.0,0.0,pow(u.z,0.5)-sqrt(u.z)+0.5);}
