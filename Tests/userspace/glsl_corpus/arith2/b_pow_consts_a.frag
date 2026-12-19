uniform vec4 u; uniform vec4 w;
void main(){ gl_FragColor = vec4(pow(u.x, 1.0), pow(u.y, 2.0), pow(u.x, 3.0), pow(u.y, 0.25)); }
