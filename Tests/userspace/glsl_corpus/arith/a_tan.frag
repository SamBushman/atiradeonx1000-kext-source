uniform vec4 u; uniform vec4 w;
void main(){ gl_FragColor = vec4(tan(u.x)*0.5, tan(u.y)*0.25, tan(w.x)*0.5, 1.0); }
