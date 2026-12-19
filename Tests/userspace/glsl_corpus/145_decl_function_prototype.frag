float f(float a); void main(){ gl_FragColor=vec4(f(1.0)); } float f(float a){ return a*2.0; }
