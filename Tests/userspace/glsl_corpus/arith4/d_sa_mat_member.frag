struct M { mat2 m; float s; }; uniform M q[2];
void main(){ vec2 r = q[1].m * vec2(1.0, 1.0); gl_FragColor = vec4(r, q[1].s, q[0].s); }
