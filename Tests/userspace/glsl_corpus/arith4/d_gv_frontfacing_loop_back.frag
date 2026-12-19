
void main(){ float s = 0.0; for (int i = 0; i < 3; i++) s += gl_FrontFacing ? 0.25 : 0.5; gl_FragColor = vec4(s * 0.5, 0.0, 0.0, 1.0); }
