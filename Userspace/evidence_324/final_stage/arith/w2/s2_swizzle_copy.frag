uniform vec4 u;
void main(){ vec4 a=u; vec4 b=vec4(a.y,a.z,a.w,a.x); gl_FragColor=b*0.25;}
