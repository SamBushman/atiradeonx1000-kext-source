uniform mat3 m; uniform mat3 n; uniform vec4 u;
void main(){ vec3 v = m*(n*u.xyz); gl_FragColor = vec4(v, 1.0); }
