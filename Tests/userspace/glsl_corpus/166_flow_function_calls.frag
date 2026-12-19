float sq(float a){ return a*a; } float cube(float a){ return sq(a)*a; } void main(){ gl_FragColor=vec4(cube(2.0)); }
