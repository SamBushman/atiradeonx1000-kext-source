uniform vec4 u; uniform vec4 w;
void main(){ gl_FragColor = vec4((u.y-u.x)*100000.0, 0.0, 0.0, 1.0); }
