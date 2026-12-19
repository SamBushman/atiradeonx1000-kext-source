uniform vec4 u; uniform vec4 w;
void main(){ if (gl_TexCoord[0].s < u.x) discard; gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0); }
