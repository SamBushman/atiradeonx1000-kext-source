uniform float t; varying vec2 uv;
void main() { if (uv.x > t) discard; for (int i = 0; i < 3; i++) { if (uv.y < float(i)) discard; } gl_FragColor = vec4(uv, 0.0, 1.0); }
