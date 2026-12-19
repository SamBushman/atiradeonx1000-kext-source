uniform vec4 u; uniform vec4 w;
void main(){ gl_FragColor = vec4(pow(u.x, 2.0), pow(w.x, w.y), pow(w.z, 3.0), pow(2.0, -u.y)); }
