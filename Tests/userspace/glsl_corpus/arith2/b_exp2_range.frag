uniform vec4 u; uniform vec4 w;
void main(){ gl_FragColor = vec4(exp2(u.x), exp2(u.y), exp2(u.z)*0.25, exp2(u.w)*0.1); }
