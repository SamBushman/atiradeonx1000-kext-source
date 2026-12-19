uniform vec4 u; uniform vec4 w;
void main(){ float s = gl_TexCoord[0].s; float t = gl_TexCoord[0].t; gl_FragColor = vec4(dFdx(s)*16.0, dFdy(t)*16.0, dFdy(s)*16.0+0.25, dFdx(t)*16.0+0.75); }
