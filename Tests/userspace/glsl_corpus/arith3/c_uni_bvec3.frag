uniform bvec3 v;
void main(){ gl_FragColor = vec4(any(v) ? 1.0 : 0.0, all(v) ? 1.0 : 0.0, v.y ? 1.0 : 0.0, v.z ? 0.5 : 0.0); }
