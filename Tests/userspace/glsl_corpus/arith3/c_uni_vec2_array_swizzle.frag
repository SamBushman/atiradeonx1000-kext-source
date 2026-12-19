uniform vec2 v[3];
void main(){ gl_FragColor = vec4(v[2].yx, v[0].y, v[1].x); }
