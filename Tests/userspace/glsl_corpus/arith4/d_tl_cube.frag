uniform samplerCube cm;
void main(){ vec4 s = vec4(0.0); for (int i = 0; i < 3; i++) { vec3 d = vec3(0.0); d[i] = 1.0; s += textureCube(cm, d); } gl_FragColor = s / 3.0; }
