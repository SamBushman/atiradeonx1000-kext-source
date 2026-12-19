uniform vec4 u; uniform vec4 w;
void main(){ vec3 r = reflect(u.xyz, w.xyz); vec3 t = refract(u.xyz, w.xyz, 0.75); gl_FragColor = vec4(r.x, r.y, t.x, abs(t.y)); }
