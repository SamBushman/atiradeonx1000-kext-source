#pragma optimize(off)
float h(float x){ return x * 0.25 + 0.25; }
void main(){ gl_FragColor = vec4(h(0.0), h(1.0), h(2.0), 1.0); }
