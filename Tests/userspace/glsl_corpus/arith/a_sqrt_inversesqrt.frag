uniform vec4 u; uniform vec4 w;
void main(){ gl_FragColor = vec4(sqrt(w.x), sqrt(u.z)*0.5, inversesqrt(u.w)*0.5, 1.0/sqrt(u.x)*0.25); }
