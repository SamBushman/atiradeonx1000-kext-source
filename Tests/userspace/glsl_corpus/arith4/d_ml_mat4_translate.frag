uniform mat4 m;
void main(){ vec4 v = vec4(0.0, 0.0, 0.0, 1.0); for (int i = 0; i < 3; i++) v = m * v; gl_FragColor = v; }
