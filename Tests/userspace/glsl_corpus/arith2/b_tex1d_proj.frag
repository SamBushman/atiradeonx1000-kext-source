uniform sampler1D tex1; uniform vec4 u;
void main(){ gl_FragColor = texture1DProj(tex1, u.xw); }
