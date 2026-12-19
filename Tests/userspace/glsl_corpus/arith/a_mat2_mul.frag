uniform mat2 m; uniform vec4 u;
void main(){ gl_FragColor = vec4(m*u.xy*0.5, 0.0, 1.0); }
