float h(int i){ return float(i) * 0.25; }
void main(){ gl_FragColor = vec4(h(1), h(2), h(3), 1.0); }
