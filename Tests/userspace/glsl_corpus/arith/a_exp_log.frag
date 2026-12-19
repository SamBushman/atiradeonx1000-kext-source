uniform vec4 u; uniform vec4 w;
void main(){ gl_FragColor = vec4(exp(-u.x), exp2(-w.x), log(u.z)*0.5, log2(u.w)*0.5); }
