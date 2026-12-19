uniform vec4 u;
void main(){ vec4 a=u; a=a.yzwx; gl_FragColor=a*0.25;}
