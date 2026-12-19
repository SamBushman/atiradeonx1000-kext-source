uniform vec4 u; uniform vec4 w;
void main(){ gl_FragColor = vec4(fwidth(gl_TexCoord[0].s)*16.0, fwidth(gl_TexCoord[0].t)*16.0, fwidth(gl_TexCoord[0].st).x*16.0, 1.0); }
