uniform vec4 u; uniform vec4 w;
void main(){ vec4 a = u; for (int i = 0; i < 60; i++) { a = a*w + u*0.5; } gl_FragColor = clamp(a*0.25, 0.0, 1.0); }
