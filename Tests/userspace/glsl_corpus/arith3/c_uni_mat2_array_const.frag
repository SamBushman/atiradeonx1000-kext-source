uniform mat2 m[2]; uniform vec4 u;
void main(){ vec2 r = m[1]*u.xy; gl_FragColor = vec4(r, m[0][1][1], 1.0); }
