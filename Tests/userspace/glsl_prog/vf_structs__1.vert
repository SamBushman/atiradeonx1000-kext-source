struct L { vec4 pos; vec3 att; }; uniform L lights[2]; varying vec3 col;
void main() { col = lights[0].att + lights[1].att * lights[1].pos.xyz; gl_Position = ftransform(); }
