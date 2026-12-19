uniform vec4 u; uniform vec4 w;
void main(){ float s = gl_TexCoord[0].s; float t = gl_TexCoord[0].t; gl_FragColor = vec4(dFdx(s*s)*16.0, dFdy(t*t)*16.0, 0.0, 1.0); }
