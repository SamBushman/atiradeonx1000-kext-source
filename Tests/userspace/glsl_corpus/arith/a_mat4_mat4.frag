uniform mat4 m; uniform mat4 n; uniform vec4 u;
void main(){ mat4 p = m*n; vec4 v = p*u; gl_FragColor = v*0.4; }
