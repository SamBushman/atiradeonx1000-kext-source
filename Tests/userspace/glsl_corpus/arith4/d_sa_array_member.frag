struct W { float v[2]; float k; }; uniform W w[2];
void main(){ gl_FragColor = vec4(w[1].v[1], w[0].v[0], w[1].k, w[0].k); }
