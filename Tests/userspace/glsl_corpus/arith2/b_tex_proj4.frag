uniform sampler2D tex; uniform vec4 u;
void main(){ gl_FragColor = texture2DProj(tex, u); }
