uniform vec4 u; uniform vec4 w;
void main(){ float r = 0.0; if (gl_TexCoord[0].s > 0.25) r = dFdx(gl_TexCoord[0].s)*16.0; gl_FragColor = vec4(r, 0.0, 0.0, 1.0); }
