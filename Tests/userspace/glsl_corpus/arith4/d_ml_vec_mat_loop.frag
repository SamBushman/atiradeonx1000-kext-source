uniform mat2 m;
void main(){ vec2 v = vec2(1.0, 0.5); for (int i = 0; i < 3; i++) v = v * m; gl_FragColor = vec4(v, 0.0, 1.0); }
