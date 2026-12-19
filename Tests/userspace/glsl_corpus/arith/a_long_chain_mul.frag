uniform vec4 u; uniform vec4 w;
void main(){ float x = 0.5; for (int i = 0; i < 20; i++) { x *= u.x; x *= u.y; x *= u.z; x *= u.w; } gl_FragColor = vec4(x, 0.0, 0.0, 1.0); }
