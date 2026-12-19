struct M23 { vec3 c0; vec3 c1; }; struct M32 { vec2 c0; vec2 c1; vec2 c2; };
M32 tr(M23 m){ vec2 a = vec2(m.c0.x,m.c1.x); vec2 b = vec2(m.c0.y,m.c1.y); vec2 c = vec2(m.c0.z,m.c1.z); return M32(a,b,c); }
 void main(){ M23 m = M23(vec3(1.0,0.25,0.0), vec3(0.0,0.5,1.0)); M32 t = tr(m); gl_FragColor = vec4(t.c2.x, t.c2.y, 0.0, 1.0); }
