uniform vec4 u; uniform vec4 w;
void main(){ gl_FragColor = vec4(exp(u.x)*0.5, log(u.y), log(u.z)*0.5, exp(u.w)); }
