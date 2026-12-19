uniform vec3 a; uniform vec3 b; void main(){ bvec3 c = lessThan(a,b); gl_FragColor=vec4(any(c)||all(not(c)) ? 1.0 : 0.0); }
