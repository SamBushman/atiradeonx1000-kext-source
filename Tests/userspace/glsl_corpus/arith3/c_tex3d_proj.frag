uniform sampler3D tex3; uniform vec4 u;
void main(){ gl_FragColor = texture3DProj(tex3, u); }
