uniform vec4 u; uniform vec4 w;
void main(){ gl_FragColor = vec4(exp2(u.x)*500.0, exp2(u.y)*0.5, exp2(u.z)*0.5, exp2(u.w)); }
