uniform vec4 u; uniform vec4 w;
void main(){ if (gl_FragCoord.y >= 20.0) discard; gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0); }
