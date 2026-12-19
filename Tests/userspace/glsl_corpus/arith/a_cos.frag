uniform vec4 u; uniform vec4 w;
void main(){ gl_FragColor = vec4(cos(u.x)*0.5+0.5, cos(u.y)*0.5+0.5, cos(u.z)*0.5+0.5, 1.0); }
