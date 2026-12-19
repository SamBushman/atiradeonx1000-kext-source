uniform sampler2D tex; uniform vec4 u;
void main(){ vec4 c = texture2D(tex, gl_TexCoord[0].st); gl_FragColor = vec4(dFdx(c.x)*0.0 + 0.5, fwidth(gl_TexCoord[0].s)*16.0, 0.25, 1.0); }
