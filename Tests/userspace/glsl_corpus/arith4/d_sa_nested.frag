struct I { float x; vec2 y; }; struct O { I i; float z; }; uniform O o[2];
void main(){ gl_FragColor = vec4(o[1].i.x, o[1].i.y.y, o[0].i.y.x, o[1].z); }
