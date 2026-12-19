uniform sampler2D tex;
void main(){ gl_FragColor = texture2D(tex, vec2(0.125, 0.625), 0.0); }
