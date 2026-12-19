uniform vec4 u; uniform vec4 w;
void main(){ gl_FragColor = vec4(sin(u.x)*sin(u.x)+cos(u.x)*cos(u.x), sin(u.y+u.z)-(sin(u.y)*cos(u.z)+cos(u.y)*sin(u.z))+0.5, exp(log(u.w))*2.0, pow(u.z, 0.5)-sqrt(u.z)+0.5); }
