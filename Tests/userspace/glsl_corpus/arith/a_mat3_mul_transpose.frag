uniform mat3 m; uniform vec4 u;
void main(){ vec3 v = m*u.xyz; vec3 t = u.xyz*m; gl_FragColor = vec4(v.x*0.25, v.y*0.25, t.x*0.25, t.z*0.25); }
