uniform vec4 u;
void main(){ mat3 r = mat3(u.x, u.y, 0.0, -u.y, u.x, 0.0, 0.0, 0.0, 1.0); vec3 v = vec3(1.0, 0.0, 0.0); for (int i = 0; i < 3; i++) v = r * v; gl_FragColor = vec4(v.x * 0.5 + 0.5, v.y, v.z, 1.0); }
