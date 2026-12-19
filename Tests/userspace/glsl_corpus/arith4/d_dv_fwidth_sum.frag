uniform vec4 u;
void main(){ float v = u.x * gl_TexCoord[0].s + u.y * gl_TexCoord[0].t; gl_FragColor = vec4(fwidth(v) * 4.0, abs(dFdx(v)) * 4.0, abs(dFdy(v)) * 4.0, 1.0); }
