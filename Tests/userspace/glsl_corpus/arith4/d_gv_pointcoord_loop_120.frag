#version 120

void main(){ float s = 0.0; for (int i = 0; i < 2; i++) s += gl_PointCoord.x * 0.5; gl_FragColor = vec4(s, gl_PointCoord.y, 0.0, 1.0); }
