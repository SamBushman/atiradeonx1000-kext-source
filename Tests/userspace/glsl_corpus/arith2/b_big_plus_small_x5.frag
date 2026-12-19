uniform vec4 u; uniform vec4 w;
void main(){ float big = w.x; float r = ((big + u.x) - big)*2.0; gl_FragColor = vec4(r, 0.0, 0.0, 1.0); }
