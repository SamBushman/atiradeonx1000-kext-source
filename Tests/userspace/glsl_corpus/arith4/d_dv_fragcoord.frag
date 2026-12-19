
void main(){ gl_FragColor = vec4(dFdx(gl_FragCoord.x) * 0.5, dFdy(gl_FragCoord.y) * 0.5, fwidth(gl_FragCoord.x) * 0.25, 1.0); }
