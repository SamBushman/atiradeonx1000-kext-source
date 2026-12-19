uniform sampler1D tex1; uniform vec4 u;
void main(){ gl_FragColor = texture1D(tex1, u.x); }
