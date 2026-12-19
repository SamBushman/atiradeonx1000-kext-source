uniform vec4 u; uniform vec4 w;
void main(){ vec3 n = normalize(u.xyz); gl_FragColor = vec4(n.x, n.y, length(w.xyz)*0.5, distance(u.xyz, w.xyz)); }
