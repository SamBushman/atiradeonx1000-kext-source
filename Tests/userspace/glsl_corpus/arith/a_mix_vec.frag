uniform vec4 u; uniform vec4 w;
void main(){ gl_FragColor = mix(u, w, 0.25)*0.5; }
