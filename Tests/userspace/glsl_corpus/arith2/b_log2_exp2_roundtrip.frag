uniform vec4 u; uniform vec4 w;
void main(){ gl_FragColor = vec4(exp2(log2(u.x))*10.0, exp2(log2(u.y)), exp2(log2(u.z))*0.3, exp2(log2(u.w))*0.01); }
