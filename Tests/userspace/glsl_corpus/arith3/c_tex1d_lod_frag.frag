uniform sampler1D tex1;
void main(){ gl_FragColor = texture1DLod(tex1, 0.6, 0.0); }
