uniform vec4 u;
void main(){ vec4 a=u; a=vec4(a.y,a.x,a.w,a.z); gl_FragColor=a*0.25;}
