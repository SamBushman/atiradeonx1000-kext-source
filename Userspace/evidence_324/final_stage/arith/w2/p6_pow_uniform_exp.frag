uniform vec4 u;
void main(){ gl_FragColor=vec4(pow(u.z,u.w)*0.25,0.0,0.0,1.0);}
