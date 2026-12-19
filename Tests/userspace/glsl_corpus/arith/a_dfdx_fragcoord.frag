uniform vec4 u; uniform vec4 w;
void main(){ gl_FragColor = vec4(dFdx(gl_FragCoord.x)*u.x, dFdy(gl_FragCoord.y)*u.x, fwidth(gl_FragCoord.x+gl_FragCoord.y)*0.25, 1.0); }
