float f(vec4 c) { return c.x / 32.0; }
void main(){ gl_FragColor = vec4(f(gl_FragCoord), gl_FragCoord.y / 32.0, gl_FragCoord.z, 1.0); }
