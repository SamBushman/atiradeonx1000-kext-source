uniform vec4 u;
void main(){ for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) if (i == 2 && j == 1 && u.x > 0.5) discard; gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0); }
