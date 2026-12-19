uniform vec4 u;
void main(){ bvec4 b = lessThan(u, vec4(0.6)); gl_FragColor = vec4(float(any(b)), float(all(b)), float(any(not(b))), float(all(not(b)))); }
