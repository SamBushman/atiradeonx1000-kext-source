struct L{ vec3 pos; vec4 col; }; uniform L lights[2]; void main(){ gl_FragColor=lights[1].col*vec4(lights[0].pos,1.0); }
