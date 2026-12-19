uniform vec4 u; uniform vec4 w;
void main(){ gl_FragColor = vec4(log2(u.x)*0.05+0.5, log2(u.y)*0.05+0.5, log2(u.z)*0.05+0.5, log2(u.w)*0.05+0.5); }
