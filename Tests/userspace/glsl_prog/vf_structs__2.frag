struct L { vec4 pos; vec3 att; }; uniform L lights[2]; varying vec3 col;
void main() { gl_FragColor = vec4(col + lights[1].pos.xyz + lights[0].att, 1.0); }
