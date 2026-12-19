uniform vec4 u;
void main(){ vec4 a=u; a=vec4(a.y,a.z,a.w,a.x); gl_FragColor=a*0.25;}
