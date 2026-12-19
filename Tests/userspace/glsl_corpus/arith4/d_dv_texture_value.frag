uniform sampler2D tex;
void main(){ float v = texture2D(tex, gl_TexCoord[0].st).x; gl_FragColor = vec4(abs(dFdx(v)) + abs(dFdy(v)), 0.0, 0.0, 1.0); }
