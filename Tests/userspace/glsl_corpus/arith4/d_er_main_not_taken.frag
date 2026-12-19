uniform vec4 u;
void main(){ gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0); if (u.x > 0.5) return; gl_FragColor = vec4(0.0, 1.0, 0.0, 1.0); }
