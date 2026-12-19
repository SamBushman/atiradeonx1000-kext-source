uniform vec4 u; uniform vec4 w;
void main(){ gl_FragColor = vec4(abs(u.x), abs(u.z)*0.25, sign(u.x)*-0.5+0.5, sign(u.w)+0.5); }
