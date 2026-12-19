float h(float x){ return x * 0.25; }
void main(){ vec2 v = vec2(h(1.0), h(2.0)); gl_FragColor = vec4(v, 0.0, 1.0); }
