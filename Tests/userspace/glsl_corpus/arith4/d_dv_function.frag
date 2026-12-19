float g(float v) { return dFdx(v); }
void main(){ gl_FragColor = vec4(g(gl_TexCoord[0].s * 32.0) * 0.5, 0.0, 0.0, 1.0); }
