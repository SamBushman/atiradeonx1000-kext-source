uniform vec4 u; uniform vec4 w;
void main(){ float x = u.x; float p = ((((w.x*x + w.y)*x + w.z)*x + w.w)*x + u.y)*x + u.z; gl_FragColor = vec4(p*0.1, 0.0, 0.0, 1.0); }
