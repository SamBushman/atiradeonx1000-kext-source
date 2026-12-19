uniform samplerCube cube;
void main(){ gl_FragColor = textureCubeLod(cube, vec3(1.0, 0.1, 0.1), 0.0); }
