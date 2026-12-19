uniform vec4 u; uniform vec4 w;
void main(){ gl_FragColor = vec4(1.0/u.x, u.x/u.y, u.z/u.w, 1.0/(u.y*u.y)*5.0); }
