uniform vec4 u; uniform vec4 w;
void main(){ gl_FragColor = vec4(sin(u.x)*0.5+0.5, sin(u.y)*0.5+0.5, cos(u.z)*0.5+0.5, 1.0); }
