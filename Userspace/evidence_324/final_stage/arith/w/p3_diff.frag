uniform vec4 u;
void main(){ gl_FragColor=vec4(pow(u.z,0.5)-sqrt(u.z)+0.5,0.0,0.0,1.0);}
