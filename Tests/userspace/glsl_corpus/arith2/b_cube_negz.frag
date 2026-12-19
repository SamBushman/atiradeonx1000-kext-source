uniform samplerCube cube; uniform vec4 u;
void main(){ gl_FragColor = textureCube(cube, u.xyz); }
