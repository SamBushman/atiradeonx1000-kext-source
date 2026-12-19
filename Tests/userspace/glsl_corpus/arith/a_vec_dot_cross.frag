uniform vec4 u; uniform vec4 w;
void main(){ vec3 a = u.xyz; vec3 b = w.xyz; vec3 c = cross(a, b); gl_FragColor = vec4(dot(a, b)*0.5, abs(c.x), abs(c.y), abs(c.z)); }
