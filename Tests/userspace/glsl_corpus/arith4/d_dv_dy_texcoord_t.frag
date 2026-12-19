
void main(){ gl_FragColor = vec4(dFdy(gl_TexCoord[0].t) * 16.0, dFdx(gl_TexCoord[0].t) * 16.0, 0.0, 1.0); }
