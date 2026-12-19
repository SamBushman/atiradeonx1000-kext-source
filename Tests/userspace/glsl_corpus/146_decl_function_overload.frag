float f(float a){ return a; } float f(vec2 a){ return a.x; } void main(){ gl_FragColor=vec4(f(1.0)+f(vec2(2.0))); }
