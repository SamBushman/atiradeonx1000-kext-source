uniform mat4 m; uniform vec4 u;
void main(){ vec4 v = m*u; gl_FragColor = v*0.5; }
