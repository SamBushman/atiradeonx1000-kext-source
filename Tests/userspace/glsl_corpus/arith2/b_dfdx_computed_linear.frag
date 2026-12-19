uniform vec4 u; uniform vec4 w;
void main(){ float v = gl_TexCoord[0].s*u.x + gl_TexCoord[0].t*u.y; gl_FragColor = vec4(dFdx(v)*4.0, dFdy(v)*4.0, fwidth(v)*2.0, 1.0); }
