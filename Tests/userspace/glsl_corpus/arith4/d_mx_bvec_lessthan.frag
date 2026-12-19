uniform vec4 u;
void main(){ bvec4 b = lessThan(u, vec4(0.5)); gl_FragColor = vec4(b); }
