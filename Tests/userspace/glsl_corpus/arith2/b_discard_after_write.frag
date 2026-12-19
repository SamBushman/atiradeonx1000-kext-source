uniform vec4 u; uniform vec4 w;
void main(){ gl_FragColor = vec4(0.0, 1.0, 0.0, 1.0); if (gl_FragCoord.x < 16.0) discard; }
